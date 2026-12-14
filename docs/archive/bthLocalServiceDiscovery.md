# Bluetooth Local Service Advertising Design

Advertise local Bluetooth services to remote devices that connect to this host, surfaced through the
DeviceService contract. This is the inverse of device service discovery: instead of discovering
services carried by remote devices, we register and advertise services running on our host.

## Objective

- Register individual local service providers (service class GUID + name + optional device string).
- Advertise them to devices that try to pair or connect with our host.
- Track registered services and manage their advertising state.
- Provide a portable interface for service registration; Windows implementation uses the OS API.

## Current state

`DeviceService` currently discovers services on **remote** devices via `EnumerateServices`
(`src/framework/io/bluetooth/deviceservice.cpp`). Local service advertising is not yet modelled
anywhere. The Windows API surface for advertising local services is available but not wrapped.

## Windows API surface (what is actually available)

The relevant API is `BluetoothSetLocalServiceInfo` (`bluetoothapis.h:1922`, Vista+):

```cpp
DWORD BluetoothSetLocalServiceInfo(
    _In_opt_ HANDLE  hRadioIn,
    _In_ const GUID * pClassGuid,
    _In_ ULONG ulInstance,
    _In_ const BLUETOOTH_LOCAL_SERVICE_INFO * pServiceInfoIn
);
```

**BLUETOOTH_LOCAL_SERVICE_INFO** (`bluetoothapis.h:51-59`):

```cpp
typedef struct _BLUETOOTH_LOCAL_SERVICE_INFO {
    BOOL                Enabled;                        // If TRUE, enable the service
    BLUETOOTH_ADDRESS   btAddr;                         // If advertising for a particular remote device
    WCHAR               szName[256];                    // SDP Service Name to be advertised
    WCHAR               szDeviceString[256];            // Local device name (e.g. "COM4", "LPT1")
} BLUETOOTH_LOCAL_SERVICE_INFO_STRUCT;
```

**Parameters:**
- `hRadioIn`: Handle of the local Bluetooth radio (optional; NULL searches all radios).
- `pClassGuid`: The service class GUID (e.g. 0x1105 for OBEX Object Push).
- `ulInstance`: Instance number (typically 0 for a single instance).
- `pServiceInfoIn`: Service info structure (enabled flag, remote address filter, name, device string).

**Return values:**
- `ERROR_SUCCESS`: The call was successful.
- `ERROR_INVALID_PARAMETER`: Invalid parameters.
- Other Win32 errors: The call failed.

**Related API — BluetoothSetServiceState** (`bluetoothapis.h:1098`):
Enables/disables a service for a particular **remote** device (not local advertising). Uses
`BLUETOOTH_SERVICE_ENABLE` (0x01) or `BLUETOOTH_SERVICE_DISABLE` (0x00) flags. This is for managing
services on connected devices, not advertising local services.

**Not wrapped yet.** `BluetoothSetLocalServiceInfo` is declared in the SDK but not yet wrapped in
`src/platform/os/windows/api_layer/bthprops/service.h`. Wrapping it follows the existing pattern:
`qor_pp_useswinapi(bthprops.cpl, BluetoothSetLocalServiceInfo)` + `Library::Call<...>`.

## Chosen design

### 1. Portable local service type (`types.h`)

```cpp
struct BluetoothLocalServiceInfo
{
    qor::GUID        serviceId{};        // SDP service class GUID
    std::wstring     name;               // SDP Service Name to advertise
    std::wstring     deviceString;       // Optional local device name (e.g. "COM4")
    unsigned long    instance{0};        // Instance number (default 0)
    bool             enabled{true};      // Whether to advertise
};

inline bool operator==(const BluetoothLocalServiceInfo& a, const BluetoothLocalServiceInfo& b)
{
    return a.serviceId == b.serviceId &&
           a.name == b.name &&
           a.deviceString == b.deviceString &&
           a.instance == b.instance &&
           a.enabled == b.enabled;
}
```

- `qor::GUID` is portable (only `<stdint.h>`/`<compare>`), has `operator==` and `operator<=>`, and is
  binary-compatible with the SDK `GUID` layout.
