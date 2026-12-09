---
Type: Plan
Title: "Wrap the list core, element management and property families"
Parent: ../plan.md
Level: 2
Cursor: 3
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

Cursor 3 - all three family slices executed; this plan is terminal and complete. Slice 3 (device
properties family) executed 9 Dec 2026. The nine SDK members (`setup.h:57-65`) are wrapped behind
`DeviceInfo` as six wide-only portable methods: `GetRegistryProperty`/`SetRegistryProperty` over
`SetupDiGet/SetDeviceRegistryPropertyA/W`, `InstanceId` over `SetupDiGetDeviceInstanceIdA/W`,
`GetPropertyKeys` over `SetupDiGetDevicePropertyKeys`, `GetProperty`/`SetProperty` over
`SetupDiGet/SetDevicePropertyW`. The api_layer's `CheckReturn<BOOL, BoolCheck>` is RETAINED on all nine
device-property members; each getter pushes an `ExpectedBufferLengthHandler` that swallows the recoverable
outcomes on `Severity::Continuable_Error` - `ERROR_INSUFFICIENT_BUFFER` 122 (resize and retry),
`ERROR_INVALID_DATA` 13 (custom property absent), `ERROR_NOT_FOUND`, and `ERROR_INVALID_REG_PROPERTY`
(0xE0000209, registry property absent) - sizing the buffer through a `RequiredSize == 0` probe rather than a
fixed one and mapping the absent outcome to `RegNone`; the setters run with no handler. The slice-1/2
methods (`ClassGuid`, `GetCustomProperty`) are preserved verbatim, not refactored onto the new helpers.
`test/devices/test_deviceprops.cpp` adds four D151-legal cases: `InstanceId()` non-empty without embedded
NULs, `GetPropertyKeys()` two-pass count consistency, an absent registry-property read returns `RegNone`
without throwing, and the setters compile-verified via address-of. `winqor_devices.dll`,
`winqor_api_kernel.dll` and `QORTestDevices.exe` build exit 0; the executable exits 0 with all 15 cases
passing. The parent item records this completion. Next action: none - this plan is terminal.

Slice-1 execution findings the later slices and the parent must carry:

1. **The enumeration stop is a normal `FALSE`, so the api_layer's `CheckReturn` was misapplied - fixed at
   the api_layer, not folded in the wrapper.** `SetupDiEnumDeviceInfo`/`SetupDiEnumDeviceInterfaces`
   return FALSE past the last element/interface, which is a normal enumeration stop, not an error. The
   api_layer wrapped them in `CheckReturn<BOOL, BoolCheck>`, which raised on that FALSE; the api_layer's
   own `Win32ErrorHandler` (pushed per call, `errorhandler.cpp:74-85`) declines `Continuable`/`Serious`, so
   it escalated to a `throw qor::Serious` and the test's `TestIssueHandler` was shadowed and never reached.
   Fixed by removing the `CheckReturn` from both members (`devinfo.cpp:77-96`) and returning the raw
   `Library::Call` BOOL, so the wrappers receive a clean BOOL with no issue raised and `deviceinfolist.cpp`
   carries no try/catch. The rule for later slices: `CheckReturn` is misapplied wherever a FALSE is a normal
   outcome; where an actual error IS expected, the `DeviceInfoList` function puts a suitable error handler
   on the stack to deal with it before it escalates to an exception.
2. **`DeviceCount()` is an enumeration loop, not `SetupDiGetDeviceInfoListDetail`.** The plan named the
   detail call, but `SP_DEVINFO_LIST_DETAIL_DATA_W` carries no element count, so `DeviceCount()` counts via
   `SetupDiEnumDeviceInfo` - the same source `At(i)` uses - which is what test case (b) requires for
   count/enumeration consistency.
3. **The portable `DeviceInfoListDetail` is field-copied, not reinterpreted.** Its `MaxMachineNameLen`
   (263) is not layout-identical to the native `MAX_MACHINE_NAME_LEN`, so `Detail()` copies field by field
   from a native `::SP_DEVINFO_LIST_DETAIL_DATA_W` rather than `reinterpret_cast`.
4. **`DeviceInfo::ClassGuid()` re-enumerates over the owning list's handle** (`deviceinfo.cpp`), because the
   descriptor holds no native struct of its own (design §4.2). With the api_layer returning the raw BOOL, a
   valid index yields TRUE and a past-the-end index yields FALSE -> `qor::null_guid`, with no issue raised.

Slice-2 execution findings the later slices and the parent must carry:

1. **`CheckReturn<BOOL, BoolCheck>` is retained on `SetupDiGetCustomDevicePropertyA/W` - FALSE is an error and
   is not folded into the wrapper.** `DeviceInfo::GetCustomProperty` (`deviceinfo.cpp`) pushes an
   `ExpectedBufferLengthHandler` that returns true (swallows the issue) only for `ERROR_INSUFFICIENT_BUFFER`
   (122) or `ERROR_INVALID_DATA` (13) on a `Continuable` error; every other failure propagates.
   `Win32ErrorHandler` (`errorhandler.cpp`) forwards to its parent `IssueHandler<ErrorBase>` when it cannot
   resolve the error, so the `ExpectedBufferLengthHandler` is reached. Rule for later slices: where a FALSE is
   a recoverable outcome, put the matching handler on the stack in the wrapper; do not remove the api_layer's
   check.
