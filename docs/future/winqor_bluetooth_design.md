# winqor_bluetooth Design - Windows Bluetooth Radio Management

## Overview

The `winqor_bluetooth` module provides portable-interface objects over Windows Bluetooth APIs for discovering and managing **category 1 Bluetooth devices**: physical radios wired into this host, with enumerators and Bluetooth services provided by drivers and system software.

**Location:** `src\platform\os\windows\io\bluetooth`  
**Namespace:** `qor::io::win::bluetooth`  
**Module define:** `QOR_WINDOWSBLUETOOTH`

## Category 1 Focus

This module explicitly excludes:
- **Category 2:** Profiles for hardware paired to this host (handled by profile drivers)
- **Category 3:** Devices in range but unconnected (discovery/inquiry APIs, not our scope)

Category 1 represents the local Bluetooth infrastructure: the radios themselves, their drivers, and the services they provide. These are enumerated through the Windows Setup API device interfaces, not through Bluetooth discovery or pairing APIs.

## Windows API Surface Analysis

### User-Space APIs (BthProps library)

The primary user-space API for category 1 devices is in `bluetoothapis.h` (library: `Bthprops.lib`, DLL: `bthprops.cpl`):

**Radio enumeration:**
- `BluetoothFindFirstRadio` / `BluetoothFindNextRadio` / `BluetoothFindRadioClose`
- Returns `HBLUETOOTH_RADIO_FIND` handle and per-radio `HANDLE`
- Enumeration scope: all local Bluetooth radios on this system

**Radio information:**
- `BluetoothGetRadioInfo` - retrieves `BLUETOOTH_RADIO_INFO` structure
- Contains radio address, class, name, manufacturer

**System-level:**
- `BluetoothIsConnectable` - checks if radio is connectable
- `BluetoothFindFirstDevice` / `BluetoothFindNextDevice` - **excluded from this module** (category 3)

**Additional system APIs:**
- `Bthprops.lib` also exposes services registration and pairing APIs, but these operate on category 2 (paired devices) or category 3 (discovery).

### Kernel-Level IOCTL Surface (DDK)

The Bluetooth driver stack exposes IOCTLs through `bthioctl.h` (kernel header, DDK territory):

**Profile driver IOCTLs:**
- `IOCTL_BTH_GET_LOCAL_INFO` - local radio and system information (`BTH_LOCAL_RADIO_INFO`)
- `IOCTL_BTH_GET_RADIO_INFO` - remote radio information (`BTH_RADIO_INFO`)
- `IOCTL_BTH_GET_DEVICE_INFO` - cached previously discovered devices (`BTH_DEVICE_INFO_LIST`)
- `IOCTL_BTH_DISCONNECT_DEVICE` - disconnect a remote device

**Internal IOCTLs (profile drivers only):**
- `IOCTL_INTERNAL_BTH_SUBMIT_BRB` - submit Bluetooth Request Blocks
- `IOCTL_INTERNAL_BTHENUM_GET_DEVINFO` - device info for PnP-loaded profile driver
- `IOCTL_INTERNAL_BTHENUM_GET_ENUMINFO` - enumerator info for PnP-loaded profile driver

**Transport driver IOCTLs (bthxddi.h):**
- `IOCTL_BTHX_QUERY_CAPABILITIES` - transport driver capabilities (`BTHX_CAPABILITIES`)
- These are called by the Bluetooth stack during initialization, not by user applications

**Key finding:** The user-space API surface through `BthProps.lib` does **not** expose the full IOCTL set available to kernel-mode profile drivers. The `IOCTL_BTH_GET_LOCAL_INFO` and `IOCTL_BTH_GET_RADIO_INFO` are accessible to profile drivers but not directly to user applications through published APIs.

**Decision:** Include user-accessible IOCTLs via `DeviceIoControl` on the radio device interface handle. This exposes:
- `IOCTL_BTH_GET_LOCAL_INFO` - local radio and system information
- `IOCTL_BTH_GET_RADIO_INFO` - remote radio information
- `IOCTL_BTH_HCI_VENDOR_COMMAND` - vendor-specific HCI commands (advanced use)
- Other user-accessible Bluetooth IOCTLs from `bthioctl.h`

These will be wrapped as an advanced API surface within `winqor_bluetooth`, accessible through `DeviceIoControl` on opened radio device handles.

