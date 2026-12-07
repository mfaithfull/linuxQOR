---
Type: Plan
Title: "Wrap the list core, element management and property families"
Parent: ../plan.md
Level: 2
Cursor: 0
Items:
  - Title: Wrap the list core - lifecycle, enumeration and list queries
    Status: Atomic
    Content:
  - Title: Wrap element management and the custom device property
    Status: Atomic
    Content:
  - Title: Wrap the device properties family
    Status: Atomic
    Content:
---

## Goal

Wrap the 28 `SetupApi` members of the list-core families (lifecycle 5, enumeration 2, list queries 3,
element management 7, device properties 9, custom device property 2) behind the `DeviceInfoList` /
`DeviceInfo` surface scaffolded by the parent's item 3, in three family slices, with D151-legal read-path
tests.

## Resume

Cursor 0 - all three items `Atomic`, none executed. This plan is terminal; the parent item becomes
`Refined` when the tree records its completion. Execute in cursor order: slice 1 lands the `winqor_gui`
link (D149/D154 §2) and the live-test pattern the later slices reuse.

## Context

- Parent goal (`../plan.md`): implement `winqor_devices` over all 314 `SetupApi` members per
  `docs/future/winqor_devicesDesign.md`. This plan is the parent's item 4 - the first slice of real
  wrappers - and proves the marshalling pattern (`cbSize` init, buffer/`RequiredSize` retry, A/W
  selection, `PrimitiveHandle` RAII) that items 5-6 and every later phase copy.
- Inputs (must be executed first): parent items 1-2 (vocabulary in `common/structures.h` /
  `common/constants.h`), parent item 3 (the `DeviceInfoList`/`DeviceInfo`/`DeviceInterface`/`DriverInfo`
  scaffold + `types.h` + the file-local marshalling helpers in `deviceinfolist.cpp`), and the sibling
  child `../../ApiRegistryAndRegKey/plan.md` (the `winqor_devices` target, `RegKey`, and the
  `test/devices` harness with `QORTestDevices` exist and build).
- Member assignments (measured from `api_layer/setup/setup.h`, 7 Dec 2026): lifecycle 5 (`:28-32` -
  `SetupDiGetClassDevs`, `SetupDiGetClassDevsEx`, `SetupDiCreateDeviceInfoList`,
  `SetupDiCreateDeviceInfoListEx`, `SetupDiDestroyDeviceInfoList`), enumeration 2 (`:36-37` -
  `SetupDiEnumDeviceInfo`, `SetupDiEnumDeviceInterfaces`), list queries 3 (`:41-43` -
  `SetupDiGetDeviceInfoListClass`, `...ListDetailA/W`), element management 7 (`:47-53` -
  `SetupDiCreateDeviceInfoA/W`, `SetupDiDeleteDeviceInfo`, `SetupDiOpenDeviceInfoA/W`,
  `SetupDiRegisterDeviceInfo`, `SetupDiCancelDriverInfoSearch`), device properties 9 (`:57-65` -
  `SetupDiGet/SetDeviceRegistryPropertyA/W`, `SetupDiGetDeviceInstanceIdA/W`,
  `SetupDiGetDevicePropertyKeys`, `SetupDiGetDevicePropertyW`, `SetupDiSetDevicePropertyW`), custom
  device property 2 (`:180-181` - `SetupDiGetCustomDevicePropertyA/W`).
- Design §4.1/§4.2 maps these to: `DeviceInfoList` construction (`CreateDeviceInfoListEx`), static
  `GetClassDevs`, `DeviceCount`/`At`/`FindByInstanceId`, `ListClass`/`Detail`, element management
  (`CreateDevice`/`OpenDevice`/`DeleteDevice`/`RegisterDevice`/`CancelDriverInfoSearch`), and
  `DeviceInfo` property verbs (registry property get/set, `DevPropKey` property get/set, property keys,
  custom property get). The list is the actor; the descriptor is the argument.
- A/W policy (root Context): public interface is wide-only (`std::wstring`); A/W selection happens
  inside the `.cpp`, so each A/W pair collapses to one portable method. `qor::GUID` <-> `::GUID`
  marshalling is field-for-field identical layout (`src/qor/essentials/datastructures/guid.h`:
  `Data1/Data2/Data3/Data4[8]`) and lives in the `.cpp`.
- Test policy (D151, hard constraint): read-path members get `QORTestDevices` cases asserting shape,
  not the presence of specific devices; mutating members are compile-verified and never executed.
- `Window` for `hwndParent` parameters: `qor::platform::win::Window`
  (`src/platform/os/windows/ui/gui/window.h:49`, target `winqor_gui`); nullable
  `qor::ref_of<Window>::type`, `HWND` extracted via `Window::GetHandle()` or passed null (D149).

