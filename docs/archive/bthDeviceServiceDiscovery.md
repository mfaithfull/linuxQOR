# Bluetooth Device Service Discovery Design

Adds service discovery to `qor_bthdeviceservice`: discover the services carried by newly
connected devices and retire them when the backing device goes away, surfaced through the
DeviceService signal contract.

## Objective

- When a device becomes connected, discover the Bluetooth services it carries and emit them.
- When the backing device is lost, retire its services and emit their loss.
- Decide whether the OS supplies a service cache or one must be built here.

## Current state

`DeviceService` already tracks device **presence** (`m_previousDevices`) and emits
`deviceDiscovered` / `deviceUpdated` / `deviceLost` from `CheckDeviceChanges`
(`src/framework/io/bluetooth/deviceservice.cpp`). The watcher (broadened to
`DEVICE_NOTIFY_ALL_INTERFACE_CLASSES`) wakes the background thread on topology changes, and the
100 ms poll is the fallback. Services are not yet modelled anywhere.

## Windows API surface (what is actually available)

The usable service entry points are already wrapped in `winqor_api_bthprops`
(`src/platform/os/windows/api_layer/bthprops/service.cpp`, `service.h`):

| Function | Role | Discovery use |
|---|---|---|
| `BluetoothEnumerateInstalledServices(hRadio, pbtdi, pcServiceInout, pGuidServices)` | Enumerates the service GUIDs **enabled on a device** (`bluetoothapis.h:1141`). `hRadio=NULL` searches all radios for the address in `pbtdi`. Returns `ERROR_SUCCESS`, or `ERROR_MORE_DATA` (incomplete list — caller resizes and retries). | **Primary mechanism.** |
| `BluetoothSdpEnumAttributes` / `BluetoothSdpGetAttributeValue` / `BluetoothSdpGetContainerElementData` / `BluetoothSdpGetElementData` / `BluetoothSdpGetString` | Parse an SDP record **stream** into attributes/elements/strings. | Not usable here — see below. |
| `BluetoothSetServiceState` / `BluetoothSetLocalServiceInfo` | Enable/disable a service; set local service info. | Service management, not discovery. |