## Architecture

### Integration with winqor_devices

The module uses `winqor_devices` infrastructure for device enumeration:

```
DeviceInfoList::GetClassDevs(&GUID_DEVINTERFACE_BLUETOOTH_RADIO, ...)
```

This discovers the device interfaces for category 1 radios, providing:
- Device instance IDs
- Device descriptions
- Registry properties
- Device interface details

### Device File Idiom Consideration

**Question:** Should discovered radios be presented as filesystem-like Device objects?

**Analysis:**
- Category 1 radios are infrastructure devices, not data endpoints
- They don't have a natural file-like read/write interface
- The primary operations are enumeration and property retrieval, not streaming data
- Unlike serial ports or network sockets, radios don't present a clean I/O stream

**Recommendation:** **No, do not use Device File idiom for category 1 radios.**

The radios themselves are not I/O endpoints. They provide services (L2CAP, SCO, SDP) that profile drivers use, but the radio enumeration API is metadata-focused, not stream-focused. Present radios as property-rich objects with identifiers, not as connectable files.

### Object Model

Following `winqor_devices` patterns:

**RadioInfo** (non-owning descriptor)
- Holds index into owning `RadioList`
- Provides property accessors (address, name, class, manufacturer)
- Mirrors `DeviceInfo` / `DeviceInterface` pattern

**RadioList** (RAII anchor)
- Owns the enumeration handle
- Provides indexed access to `RadioInfo` descriptors
- Mirrors `DeviceInfoList` pattern

**RadioEnumerator** (stateless statics or stateful manager)
- Static methods over Bluetooth API families
- Handles the enumeration lifecycle

### Ownership and Lifetime

**Scenario:** Two independent threads enumerate radios simultaneously.

**Analysis:**
- `BluetoothFindFirstRadio` creates a fresh enumeration handle each call
- Each thread gets its own `HBLUETOOTH_RADIO_FIND` handle
- The radio `HANDLE`s returned are per-enumeration and must be closed by the owning thread
- **No conflict:** Multiple enumerations are safe; each gets independent handles
- **Radio multiplexing:** The Bluetooth stack multiplexes access at the driver level; multiple enumeration handles don't conflict

**Ownership model:**
- Each `RadioList` owns one enumeration session
- `RadioInfo` descriptors are non-owning, valid only while `RadioList` is alive
- Thread-local enumeration is safe; no cross-thread descriptor sharing

## Module Structure

### Files

```
src/platform/os/windows/io/bluetooth/
  purpose.md
  winqor_bluetooth.cpp           # Module bootstrap
  types.h                        # Bluetooth-specific types
  radiolist.h / radiolist.cpp    # RadioList RAII anchor over enumeration
  radioinfo.h                    # RadioInfo non-owning descriptor
  radioapi.h / radioapi.cpp      # Stateless statics over Bluetooth API families
  CMakeLists.txt
```

### Purpose

`purpose.md` explains:
- Category 1 focus (local radios, not paired devices or discovery)
- No Device File idiom (infrastructure, not I/O streams)
- Use of `winqor_devices` for device interface enumeration
- Ownership model (thread-local enumeration, independent handles)

### Portable-Header Rule

Following `winqor_devices` convention:
- No system or `winqor_api*` headers in any module header
- SDK types never cross the boundary
- `.cpp` files include SDK headers and api_layer headers
- Handles held as `qor::platform::win::PrimitiveHandle`

### API Wrapper Strategy

**Create api_layer wrapper:**
- `winqor_api_bthprops` wrapping `BthProps.lib` exports
- Bindings for: `BluetoothFindFirstRadio`, `BluetoothFindNextRadio`, `BluetoothFindRadioClose`, `BluetoothGetRadioInfo`, `BluetoothIsConnectable`
- Use `qor_pp_useswinapi` pattern (runtime binding via `GetProcAddress`)
- A/W spelling: wide-only (no A variants in `bluetoothapis.h`)