- Equality follows the `BluetoothDeviceInfo`/`BluetoothServiceInfo` decision: exact, collision-free.

### 2. Portable interface (`ibluetoothdeviceservice.h`)

```cpp
// Register a local service for advertising. Returns true on success.
virtual bool RegisterLocalService(const BluetoothLocalServiceInfo& service) { (void)service; return false; }

// Unregister a local service (stop advertising). Returns true on success.
virtual bool UnregisterLocalService(const qor::GUID& serviceId, unsigned long instance)
{
    (void)serviceId; (void)instance; return false;
}

// Enumerate currently registered local services.
virtual std::vector<BluetoothLocalServiceInfo> EnumerateLocalServices() { return {}; }
```

Header-only defaults keep the interface pure-virtual-free and linkable.

### 3. Windows implementation (`winqor_deviceservice.h/.cpp`)

**Truncation helper** (used by `RegisterLocalService`):

```cpp
std::wstring TruncateWideString(const std::wstring& input, size_t maxChars)
{
    if (input.size() <= maxChars) return input;
    return std::wstring(input.begin(), input.begin() + maxChars);
}
```

**RegisterLocalService:**
1. Build `BLUETOOTH_LOCAL_SERVICE_INFO`:
   - `Enabled = service.enabled ? TRUE : FALSE`
   - `btAddr.ullLong = 0` (advertise to all remote devices)
   - `szName` = `service.name.c_str()` (**truncate to 256 wide chars** if longer)
   - `szDeviceString` = `service.deviceString.c_str()` (**truncate to 256 wide chars** if longer; empty by default)
2. Call `BluetoothSetLocalServiceInfo(nullptr, &service.serviceId, service.instance, &info)`.
   - `hRadioIn = nullptr` (search all radios).
3. Return `TSuccessCheck<DWORD>` on the result.

**UnregisterLocalService:**
1. Build `BLUETOOTH_LOCAL_SERVICE_INFO` with `Enabled = FALSE` (name and deviceString not used when disabling).
2. Call `BluetoothSetLocalServiceInfo(nullptr, &serviceId, instance, &info)`.
3. Return `TSuccessCheck<DWORD>` on the result.

**EnumerateLocalServices:**
- The OS does not provide a local service enumeration API. Maintain a local registry:
  `std::map<std::pair<qor::GUID, unsigned long>, BluetoothLocalServiceInfo> m_localServices`.
- Return the values from the registry.

### 4. DeviceService integration (`deviceservice.h/.cpp`)

New state:

```cpp
std::map<std::pair<qor::GUID, unsigned long>, BluetoothLocalServiceInfo> m_localServices;
```

The key is `(serviceId, instance)` to handle multiple instances of the same service class.

`RegisterLocalService`:
1. Insert or update `m_localServices[(service.serviceId, service.instance)] = service`.
2. Call the platform `RegisterLocalService(service)`.
3. **If the platform call fails**, roll back: erase `m_localServices[(service.serviceId, service.instance)]`.
4. **If successful**, emit `localServiceRegistered` signal (new signal in `deviceservicereceiver.h`).

`UnregisterLocalService`:
1. Erase `m_localServices[(serviceId, instance)]`.
2. Call the platform `UnregisterLocalService(serviceId, instance)`.
3. Emit `localServiceUnregistered` signal.

`EnumerateLocalServices`:
- Return `std::vector<BluetoothLocalServiceInfo>` from the registry values.

### 5. Receiver contract (`deviceservicereceiver.h`)

```cpp
Signal<BluetoothLocalServiceInfo> localServiceRegistered;
Signal<BluetoothLocalServiceInfo> localServiceUnregistered;
```

Placed after `serviceLost`, mirroring the existing signal style.

### 6. Threading

- Service registration/unregistration runs on the caller's thread (not the background thread).
- The registry (`m_localServices`) is protected by the existing `DeviceService` mutex if needed, or
  by a dedicated mutex if registration is frequent. For low-frequency registration (setup-time), a
  simple critical section is sufficient.
- No background-thread polling for local services; they are registered once and advertised until
  unregistered.

### 7. API layer change

Wrap `BluetoothSetLocalServiceInfo` in `src/platform/os/windows/api_layer/bthprops/service.h/.cpp`:

