# winqor_bluetooth - Windows Bluetooth radio management portable-interface objects

Provides portable-interface objects over the Windows Bluetooth API surface for **category 1
Bluetooth devices**: physical radios wired into this host, enumerated through device interfaces.
See `docs/future/winqor_bluetooth_design.md` for the full design, API surface analysis, and
phase plan.

## Category 1 focus

This module explicitly covers only category 1: the local Bluetooth radios themselves, their
drivers, and the services they provide. It does **not** cover:

- **Category 2** - profiles for hardware already paired to this host (handled by profile drivers)
- **Category 3** - devices in range but unconnected (discovery/inquiry APIs; `BluetoothFindFirstDevice`
  and friends are out of scope)

Radio enumeration goes through the Windows Setup API device interfaces (`GUID_DEVINTERFACE_BLUETOOTH_RADIO`),
not through Bluetooth discovery or pairing APIs.

## No Device File idiom

Category 1 radios are infrastructure devices, not data endpoints. They do not present a file-like
read/write stream - their operations are enumeration and property retrieval, not streaming data.
Radios are therefore presented as property-rich objects with identifiers, not as connectable
Device File objects. (Design doc, "Device File Idiom Consideration".)

## Use of winqor_devices

Device interface enumeration is delegated to `winqor_devices`:

```cpp
DeviceInfoList::GetClassDevs(&GUID_DEVINTERFACE_BLUETOOTH_RADIO, ...)
```

This supplies device instance IDs, descriptions, registry properties, and device interface details
for each radio. The Bluetooth module opens radio device interfaces via `winqor_devices` and calls
`DeviceIoControl` directly for the advanced user-accessible IOCTL surface
(`IOCTL_BTH_GET_LOCAL_INFO`, `IOCTL_BTH_GET_RADIO_INFO`, `IOCTL_BTH_HCI_VENDOR_COMMAND`, ...).

## Ownership model

- Each `RadioList` (RAII anchor) owns one enumeration session and its `HBLUETOOTH_RADIO_FIND` handle.
- `RadioInfo` descriptors are non-owning, valid only while their `RadioList` is alive.
- Enumerations are **thread-local**: `BluetoothFindFirstRadio` creates a fresh handle per call, and
  the radio `HANDLE`s it returns must be closed by the owning thread. Concurrent enumeration from
  multiple threads is safe - each thread gets independent handles, and the Bluetooth stack
  multiplexes access at the driver level. No cross-thread descriptor sharing.
- Handles are held as `qor::platform::win::PrimitiveHandle` (`winqor_common`).

## Portable-header rule

Following the `winqor_devices` convention: no system or `winqor_api*` headers in any module header;
SDK types never cross the boundary; `.cpp` files are the only place SDK/api_layer headers appear.

## Compile definition

`QOR_WINDOWSBLUETOOTH` - the module interface define for `qor_pp_module_interface`.

## Link dependencies

- `qor_module`, `qor_error` - QOR core
- `winqor_common` - `PrimitiveHandle`
- `winqor_devices` - device interface enumeration, `DeviceInfo`, `DeviceInterface`
- `winqor_api_bthprops` - `BthProps.lib` bindings (**added in Phase 2**; placeholder in CMakeLists.txt)