**Wrapper design:**
```cpp
// winqor_api_bthprops/radio.h
namespace qor { namespace win { namespace api { namespace BthProps {
  
  // Enumeration
  HBLUETOOTH_RADIO_FIND BluetoothFindFirstRadio(
    const BLUETOOTH_FIND_RADIO_PARAMS* pbtfrp, 
    HANDLE* phRadio);
    
  BOOL BluetoothFindNextRadio(
    HBLUETOOTH_RADIO_FIND hFind, 
    HANDLE* phRadio);
    
  BOOL BluetoothFindRadioClose(
    HBLUETOOTH_RADIO_FIND hFind);
    
  // Information
  DWORD BluetoothGetRadioInfo(
    HANDLE hRadio, 
    PBLUETOOTH_RADIO_INFO pRadioInfo);
    
  // System state
  BOOL BluetoothIsConnectable();
  
}}}} // qor::win::api::BthProps
```

**Link:** `Bthprops.lib` (static link at build time), DLL: `bthprops.cpl`

### Advanced IOCTL Surface

The module will expose user-accessible Bluetooth IOCTLs through `DeviceIoControl` on opened radio device interface handles. These wrap functions from `bthioctl.h` (kernel DDK header) but are accessible from user mode via the device interface handle.

**Exposed IOCTLs:**
- `IOCTL_BTH_GET_LOCAL_INFO` - local radio and system information (`BTH_LOCAL_RADIO_INFO`)
- `IOCTL_BTH_GET_RADIO_INFO` - remote radio information (`BTH_RADIO_INFO`)
- `IOCTL_BTH_GET_DEVICE_INFO` - cached previously discovered devices (`BTH_DEVICE_INFO_LIST`)
- `IOCTL_BTH_HCI_VENDOR_COMMAND` - vendor-specific HCI commands (advanced use case)

**API wrapper:**
```cpp
// Advanced IOCTL access (in winqor_bluetooth module, not api_layer)
class qor_pp_module_interface(QOR_WINDOWSBLUETOOTH) RadioControl
{
public:
  // Open a radio device interface handle for IOCTL access
  static DeviceInterface OpenRadioInterface(const DeviceInfo& radio, unsigned long access);
  
  // IOCTL accessors using DeviceIoControl
  static BTH_LOCAL_RADIO_INFO GetLocalInfo(const DeviceInterface& radioInterface);
  static BTH_RADIO_INFO GetRadioInfo(const DeviceInterface& radioInterface, BluetoothAddress remoteAddress);
  static bool SendHciVendorCommand(const DeviceInterface& radioInterface, const BTH_VENDOR_SPECIFIC_COMMAND& command);
  
  // Other advanced operations
  static bool DisconnectDevice(const DeviceInterface& radioInterface, BluetoothAddress remoteAddress);
};
```

**Note:** These IOCTL wrappers are part of `winqor_bluetooth`, not a separate api_layer module. They use the device interface handle opened via `winqor_devices::DeviceInterface::OpenInterface()` and call `DeviceIoControl` directly.

### Module Dependencies

**CMakeLists.txt dependencies:**
- `qor_module`, `qor_error` - QOR core
- `winqor_common` - `PrimitiveHandle`
- `winqor_devices` - device interface enumeration, `RegKey`, `DeviceInfo`
- `winqor_api_bthprops` - Bluetooth API bindings (new module)

### Type Definitions

`types.h`:

```cpp
namespace qor { namespace io { namespace win { namespace bluetooth {
  
  // Radio address (Bluetooth device address)
  using BluetoothAddress = unsigned __int64;
  
  // Radio class
  enum class RadioClass : unsigned long
  {
    Com = 0x00,        // Com/radio device
    Audio = 0x04,      // Audio device
    Video = 0x08,      // Video device
    Peripheral = 0x0C, // Peripheral device
    Unknown = 0xFF
  };
  
  // Radio information structure (mirrors BLUETOOTH_RADIO_INFO)
  struct RadioInfoData
  {
    BluetoothAddress address;
    unsigned long class;
    std::wstring name;
    // Additional fields as needed from BLUETOOTH_RADIO_INFO
  };
  
}}}} // qor::io::win::bluetooth
```

## Implementation Plan

### Phase 1: Infrastructure Setup

1. Create module directory structure
2. Create `CMakeLists.txt` with dependencies
3. Create `winqor_bluetooth.cpp` module bootstrap
4. Create `purpose.md`
5. Add `QOR_WINDOWSBLUETOOTH` define
6. Add to parent `CMakeLists.txt`

### Phase 2: API Wrapper