```cpp
// service.h
qor_pp_module_interface(QOR_WINDOWSAPITHPROPS) DWORD BluetoothSetLocalServiceInfo(
    void* hRadioIn,
    const GUID* pClassGuid,
    ULONG ulInstance,
    const BLUETOOTH_LOCAL_SERVICE_INFO* pServiceInfoIn
);

// service.cpp
DWORD BluetoothSetLocalServiceInfo(
    void* hRadioIn,
    const GUID* pClassGuid,
    ULONG ulInstance,
    const BLUETOOTH_LOCAL_SERVICE_INFO* pServiceInfoIn
)
{
    qor_pp_fcontext;
    Win32ErrorHandler _;
    qor_pp_useswinapi(bthprops.cpl, BluetoothSetLocalServiceInfo);
    CheckReturn<DWORD, TSuccessCheck<DWORD>>::TType dwResult =
        Library::Call<DWORD, void*, const GUID*, ULONG, const BLUETOOTH_LOCAL_SERVICE_INFO*>(
            pFunc, hRadioIn, pClassGuid, ulInstance, pServiceInfoIn);
    return dwResult;
}
```

## File changes summary

| File | Change |
|---|---|
| `src/framework/io/bluetooth/types.h` | `BluetoothLocalServiceInfo` + `operator==`. |
| `src/framework/io/bluetooth/ibluetoothdeviceservice.h` | `RegisterLocalService`, `UnregisterLocalService`, `EnumerateLocalServices` virtuals (default). |
| `src/framework/io/bluetooth/deviceservicereceiver.h` | `localServiceRegistered` / `localServiceUnregistered` signals. |
| `src/framework/io/bluetooth/deviceservice.h/.cpp` | `m_localServices` registry; `RegisterLocalService`, `UnregisterLocalService`, `EnumerateLocalServices` implementations. |
| `src/platform/os/windows/io/bluetooth/winqor_deviceservice.h/.cpp` | Override `RegisterLocalService` / `UnregisterLocalService` via `BluetoothSetLocalServiceInfo`. |
| `src/platform/os/windows/api_layer/bthprops/service.h/.cpp` | Wrap `BluetoothSetLocalServiceInfo`. |
| `test/framework/io/bluetooth/main.cpp` | Connect `localServiceRegistered` / `localServiceUnregistered` slots; optional test registration. |

## Verification

1. Build `qor_bthdeviceservice`, `winqor_bluetooth`, `QORTestBthDeviceService` (one target per command).
2. Run the test from its build directory; register a local service (e.g. OBEX Object Push 0x1105).
3. Confirm `[localServiceRegistered]` line with the expected GUID and name.
4. Connect a remote device; confirm it can discover the advertised service (via its own service
   discovery or SDP browsing).
5. Unregister the service; confirm `[localServiceUnregistered]` and that the service is no longer
   discoverable.
6. Confirm `EnumerateLocalServices` returns the registered services.

## Decisions (resolved)

1. **Advertising scope.** Advertise to **all remote devices** (`btAddr = 0`). No per-device filtering.
2. **Instance management.** Support **multiple instances** of the same service class via the
   `(serviceId, instance)` key. Default instance = 0.
3. **Service name length.** **Truncate** longer names to 256 wide chars (`BLUETOOTH_MAX_SERVICE_NAME_SIZE`).
4. **Device string.** Optional; defaults to **empty**. Used for services like serial ports ("COM4").
5. **Error handling.** If `BluetoothSetLocalServiceInfo` fails, **roll back** the registration from
   the registry (the registry reflects the actual advertising state, not the attempted state).

## References

- `BluetoothSetLocalServiceInfo` — `bluetoothapis.h:1922-1927`.
- `BLUETOOTH_LOCAL_SERVICE_INFO` — `bluetoothapis.h:51-59`.
- `BluetoothSetServiceState` (remote device service management) — `bluetoothapis.h:1098-1103`.
- Portable GUID — `src/qor/essentials/datastructures/guid.h`.
- Device service discovery design — `docs/bthDeviceServiceDiscovery.md`.
- Wrapped service surface — `src/platform/os/windows/api_layer/bthprops/service.h` / `service.cpp`.