## Decisions

- `docs/agent/decisions/D154.md` - the slice cut (three family slices, enumerated above) and the
  `hwndParent` wrapper shape; slice 1 lands the `winqor_gui` link.
- `docs/agent/decisions/D151.md` - read-path-only tests; shape-not-device assertions.
- `docs/agent/decisions/D149.md` - owner-window parameters are nullable `ref_of<Window>::type`; the
  `winqor_devices` target links `winqor_gui`.
- `docs/agent/decisions/D147.md` - the family partition is authoritative (context).

## Wrap the list core - lifecycle, enumeration and list queries

One pass over `deviceinfolist.h`/`.cpp` plus one wiring edit and one test file (10 SDK members ->
~9 portable methods) (9 units):

1. Edit `io/devices/CMakeLists.txt`: add `winqor_gui` to the `winqor_devices` link set (D149; first
   slice wrapping an `hwndParent` member - D154 §2).
2. `deviceinfolist.h` - constructors per design §4.1, one-to-one over the lifecycle members: default
   (empty list over `SetupDiCreateDeviceInfoList`, `setup.h:30`) and
   `(const qor::GUID& classGuid, const std::wstring& machineName)` (over `SetupDiCreateDeviceInfoListEx`,
   `:31`); `static DeviceInfoList GetClassDevs(const qor::GUID* classGuid, const std::wstring* enumerator,
   DeviceScanFlags flags, const std::wstring* machineName, qor::ref_of<Window>::type owner = {})` over
   `SetupDiGetClassDevs(Ex)` (`:28-29`); `Detach()` already declared by the scaffold - leave as is.
3. `deviceinfolist.cpp` - constructor bodies (handle capture into the existing `PrimitiveHandle`
   member) and the `GetClassDevs` static (A/W selection on `Enumerator`, `hwndParent` from `owner` or
   null).
4. `deviceinfolist.h` - enumeration: `size_t DeviceCount()` (over `SetupDiGetDeviceInfoListDetail`),
   `DeviceInfo At(size_t index)` (over `SetupDiEnumDeviceInfo`, `:36`, marshalling `SP_DEVINFO_DATA` ->
   `DeviceInfoData`) and `DeviceInterface EnumInterface(const DeviceInfo&, const qor::GUID&
   interfaceClassGuid, size_t index)` (over `SetupDiEnumDeviceInterfaces`, `:37` - the design §4.1
   `EnumInterfaces`, owned here by the family partition, D147); `deviceinfolist.cpp` bodies. End of
   enumeration surfaces through the api_layer's `CheckReturn` policy (`returncheck.h`) - the wrappers
   fold a failed `BOOL` into a clean count/stop, they do not let it escape as an error.
5. `deviceinfolist.h` - list queries: `qor::GUID ListClass()` (`SetupDiGetDeviceInfoListClass`) and
   `DeviceInfoListDetail Detail()` (`SetupDiGetDeviceInfoListDetail`, A/W pair collapsed to W);
   `deviceinfolist.cpp` bodies.
6. `deviceinfolist.cpp` - destructor: `SetupDiDestroyDeviceInfoList` unless `Detach()`ed (scaffold
   declared it; this is its first live use).
7. `test/devices/test_devicelist.cpp` - D151-legal cases: (a) `GetClassDevs` with present-device flags
   and a null class guid returns a non-null list whose `ListClass()` equals `null_guid` and whose
   `Detail()` carries a sane `cbSize`; (b) `DeviceCount()` equals the number of `At(i)` calls that
   succeed before the stop (shape only, no device assertion); (c) every `At(i)` descriptor's
   `ClassGuid()` equals `ListClass()`; (d) `EnumInterface` with an unused interface-class guid stops
   cleanly at index 0. USB-class variant: `GetClassDevs(&usbClassGuid, ...)` with the
   `GUID_DEVCLASS_USB` value copied from the SDK at edit time.
8. Edit `test/devices/CMakeLists.txt`: add `test_devicelist.cpp` to the `QORTestDevices` sources.
9. `deviceinfolist.cpp` - the `qor::GUID` <-> `::GUID` and `std::wstring` <-> `PCWSTR`/`PCSTR`
   file-local marshalling helpers if the scaffold left them as stubs (the scaffold item says they live
   here; this slice is their first consumer).

Inputs verified: parent items 1-3 executed (vocabulary + scaffold present); sibling child executed
(`winqor_devices` target and `test/devices` build); `setup.h:28-43` re-read at edit time; SDK
`GUID_DEVCLASS_USB` value copied from `um/devguid.h`, never from memory. Stop condition: `winqor_devices`
and `QORTestDevices` build exit 0 and the `QORTestDevices` executable exits 0 with all cases passing.