1. Create `winqor_api_bthprops` api_layer module
2. Bind radio enumeration functions
3. Bind radio info functions
4. Bind system state functions
5. Compile-verify against SDK headers

### Phase 3: Core Types

1. Create `types.h` with Bluetooth-specific types
2. Create `radioinfo.h` non-owning descriptor
3. Create `radiolist.h` RAII anchor
4. Implement enumeration logic in `.cpp` files
5. Handle lifetime and cleanup

### Phase 4: Integration with winqor_devices

1. Use `DeviceInfoList::GetClassDevs` to enumerate radio device interfaces
2. Cross-reference with `BluetoothFindFirstRadio` enumeration
3. Provide unified property access
4. Handle device interface details from `winqor_devices`

### Phase 5: Testing

1. Create test executable `QORTestWindowsBluetooth`
2. Test radio enumeration (read-only)
3. Test radio info retrieval
4. Test multiple concurrent enumerations (thread safety)
5. Document host-dependent tests (requires Bluetooth hardware)

## Device Enumeration Strategy

### Primary Enumeration Path

**Use Setup API (winqor_devices):**
```cpp
// Discover radio device interfaces
GUID radioGuid = { /* GUID_DEVINTERFACE_BLUETOOTH_RADIO */ };
DeviceInfoList list = DeviceInfoList::GetClassDevs(
  &radioGuid, 
  nullptr,  // all devices
  DeviceScanFlags::DeviceInstall | DeviceScanFlags::HasProblem,
  nullptr,  // local machine
  {});      // no owner window

// Enumerate devices
size_t count = list.DeviceCount();
for (size_t i = 0; i < count; ++i) {
  DeviceInfo device = list.At(i);
  // Get radio-specific properties via DeviceInterface
}
```

**Advantages:**
- Consistent with `winqor_devices` patterns
- Provides full property surface (registry, INF, drivers)
- Device interface details available
- No additional API needed

**Limitations:**
- May not expose all radio-specific fields from `BLUETOOTH_RADIO_INFO`
- Need to cross-reference with `BluetoothGetRadioInfo` for complete data

### Secondary Enumeration Path

**Use Bluetooth API directly:**
```cpp
// Enumerate radios using BluetoothFindFirstRadio
BLUETOOTH_FIND_RADIO_PARAMS params = { sizeof(BLUETOOTH_FIND_RADIO_PARAMS) };
HANDLE hRadio = nullptr;
HBLUETOOTH_RADIO_FIND hFind = BluetoothFindFirstRadio(&params, &hRadio);

if (hFind != nullptr) {
  do {
    // Get radio info
    BLUETOOTH_RADIO_INFO radioInfo = { sizeof(BLUETOOTH_RADIO_INFO) };
    BluetoothGetRadioInfo(hRadio, &radioInfo);
    // radioInfo.name, radioInfo.address, radioInfo.class
    
  } while (BluetoothFindNextRadio(hFind, &hRadio));
  
  BluetoothFindRadioClose(hFind);
  CloseHandle(hRadio);
}
```

**Advantages:**
- Direct access to `BLUETOOTH_RADIO_INFO` structure
- Complete radio-specific data
- Standard Bluetooth API surface

**Limitations:**
- Separate from `winqor_devices` infrastructure
- Different ownership model (handles vs device interfaces)

### Recommended Approach

**Use both paths:**
1. **Setup API path** for device interface enumeration, registry properties, and integration with `winqor_devices`
2. **Bluetooth API path** for complete radio information (`BLUETOOTH_RADIO_INFO`)
3. **Cross-reference** using device instance IDs or device paths

This provides:
- Consistency with `winqor_devices` architecture
- Complete radio data surface
- Full property access including registry and driver information

## Decisions Made

### Q1: IOCTL Surface Scope
**Decision:** Include user-accessible IOCTLs via `DeviceIoControl` on the radio device interface handle. This exposes advanced operations like `IOCTL_BTH_GET_LOCAL_INFO`, `IOCTL_BTH_GET_RADIO_INFO`, and `IOCTL_BTH_HCI_VENDOR_COMMAND` as part of the module's API surface.

### Q2: WinRT Integration
**Decision:** Legacy BthProps only. No WinRT wrapping. The module uses `bluetoothapis.h` / `Bthprops.lib` exclusively for enumeration and radio information. This keeps the module consistent with the rest of the Windows platform modules and avoids WinRT complexity.