**Not available — deliberately unwrapped.** `BluetoothFindFirstService`,
`BluetoothFindFirstServiceEx`, `BluetoothFindNextService`, `BluetoothFindServiceClose`, browse
groups, class IDs, profile descriptors and protocol descriptor stacks are **internal Microsoft
APIs**: `bthprops.cpl` exports them but the SDK declares no signature for any of them, so they are
not wrapped (see `src/platform/os/windows/api_layer/bthprops/purpose.md`, "Internal exports not
wrapped"). Wrapping them would require inventing signatures, which violates the module's
SDK-verbatim rule. They are out of scope.

**Why the SDP parsers do not drive discovery.** They parse an SDP record *stream*, but no wrapped
API retrieves a remote device's SDP stream, so there is nothing to feed them in this phase. They
remain available if a stream-fetch entry point is ever added.

**Alternative considered — SetupAPI device interfaces.** A connected device also manifests as PnP
device interfaces (audio endpoints, COM ports, …) enumerable through `winqor_devices`. Those
represent profile-driven *endpoints*, not the Bluetooth SDP service set, so
`BluetoothEnumerateInstalledServices` is the direct and correct service source.

## Does the OS provide a service cache? — No

There is **no** service subscription, notification, or incremental service-registry API.
`BluetoothEnumerateInstalledServices` is a synchronous per-device query, and the OS raises no
per-service change event. Therefore **we build the service cache/registry ourselves**, analogous to
`m_previousDevices`. This is the direct answer to the cache question: yes, a service registry is
required.

## Chosen design

### 1. Portable service type (`types.h`)

```cpp
#include "src/qor/essentials/datastructures/guid.h"

struct BluetoothServiceInfo
{
    BluetoothAddress deviceAddress{0};   // the backing device
    qor::GUID        serviceId{};        // SDP service class GUID
    std::wstring     name;               // optional friendly name (see §5)
};
```

- `qor::GUID` (`src/qor/essentials/datastructures/guid.h`) is portable (only `<stdint.h>`/`<compare>`),
  has `operator==` and `operator<=>`, and is **binary-compatible** with the SDK `GUID` layout
  (`Data1/Data2/Data3/Data4[8]`), so the Windows implementation can copy GUIDs across the boundary.
- Add a full structural `operator==` (deviceAddress, serviceId, name), consistent with the
  `BluetoothDeviceInfo` decision: **equality, not hashing** — exact, collision-free, and cheap at
  Bluetooth scale.

### 2. Portable interface (`ibluetoothdeviceservice.h`)

```cpp
// Service discovery for a device. Default returns empty; the Windows implementation overrides.
virtual std::vector<BluetoothServiceInfo> EnumerateServices(BluetoothAddress deviceAddress) { return {}; }
```

Header-only default keeps the interface pure-virtual-free and linkable, matching the existing methods.

### 3. Windows implementation (`winqor_deviceservice.h/.cpp`)

`EnumerateServices(address)`:

1. Build `BLUETOOTH_DEVICE_INFO` with `dwSize = sizeof(...)` and `Address.ullLong = address` (other
   flags irrelevant — the call identifies the device by address).
2. Call `BluetoothEnumerateInstalledServices(nullptr, &deviceInfo, &count, guids)` with a GUID buffer.
   On `ERROR_MORE_DATA`, `count` is rewritten to the required size — reallocate and retry until
   `ERROR_SUCCESS` (the standard grow-and-retry loop; the wrapper is a raw pass-through so the caller
   inspects the DWORD).
3. Copy each SDK `GUID` into `qor::GUID` (binary-compatible; field copy or reinterpret).
4. Optionally resolve `name` from a local well-known-GUID table (§5).
5. Return `std::vector<BluetoothServiceInfo>` with `deviceAddress` set on each entry.

`hRadio = NULL` matches the existing convention (`GetDeviceInfo` already passes a null radio).

### 4. DeviceService integration (`deviceservice.h/.cpp`)

New state — a per-device service registry, recommended shape:

```cpp
std::map<BluetoothAddress, std::vector<qor::GUID>> m_previousServices; // device -> known service GUIDs
```

A per-device map makes both the per-device diff and the loss cleanup natural.

Trigger model, hooked into the existing `CheckDeviceChanges` pass (same background thread, no new
thread):

- **New device** (`deviceDiscovered`) and, if `isConnected`, enumerate its services.
- **State change** (`deviceUpdated`): on an `isConnected` transition **false → true**, enumerate the
  device's services, diff the returned GUID vector against `m_previousServices[address]`, emit
  `serviceDiscovered` for each new GUID, and store the fresh vector.
- **Loss** (`deviceLost`): emit `serviceLost` for every GUID under that address and erase the registry
  entry.
- **Do not re-query unchanged devices.** `BluetoothEnumerateInstalledServices` may touch the stack, so
  enumerate services only for devices whose connection/presence state changed this poll; keep cached
  services for unchanged devices. This avoids a per-100 ms SDP-style query across every device.

`BluetoothServiceInfo` is the emission payload: construct it at emit time from the device address +
GUID (+ optional name); the registry only needs to track which `(device, GUID)` pairs are known.

### 5. Service names (optional)

`BluetoothEnumerateInstalledServices` returns **GUIDs only**. Without an SDP stream there is no OS
source for names. Two options:

- **GUIDs only** (recommended for the first cut): `BluetoothServiceInfo::name` stays empty. Accurate
  and dependency-free.
- **Local well-known table** (enhancement): a small static map of common service class GUIDs to
  friendly names (AudioSink/A2DP, Handsfree/HFP, Headset/HSP, AVRCP Target/Source, HID, PAN, BNEP,
  etc.) to populate `name`. Adds usability without any new API. Decide separately; not required for
  discovery/loss correctness.

### 6. Receiver contract (`deviceservicereceiver.h`)

```cpp
Signal<BluetoothServiceInfo> serviceDiscovered;
Signal<BluetoothServiceInfo> serviceLost;
```

Placed after `deviceLost`, mirroring the existing signal style.

### 7. Threading

All service work runs on the existing DeviceService background thread. The WM_DEVICECHANGE watcher
already wakes it on topology changes; service diffing piggybacks on that wake and the 100 ms poll. No
new thread, no new synchronization primitives beyond the registry (touched only on the background
thread).

## File changes summary

| File | Change |
|---|---|
| `src/framework/io/bluetooth/types.h` | `BluetoothServiceInfo` + `operator==`; include `guid.h`. |
| `src/framework/io/bluetooth/ibluetoothdeviceservice.h` | `EnumererateServices` virtual (default empty). |
| `src/framework/io/bluetooth/deviceservicereceiver.h` | `serviceDiscovered` / `serviceLost` signals. |
| `src/framework/io/bluetooth/deviceservice.h/.cpp` | `m_previousServices` registry; service diff + emission in `CheckDeviceChanges`. |
| `src/platform/os/windows/io/bluetooth/winqor_deviceservice.h/.cpp` | `EnumerateServices` via `BluetoothEnumerateInstalledServices` (grow-and-retry on `ERROR_MORE_DATA`). |
| `test/framework/io/bluetooth/main.cpp` | Connect `serviceDiscovered` / `serviceLost` slots printing `[serviceDiscovered]` / `[serviceLost]`. |

**No api_layer change needed** — `BluetoothEnumerateInstalledServices` is already wrapped.

## Decisions (resolved)

1. **Disconnect vs. loss.** Services are retired on **both** disconnect (`isConnected` true → false,
   via `SyncServices`) and device loss (via `CheckDeviceChanges`).
2. **Names.** The well-known service-class name table ships in the same change
   (`WellKnownServiceNames` / `BluetoothServiceClassGuid` in `winqor_deviceservice.cpp`), populated
   from the Bluetooth SIG Assigned Numbers service class table; unknown GUIDs stay unnamed.
3. **Scope of enumeration.** Only **connected** devices are enumerated. A stably connected device is
   not re-queried every poll (its cached services are kept); enumeration happens on connect, on a
   disconnect → connect transition, or on first sight of the device.
4. **Registry shape.** Per-device map: `std::map<BluetoothAddress, std::vector<BluetoothServiceInfo>>`
   (`m_previousServices` in `DeviceService`).

Note: the api_layer declares `BluetoothEnumerateInstalledServices`' GUID buffer as `qor::GUID*`
(unqualified `GUID` inside the `qor::...` namespace resolves to the portable `qor::GUID`), which is
layout-identical to the SDK `GUID`, so the implementation fills a `std::vector<qor::GUID>` directly.

## Verification

1. Build `qor_bthdeviceservice`, `winqor_bluetooth`, `QORTestBthDeviceService` (one target per command).
2. Run the test from its build directory; connect a device that carries services (e.g. the paired
   phone or the headset) and confirm `[serviceDiscovered]` lines with the expected GUIDs.
3. Forget/remove the device (or let it leave) and confirm matching `[serviceLost]` lines and that the
   registry entry is gone.
4. Confirm unchanged devices do **not** re-trigger service queries across polls (no repeated
   `[serviceDiscovered]` for a stable connected device).

## References

- `BluetoothEnumerateInstalledServices` — `bluetoothapis.h:1105-1146`.
- Wrapped service surface — `src/platform/os/windows/api_layer/bthprops/service.h` / `service.cpp`.
- Internal/unwrapped service APIs — `src/platform/os/windows/api_layer/bthprops/purpose.md`.
- Portable GUID — `src/qor/essentials/datastructures/guid.h`.
- Device change detection to hook into — `src/framework/io/bluetooth/deviceservice.cpp` (`CheckDeviceChanges`).
- DeviceService design — `docs/future/bthdeviceservice_design.md`.