## Wrap element management and the custom device property

One pass over `deviceinfolist.h`/`.cpp` and `deviceinfo.h` plus one test file (9 SDK members -> ~6
portable methods) (7 units):

1. `deviceinfolist.h` - `DeviceInfo CreateDevice(const std::wstring& name, const qor::GUID& classGuid,
   const std::wstring& description, DeviceCreateFlags flags, qor::ref_of<Window>::type owner = {})`
   (`SetupDiCreateDeviceInfoA/W` collapsed to W); `deviceinfolist.cpp` body.
2. `deviceinfolist.h` - `DeviceInfo OpenDevice(const std::wstring& instanceId, DeviceOpenFlags flags,
   qor::ref_of<Window>::type owner = {})` and `DeviceInfo FindByInstanceId(const std::wstring&)` (the
   design routes `FindByInstanceId` over `SetupDiOpenDeviceInfo`); `deviceinfolist.cpp` bodies.
3. `deviceinfolist.h` - `bool DeleteDevice(DeviceInfo&)`, `bool RegisterDevice(DeviceInfo&,
   DeviceRegisterFlags flags)`, `bool CancelDriverInfoSearch()`; `deviceinfolist.cpp` bodies
   (`SetupDiDeleteDeviceInfo`, `SetupDiRegisterDeviceInfo` with a null compare proc,
   `SetupDiCancelDriverInfoSearch`).
4. `deviceinfo.h`/`.cpp` (or the list `.cpp` per the scaffold's descriptor state rule) -
   `RegProperty GetCustomProperty(const std::wstring& name)` over
   `SetupDiGetCustomDevicePropertyA/W` (collapsed to W), decoding `REG_*` type + buffer into the
   `types.h` `RegProperty` tagged value.
5. Descriptor plumbing: the native `SP_DEVINFO_DATA` + list index the descriptors hold (design §4.2 -
   state kept by the list's `.cpp`); verify against the scaffold's `deviceinfo.h` and extend only if the
   scaffold left it open.
6. `test/devices/test_deviceelements.cpp` - D151-legal case: `GetCustomProperty` with an absent
   property name on a real device returns an empty/failed `RegProperty` without throwing (negative
   read, shape only); every mutating member above is referenced from a compile-only TU or a
   `#if 0`-free compile-verification path per the D151 rule (compile-verified, never executed).
7. Edit `test/devices/CMakeLists.txt`: add `test_deviceelements.cpp`.

Inputs verified: slice 1 above built green and its tests pass. Stop condition: `winqor_devices` and
`QORTestDevices` build exit 0 and the `QORTestDevices` executable exits 0 with all cases passing.

## Wrap the device properties family

One pass over `deviceinfo.h`/`.cpp` plus one test file (9 SDK members -> ~6 portable methods) (7 units):

1. `deviceinfo.h` - `RegProperty GetRegistryProperty(unsigned long property)` and
   `void SetRegistryProperty(unsigned long property, const RegProperty& value)` over
   `SetupDiGet/SetDeviceRegistryPropertyA/W` (collapsed to W; the `RegPropertyType` decode/encode lives
   in the `.cpp`).
2. `deviceinfo.h` - `std::wstring InstanceId()` over `SetupDiGetDeviceInstanceIdA/W` (buffer/
   `RequiredSize` retry - the pattern's first wide-string consumer).
3. `deviceinfo.h` - `std::vector<DevPropKey> GetPropertyKeys()` over `SetupDiGetDevicePropertyKeys`
   (two-pass: count, then fill; `RequiredPropertyKeyCount` retry).
4. `deviceinfo.h` - `RegProperty GetProperty(const DevPropKey& key)` over `SetupDiGetDevicePropertyW`
   and `void SetProperty(const DevPropKey& key, const RegProperty& value, unsigned long flags)` over
   `SetupDiSetDevicePropertyW` (both already W-only in `setup.h:64-65`).
5. `.cpp` bodies for 1-4, including the `DevPropKey` <-> `DEVPROPKEY` and `RegProperty` <-> buffer
   marshalling helpers (file-local).
6. `test/devices/test_deviceprops.cpp` - D151-legal cases: `InstanceId()` of an enumerated device is
   non-empty and contains no embedded NULs; `GetPropertyKeys()` returns a vector whose size equals the
   count the two-pass call reports (shape only); `GetProperty`/`GetRegistryProperty` on a key known
   absent returns an empty `RegProperty` without throwing; setters compile-verified only.
7. Edit `test/devices/CMakeLists.txt`: add `test_deviceprops.cpp`.

Inputs verified: slice 2 above built green and its tests pass. Stop condition: `winqor_devices` and
`QORTestDevices` build exit 0 and the `QORTestDevices` executable exits 0 with all cases passing.