### Q3: Device File Idiom
**Decision:** No Device File idiom for category 1 radios. Radios are infrastructure devices, not I/O streams. Present them as property-rich objects with identifiers and property accessors, not as connectable file objects.

### Q4: Experiment-Driven Discovery
**Decision:** Initial scope is documented APIs only. The module wraps the published `BthProps` APIs and the user-accessible IOCTLs from `bthioctl.h`. Experimental discovery of undocumented device properties or IOCTLs is deferred to future phases if needed.

### Q5: Thread Safety and Caching
**Decision:** Each enumeration is independent, no caching. `BluetoothFindFirstRadio` creates a fresh enumeration handle each call, and multiple threads can enumerate independently without conflict. No caching layer or change notification system in the initial design. The Bluetooth stack multiplexes access at the driver level.

## Implementation Plan

### Phase 1: Infrastructure Setup

1. Create module directory structure at `src/platform/os/windows/io/bluetooth/`
2. Create `CMakeLists.txt` with dependencies:
   - `qor_module`, `qor_error` - QOR core
   - `winqor_common` - `PrimitiveHandle`
   - `winqor_devices` - device interface enumeration
   - `winqor_api_bthprops` - Bluetooth API bindings (new module)
3. Create `winqor_bluetooth.cpp` module bootstrap
4. Create `purpose.md`
5. Add `QOR_WINDOWSBLUETOOTH` define to `src/configuration/configuration.h` or appropriate build config
6. Add to parent `CMakeLists.txt` in `src/platform/os/windows/io/`

### Phase 2: API Wrapper (winqor_api_bthprops)

1. Create `src/platform/os/windows/api_layer/bthprops/` directory
2. Create `winqor_api_bthprops` module with:
   - `purpose.md`
   - `radio.h` / `radio.cpp` - bindings for `BluetoothFindFirstRadio`, `BluetoothFindNextRadio`, `BluetoothFindRadioClose`, `BluetoothGetRadioInfo`, `BluetoothIsConnectable`
   - `winqor_api_bthprops.cpp` - module bootstrap
   - `CMakeLists.txt`
3. Use `qor_pp_useswinapi` pattern for runtime binding via `GetProcAddress`
4. Link against `Bthprops.lib`
5. Compile-verify against SDK headers (`bluetoothapis.h`)

### Phase 3: Core Types

1. Create `types.h` with:
   - `BluetoothAddress` (unsigned __int64)
   - `RadioClass` enum
   - `RadioInfoData` structure mirroring `BLUETOOTH_RADIO_INFO`
   - Advanced IOCTL structure types (mirroring `BTH_LOCAL_RADIO_INFO`, `BTH_RADIO_INFO`, `BTH_VENDOR_SPECIFIC_COMMAND`)
2. Create `radioinfo.h` non-owning descriptor following `DeviceInfo` pattern
3. Create `radiolist.h` RAII anchor following `DeviceInfoList` pattern
4. Implement enumeration logic in `radiolist.cpp`:
   - Use `winqor_devices::DeviceInfoList::GetClassDevs` for device interface enumeration
   - Use `winqor_api_bthprops::BthProps::BluetoothFindFirstRadio` for radio enumeration
   - Cross-reference device instance IDs and paths
5. Handle lifetime and cleanup:
   - `RadioList` owns enumeration handles and closes them in destructor
   - `RadioInfo` descriptors are non-owning, valid while `RadioList` is alive

### Phase 4: Advanced IOCTL Access

1. Create `radiocontrol.h` / `radiocontrol.cpp` with:
   - `OpenRadioInterface()` - opens device interface handle via `winqor_devices`
   - `GetLocalInfo()` - `IOCTL_BTH_GET_LOCAL_INFO` via `DeviceIoControl`
   - `GetRadioInfo()` - `IOCTL_BTH_GET_RADIO_INFO` via `DeviceIoControl`
   - `SendHciVendorCommand()` - `IOCTL_BTH_HCI_VENDOR_COMMAND` via `DeviceIoControl`
   - `DisconnectDevice()` - `IOCTL_BTH_DISCONNECT_DEVICE` via `DeviceIoControl`