2. **`DeviceInfo::GetCustomProperty` sizes the buffer through a `RequiredSize` probe, not a fixed buffer.** It
   re-enumerates over the owning list's handle (same pattern as `ClassGuid()`), calls
   `SetupDiGetCustomDevicePropertyW` with a null buffer to obtain `RequiredSize`; `RequiredSize == 0` means the
   property is absent -> `RegNone`, otherwise the buffer is resized to `RequiredSize` and the property is read
   and decoded by `RegPropertyType` (RegNone=0, RegSz=1, RegExpandSz=2, RegBinary=3, RegDword=4, RegQword=11).
3. **Root-cause fix: `ThreadHeap::ThreadHeap()` must be transparent to `GetLastError` (`heap.cpp`).** The
    `ICurrentThread` thread-singleton is constructed on the first error raise; its ctor builds `ThreadHeap`,
    which calls `api::Kernel32::HeapCreate(HEAP_NO_SERIALIZE, 0, 0)`. `HeapCreate` succeeds (returns a valid
    handle) but clobbers `GetLastError` from 13 (`ERROR_INVALID_DATA`, the real absent-property code) to 6
    (`ERROR_INVALID_HANDLE`) before any handler ran, so the handlers saw the wrong code. Fixed by saving and
    restoring `GetLastError` around the `HeapCreate` call in `ThreadHeap::ThreadHeap()` (platform code only;
    no Win32 in `ErrorBase`/`Where`/`qor::CurrentThread`). General rule: any Win32 call that can clobber
    last-error on success must save/restore it in platform code; cross-platform code stays Win32-free.
4. **The mutating members (CreateDevice, OpenDevice, DeleteDevice, RegisterDevice, CancelDriverInfoSearch) are
   compile-verified via address-of in `test_deviceelements.cpp`**, never executed, per D151. The three D151-legal
   test cases are: absent custom property returns `RegNone`, null-list custom property returns `RegNone`, and
    the compile-verification case.

Slice-3 execution findings the later slices and the parent must carry:

1. **`ERROR_INVALID_REG_PROPERTY` (0xE0000209) is the absent-registry-property code, not
   `ERROR_INVALID_DATA` (13).** `SetupDiGet/SetDeviceRegistryProperty*` return 0xE0000209 when the device
   does not expose a registry property. Verified by a raw Win32 multi-code probe on a real device:
   `0x80000000` -> 0xE0000209 size 0 (absent), `0x07` SPDRP_CLASS -> 122 size 14 (present), `0x22`
   SPDRP_INSTALL_STATE -> 122 size 4 (present), `0xFF` -> 0xE0000209 size 0. The constant is defined at SDK
   `um\SetupAPI.h:1867` as `(APPLICATION_ERROR_MASK|ERROR_SEVERITY_ERROR|0x209)` via an unconditional
   `#define` (reachable through `setup.h:12` `#include <setupapi.h>`). The handler now swallows it on
   `Continuable_Error` alongside the other recoverable codes; the handler's comment block was rewritten to
   attribute `ERROR_INVALID_DATA` to custom properties and `ERROR_INVALID_REG_PROPERTY` to registry
   properties.
2. **`GetLastErrorAsString()` clobbers `GetLastError` and must restore it.** `FormatMessageA` on
   0xE0000209 finds no message and sets last error to 317 (`ERROR_MR_MID_NOT_FOUND`), so the parent
   `Win32ErrorHandler` saw 317 instead of 0xE0000209. Fixed in `errorhandler.cpp`: after `LocalFree`,
   `if(::GetLastError() != errorMessageID) { SetLastError(errorMessageID); }`. Rule: any Win32 diagnostic
   path that can clobber last-error must restore it before returning.
3. **The scaffold declared the property setters `bool`, not `void`.** This plan's text said
   `void SetRegistryProperty`/`void SetProperty`; the scaffold's `deviceinfo.h` declares `bool`. Kept the
   scaffold's `bool` (deviation recorded here); the compile-verification tests use address-of, which is
   agnostic to the return type.
4. **`ExpectedBufferLengthHandler` is not exported from `winqor_devices.dll`** (LNK2001 if the test links
   it), so `test_deviceprops.cpp` carries its own `InsufficientBufferSwallower`; the DLL's export surface was
   deliberately not widened.
5. **`SetupDiGetDeviceInstanceIdW` sizes are in characters, not bytes.** The `FindByInstanceId` precedent's
   latent char/byte bug is recorded; the wide-string readers here size accordingly.
6. **`DEVPROP_TYPE_*` numbering differs from `REG_*`** (verified from SDK `shared\devpropdef.h`):
   `NULL`=0x01, `BYTE`=0x03, `INT32`=0x06, `UINT32`=0x07, `INT64`=0x08, `UINT64`=0x09, `GUID`=0x0D,
   `FILETIME`=0x10, `STRING`=0x12, `STRING_LIST`=`STRING|DEVPROP_TYPEMOD_LIST`, `BINARY`=`BYTE|
   DEVPROP_TYPEMOD_ARRAY` (0x1003). There is no `DEVPROP_TYPE_BOOL`. The file-local decode/encode helpers
   map between these and the portable `RegPropertyType`.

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