2. Document that these IOCTLs are primarily for profile drivers but accessible from user mode via device interface handles
3. Include necessary structure definitions from `bthioctl.h` (mirror in module types, not include DDK header)

### Phase 5: Integration with winqor_devices

1. Use `winqor_devices::DeviceInfoList` for Setup API enumeration path
2. Use `winqor_devices::DeviceInterface` for opening radio device handles
3. Provide unified property access combining:
   - Device instance IDs from Setup API
   - Radio-specific fields from `BLUETOOTH_RADIO_INFO`
   - Advanced IOCTL data from `BTH_LOCAL_RADIO_INFO` and `BTH_RADIO_INFO`
4. Document the dual enumeration strategy:
   - Setup API for device interfaces, registry properties, driver info
   - Bluetooth API for complete radio information
   - IOCTL access for advanced operations

### Phase 6: Testing

1. Create test executable `QORTestWindowsBluetooth` in `test/platform/os/windows/io/bluetooth/`
2. Test radio enumeration (read-only):
   - Enumerate radios via `BluetoothFindFirstRadio`
   - Enumerate device interfaces via `winqor_devices::DeviceInfoList`
   - Cross-reference results
3. Test radio info retrieval:
   - Get `BLUETOOTH_RADIO_INFO` for each radio
   - Verify address, name, class fields
4. Test advanced IOCTL access (host-dependent):
   - Open radio device interface
   - Query `IOCTL_BTH_GET_LOCAL_INFO`
   - Query `IOCTL_BTH_GET_RADIO_INFO` for a known device (if available)
5. Test multiple concurrent enumerations (thread safety):
   - Spawn two threads, each enumerating independently
   - Verify no conflicts or handle leaks
6. Document host-dependent tests (requires Bluetooth hardware)
7. Add to CTest or document manual test procedure

## Shared Definitions (constants.h and structures.h)

The following definitions should be added to `src/platform/os/windows/common/` to provide portable-interface types without exposing SDK headers.

### Constants (add to `constants.h`)

**Device interface GUIDs:**
```cpp
namespace qor { namespace platform { namespace win {
  
  // Bluetooth radio device interface GUID (GUID_DEVINTERFACE_BLUETOOTH_RADIO)
  static constexpr GUID DevInterfaceBluetoothRadio = { 
    0xe38e3ee1, 0x4fe2, 0x4207, 
    { 0x9f, 0x6b, 0x2b, 0x65, 0x21, 0x5f, 0x7a, 0x15 } 
  };
  
  // Bluetooth Enumerator service GUID (BthEnum)
  static constexpr GUID DevInterfaceBluetoothEnumerator = { 
    // Discover from SDK if needed for advanced enumeration
  };
  
  // Bluetooth error codes
  static constexpr unsigned long ErrorBluetoothNotPresent = 0x7A;    // 122
  static constexpr unsigned long ErrorBluetoothNoAdapter = 0x7B;     // 123 (if exists)
  
}}} // qor::platform::win
```

**Note:** The exact GUID values should be verified against Windows SDK headers (`bthsdpdef.h`, `bluetoothapis.h`) during implementation.

### Structures (add to `structures.h`)

**Radio information mirrors:**
```cpp
namespace qor { namespace platform { namespace win {
  
  // Bluetooth address (mirrors __int64 from SDK)
  typedef unsigned __int64 BluetoothAddress;
  
  // Radio information structure (mirror of BLUETOOTH_RADIO_INFO)
  typedef struct _BluetoothRadioInfo
  {
    unsigned long size;                    // sizeof(BLUETOOTH_RADIO_INFO)
    BluetoothAddress address;              // Radio address
    unsigned long class;                   // Radio class of device
    wchar_t name[248];                     // Bluetooth device name (MAX_PATH * sizeof(wchar_t))
    // Additional fields as needed
  } BluetoothRadioInfo;
  
  // Enumeration parameters (mirror of BLUETOOTH_FIND_RADIO_PARAMS)
  typedef struct _BluetoothFindRadioParams
  {
    unsigned long size;                    // sizeof(BLUETOOTH_FIND_RADIO_PARAMS)
  } BluetoothFindRadioParams;
  
}}} // qor::platform::win
```

**Advanced IOCTL structure mirrors:**
```cpp
namespace qor { namespace platform { namespace win {
  
  // Local radio info (mirror of BTH_LOCAL_RADIO_INFO from bthioctl.h)
  typedef struct _BTHLocalRadioInfo
  {
    // Mirror fields from BTH_DEVICE_INFO
    BluetoothAddress address;
    unsigned long class;
    wchar_t name[MAX_PATH];
    
    // Mirror fields from BTH_RADIO_INFO
    unsigned short manufacturer;
    unsigned short flags;
    // Additional system-specific fields
  } BTHLocalRadioInfo;
  
  // Remote radio info (mirror of BTH_RADIO_INFO from bthioctl.h)
  typedef struct _BTHRadioInfo
  {
    BluetoothAddress address;
    unsigned long class;
    wchar_t name[MAX_PATH];
    unsigned short manufacturer;
    unsigned short flags;
    // Remote radio-specific fields
  } BTHRadioInfo;
  
  // Device info list (mirror of BTH_DEVICE_INFO_LIST)
  typedef struct _BTHDeviceInfoList
  {
    unsigned long numDevs;                 // Number of devices in array
    BTHRadioInfo deviceInfo[1];            // Variable-length array (use pointer in practice)
  } BTHDeviceInfoList;
  
  // Vendor-specific command (mirror of BTH_VENDOR_SPECIFIC_COMMAND)
  typedef struct _BTHVendorSpecificCommand
  {
    unsigned long size;
    unsigned short opcode;
    unsigned short ogf;
    unsigned long paramLen;
    unsigned char params[255];             // Variable-length parameter buffer
  } BTHVendorSpecificCommand;
  
}}} // qor::platform::win
```

**Note:** These structure mirrors are simplified representations. During implementation, verify field layouts against SDK/DDK headers and ensure correct packing and alignment. Some structures may use variable-length arrays or pointers that require special handling.

**Integration points:**
- `winqor_api_bthprops` api_layer uses these types for function signatures
- `winqor_bluetooth` module uses these types for its public interface
- SDK headers are only included in `.cpp` files, never in headers

This ensures the portable-header rule is maintained: no SDK types cross module boundaries, but the necessary constants and structures are available in the common headers for use by both the api_layer and the bluetooth module.

The `winqor_bluetooth` module provides category 1 Bluetooth radio management for Windows. It wraps:
- Legacy `BthProps.lib` APIs for radio enumeration and information
- User-accessible IOCTLs from `bthioctl.h` via `DeviceIoControl` for advanced operations
- Integrates with `winqor_devices` for device interface enumeration and property access

**Key design decisions:**
1. **Category 1 only:** Physical radios wired into this host, not paired devices or discovery
2. **No Device File idiom:** Radios are infrastructure devices, not I/O streams
3. **Legacy BthProps only:** No WinRT, consistent with other Windows platform modules
4. **Include user-accessible IOCTLs:** Advanced operations exposed via device interface handles
5. **Independent enumeration:** No caching, thread-safe independent enumeration handles

**Architecture:**
- Follows `winqor_devices` patterns: RAII anchors, non-owning descriptors, portable headers
- Dual enumeration: Setup API for device interfaces, Bluetooth API for radio info
- Advanced IOCTL access through `DeviceIoControl` on opened radio handles
- Module structure: `RadioList`, `RadioInfo`, `RadioControl` for different access patterns

**Implementation phases:**
1. Infrastructure setup (module structure, CMake, dependencies)
2. API wrapper (`winqor_api_bthprops` for `BthProps.lib` bindings)
3. Core types (enumeration, info structures, lifetime management)
4. Advanced IOCTL access (`DeviceIoControl` wrappers)
5. Integration with `winqor_devices` (unified property access)
6. Testing (enumeration, info retrieval, IOCTL access, thread safety)

---

**References:**
- Windows Bluetooth APIs: `bluetoothapis.h`, `BthProps.lib`, `bthprops.cpl`
- Bluetooth Driver Stack: https://learn.microsoft.com/en-us/windows-hardware/drivers/bluetooth/
- Radio IOCTLs: `bthioctl.h` (kernel DDK header, user-accessible via DeviceIoControl)
- Bluetooth IOCTLs documentation: https://learn.microsoft.com/en-us/windows-hardware/drivers/bluetooth/bluetooth-ioctls2
- Existing pattern: `winqor_devices` module design and implementation (`src/platform/os/windows/io/devices/`)