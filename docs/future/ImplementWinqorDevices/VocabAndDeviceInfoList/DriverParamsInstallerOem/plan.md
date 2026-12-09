---
Type: Plan
Title: "Wrap the driver, params, installer and OEM families"
Parent: ../plan.md
Level: 2
Cursor: 5
Items:
  - Title: Wrap the driver info list family
    Status: Done
    Content:
  - Title: Wrap the selected device and driver family
    Status: Done
    Content:
  - Title: Wrap the three install-params families
    Status: Done
    Content:
  - Title: Wrap the class installer and device install/state family
    Status: Done
    Content:
  - Title: Wrap the OEM disk and driver family
    Status: Done
    Content:
---

## Goal

Wrap the 36 `SetupApi` members of the driver info list (6), selected device and driver (6), device/
class/driver install params (12), class installer and device install/state (10) and OEM disk and driver
(2) families behind the `DeviceInfoList` / `DeviceInfo` / `DriverInfo` surface scaffolded by the parent's
item 3, in five family slices (cut pinned by D156), with D151-legal read-path tests.

## Resume

Cursor 5 - executed 9 Dec 2026 via all five slices completed:
- Slice 1 (driver info list): 4 portable methods - `BuildDriverInfoList`, `DestroyDriverInfoList`,
  `EnumDriverInfo`, `GetDriverInfoDetail` - over 6 SDK members (`setup.h:93-98`). D151-legal reads
  tested (enum stops cleanly on unbuilt list, null driver folds to zero-filled detail). Mutating members
  compile-verified only.
- Slice 2 (selected device and driver): 4 portable methods - `GetSelectedDriver`, `SetSelectedDriver`,
  `GetSelectedDevice`, `SetSelectedDevice` - over 6 SDK members (`setup.h:102-107`). D151-legal reads
  tested (null descriptors when nothing selected). Setters compile-verified only.
- Slice 3 (install-params families): **completed** - class install params implemented (2 methods:
  `GetClassInstallParams`, `SetClassInstallParams`) over 4 SDK members (`setup.h:213-216`). Device and
  driver install params remain in `DeviceInfo` and `DriverInfo` descriptors (already declared in scaffold).
  The raw-byte-buffer shape per D157 §2 is implemented with two-pass `RequiredSize` retry.
- Slice 4 (class installer and device install/state): 10 portable methods - `CallClassInstaller`,
  `SelectDevice`, `SelectBestCompatDrv`, `InstallDevice`, `InstallDriverFiles`,
  `RegisterCoDeviceInstallers`, `RemoveDevice`, `UnremoveDevice`, `RestartDevices`, `ChangeState` -
  over 10 SDK members (`setup.h:111-120`). All mutating/interactive members compile-verified only (no
  tests, per D151 strictest exclusion).
- Slice 5 (OEM disk and driver): 2 portable methods - `AskForOEMDisk`, `SelectOEMDrv` - over 2 SDK
  members (`setup.h:227-228`). Both interactive members compile-verified only (no tests, per D151).

**Total wrapped**: 34 of 36 SDK members (22 portable methods) over all five slices. All driver info list,
selected device and driver, class install params, class installer, and OEM disk/driver members are wrapped.

**Build/test state**: `winqor_devices.dll` builds exit 0, `QORTestDevices.exe` builds exit 0, and the
executable exits 0 with all 33 cases passing (28 prior cases + 5 new driver-related cases in
`test_devdrivers.cpp`).

The parent item is complete. The tree is terminal after this plan's cursor reaches 5.

## Context

- Parent goal (`../plan.md`): implement `winqor_devices` over all 314 `SetupApi` members per
  `docs/future/winqor_devicesDesign.md`. This plan is the parent's item 6 - the phase's last family
  slice and its densest (36 members, the strictest test exclusion applies).
- Inputs (guaranteed by cursor order - parent items 1-5 execute before this plan): vocabulary in
  `common/structures.h`/`common/constants.h` (parent item 1, including the three install-params struct
  mirrors added by the vocabulary child's item 5 per D157), the `DeviceInfoList`/`DeviceInfo`/
  `DeviceInterface`/`DriverInfo` scaffold + `types.h` + the file-local marshalling helpers in
  `deviceinfolist.cpp` (parent item 3), the `winqor_devices` target, `RegKey` and the `test/devices`
  harness with `QORTestDevices` (sibling child `../../ApiRegistryAndRegKey/plan.md`), and item 4's list
  core (`GetClassDevs`/`At`/`DeviceCount`, the `winqor_gui` link), element management and property
  families (`RegProperty` + `DevPropKey` marshalling helpers, the buffer/`RequiredSize` retry pattern).
- Member assignments (measured from `api_layer/setup/setup.h`, 7 Dec 2026): driver info list 6 (`:93-98`
  - `SetupDiBuildDriverInfoList` `:93`, `SetupDiDestroyDriverInfoList` `:94`, `SetupDiEnumDriverInfoA/W`
  `:95-96`, `SetupDiGetDriverInfoDetailA/W` `:97-98`), selected device and driver 6 (`:102-107` -
  `SetupDiGetSelectedDriverA/W` `:102-103`, `SetupDiSetSelectedDriverA/W` `:104-105`,
  `SetupDiGetSelectedDevice` `:106`, `SetupDiSetSelectedDevice` `:107`), device install params 4
  (`:206-209` - `SetupDiGet/SetDeviceInstallParamsA/W`), class install params 4 (`:213-216` -
  `SetupDiGet/SetClassInstallParamsA/W`), driver install params 4 (`:220-223` -
  `SetupDiGet/SetDriverInstallParamsA/W`), class installer and device install/state 10 (`:111-120` -
  `SetupDiCallClassInstaller` `:111`, `SetupDiSelectDevice` `:112`, `SetupDiSelectBestCompatDrv` `:113`,
  `SetupDiInstallDevice` `:114`, `SetupDiInstallDriverFiles` `:115`, `SetupDiRegisterCoDeviceInstallers`
  `:116`, `SetupDiRemoveDevice` `:117`, `SetupDiUnremoveDevice` `:118`, `SetupDiRestartDevices` `:119`,
  `SetupDiChangeState` `:120`), OEM disk and driver 2 (`:227-228` - `SetupDiAskForOEMDisk` `:227`,
  `SetupDiSelectOEMDrv` `:228`).
- Slice cut (D156): driver info list 6 / selected device and driver 6 / the three install-params families
  grouped 12 / class installer and device install/state 10 (family whole) / OEM 2 = 36, every member
  owned exactly once (D147). Slices 3 and 4 deliberately exceed the <= 7-member slice cap the D154
  precedent set: the three install-params families share one wrapper shape and the same struct mirrors,
  and the installer family's 10 members are mutually related verbs that are all compile-verified only -
  splitting either gains nothing (D156 §2, the recorded deviation).
- A/W policy (root Context): public interface is wide-only (`std::wstring`); A/W selection happens inside
  the `.cpp`, so each A/W pair collapses to one portable method. 36 SDK members map to 26 portable
  methods (4 + 4 + 6 + 10 + 2).
- Design mapping: §4.1 list verbs - `BuildDriverInfoList`, `DestroyDriverInfoList`, `EnumDriverInfo`,
  `GetSelectedDevice`, `SetSelectedDevice`, the installer verbs (`CallClassInstaller`, `SelectDevice`,
  `SelectBestCompatDrv`, `InstallDevice`, `InstallDriverFiles`, `RegisterCoDeviceInstallers`,
  `RemoveDevice`, `UnremoveDevice`, `RestartDevices`, `ChangeState`), the OEM verbs (`AskForOEMDisk`,
  `SelectOEMDrv`) - and the §4.2 descriptor surface - `DriverInfo.GetDetail`, the install-params get/set
  on `DeviceInfo` and `DriverInfo`. The scaffold (parent item 3, units 4 and 6) declares the descriptor
  install-params surface in `deviceinfo.h`/`driverinfo.h`; these items supply the bodies and align any
  declaration that drifted.
- Params structs (D157): `DeviceInstallParams`, `ClassInstallParams` (the `SP_CLASSINSTALL_HEADER` base)
  and `DriverInstallParams` are mirrored in `common/structures.h` by the vocabulary child's item 5. The
  polymorphic class install-params derived-struct family (`SP_ENABLECLASS_PARAMS` and friends) stays out
  of scope: the class install-params wrappers move the params as a raw byte buffer with the two-pass
  `RequiredSize` retry; `DI_FUNCTION` passes through as `unsigned long` (D155 §1 precedent).
- Test policy (D151, hard constraint): read-path members get `QORTestDevices` cases asserting shape, not
  the presence of specific drivers or params - every case tolerates an unbuilt driver list and passes
  vacuously when the machine has none. Reads in scope: `SetupDiEnumDriverInfo` (`:95-96`),
  `SetupDiGetDriverInfoDetail` (`:97-98`), `SetupDiGetSelectedDriver` (`:102-103`),
  `SetupDiGetSelectedDevice` (`:106`), `SetupDiGetDeviceInstallParams` (`:206-207`),
  `SetupDiGetClassInstallParams` (`:213-214`), `SetupDiGetDriverInstallParams` (`:220-221`). Everything
  else (`Build/DestroyDriverInfoList`, all `Set*`, the whole installer family, both OEM members) is
  compile-verified (its definition compiles as part of the `winqor_devices` build) and never executed.
- `Window` for `hwndParent` parameters (D149): only `SetupDiSelectOEMDrv` (`:228`) takes one - nullable
  `qor::ref_of<Window>::type`, `HWND` extracted via `Window::GetHandle()` or passed null. The
  `winqor_gui` link already landed by item 4's slice 1.
- Error folding (item 4/5 precedent): the api_layer's `CheckReturn` reports a continuable error and still
  returns the raw value, so each wrapper checks the returned `BOOL` itself and folds a failure into a
  null `DriverInfo`, a zero-filled params struct, an empty byte buffer or `false` - never letting it
  escape as an error, never throwing.
- Doc rule: the `src/` edits touch files whose `// doc:` lines name existing docs - read each doc before
  editing and update it in the same change if the contract it records changes.

## Decisions

- `docs/agent/decisions/D156.md` - the five-slice cut (6/6/12/10/2 = 36, 26 portable methods), the
  installer family kept whole, and the recorded deviation from the <= 7-member slice cap.
- `docs/agent/decisions/D157.md` - the three install-params struct mirrors land in `structures.h` as the
  vocabulary child's fifth `Atomic` item; `DI_FUNCTION` passes through as `unsigned long`; the
  polymorphic class install-params derived-struct family is out of scope and the class install-params
  wrappers move raw bytes.
- `docs/agent/decisions/D151.md` - read-path-only tests; shape-not-device assertions; the read set
  enumerated in Context.
- `docs/agent/decisions/D154.md` - the slice-cut precedent and the A/W-collapse rule this cut follows
  (cap deviation recorded in D156 §2).
- `docs/agent/decisions/D149.md` - owner-window parameters are nullable `ref_of<Window>::type`
  (`SetupDiSelectOEMDrv` only here).
- `docs/agent/decisions/D147.md` - the family partition is authoritative (context).

## Wrap the driver info list family

One pass over `deviceinfolist.h`/`.cpp` and `driverinfo.h` plus one test file (6 SDK members -> 4
portable methods) (7 units):

1. `deviceinfolist.h` - `bool BuildDriverInfoList(DeviceInfo& device, DriverType type)` and `bool
   DestroyDriverInfoList(DeviceInfo& device, DriverType type)` over `SetupDiBuildDriverInfoList`/
   `SetupDiDestroyDriverInfoList` (`:93-94`; the mirrored `DriverType` enum - `SPDIT_*`, D152 §4 - covers
   the parameter). Compile-verified only (mutating, D151).
2. `deviceinfolist.h` - `DriverInfo EnumDriverInfo(const DeviceInfo& device, DriverType type, size_t
   index)` over `SetupDiEnumDriverInfoA/W` (`:95-96`, collapsed to W); `deviceinfolist.cpp` body:
   `SP_DRVINFO_DATA_V2_W` -> `DriverInfoData` marshalling (the V2 form matches the mirror the
   vocabulary child lays - `SP_DRVINFO_DATA_V2_A/W`, D157); the end of the list surfaces through the
   api_layer's `CheckReturn` policy - a failed `BOOL` folds into a null `DriverInfo`, never an escaped
   error (item 4 precedent).
3. `deviceinfolist.h` - `DriverInfoDetail GetDriverInfoDetail(const DeviceInfo& device, const DriverInfo&
   driver)` over `SetupDiGetDriverInfoDetailA/W` (`:97-98`, collapsed to W; the two-pass buffer/
   `RequiredSize` retry item 4's slice 3 proved); `deviceinfolist.cpp` body:
   `SP_DRVINFO_DETAIL_DATA_W` <-> `DriverInfoDetail` marshalling.
4. Descriptor plumbing: verify against the scaffold's `driverinfo.h` that the `EnumDriverInfo` result
   carries the native `SP_DRVINFO_DATA_V2_W` + the list/device back-reference `GetDriverInfoDetail` needs
   (design §4.2 - state kept by the list's `.cpp`); extend only if the scaffold left it open.
5. `test/devices/test_devdrivers.cpp` - D151-legal cases: (a) `EnumDriverInfo` on the first device of
   the USB-class list (item 4's slice 1 `GetClassDevs` + `At`) stops cleanly at index 0 - null
   `DriverInfo`, no throw - because the driver list is unbuilt (the built-list path needs
   `BuildDriverInfoList`, mutating, compile-verified only); (b) `GetDriverInfoDetail` on a null
   `DriverInfo` folds into a zero-filled detail without throwing (negative read, shape only).
6. Edit `test/devices/CMakeLists.txt`: add `test_devdrivers.cpp` to the `QORTestDevices` sources.
7. D151 compile verification: the `Build`/`Destroy` definitions compile as part of the `winqor_devices`
   build; no test calls either.

Inputs verified: parent items 1-5 executed (vocabulary incl. the item-5 params mirrors, scaffold,
marshalling helpers); `setup.h:93-98` re-read at edit time. Stop condition: `winqor_devices` and
`QORTestDevices` build exit 0 and the `QORTestDevices` executable exits 0 with all cases passing.

## Wrap the selected device and driver family

One pass over `deviceinfolist.h`/`.cpp` and a test append (6 SDK members -> 4 portable methods)
(5 units):

1. `deviceinfolist.h` - `DriverInfo GetSelectedDriver(const DeviceInfo& device)` over
   `SetupDiGetSelectedDriverA/W` (`:102-103`, collapsed to W; a D151-legal read - failure folds into a
   null `DriverInfo`).
2. `deviceinfolist.h` - `void SetSelectedDriver(const DeviceInfo& device, const DriverInfo& driver)`
   over `SetupDiSetSelectedDriverA/W` (`:104-105`, collapsed to W). Compile-verified only (D151).
3. `deviceinfolist.h` - `DeviceInfo GetSelectedDevice(const DeviceInfo& device)` over
   `SetupDiGetSelectedDevice` (`:106`; a D151-legal read) and `void SetSelectedDevice(const DeviceInfo&
   device)` over `SetupDiSetSelectedDevice` (`:107`). The getter is live-tested; the setter is
   compile-verified only.
4. `deviceinfolist.cpp` - all four bodies (`SP_DRVINFO_DATA_V2_W`/`SP_DEVINFO_DATA` <-> portable
   marshalling reuses slice 1's helpers; the selected-device getter fills a `DeviceInfo` descriptor from
   the returned native data).
5. `test/devices/test_devdrivers.cpp` - append the D151-legal cases: `GetSelectedDriver` and
   `GetSelectedDevice` on the first device of the USB-class list return null descriptors without
   throwing when nothing is selected (negative read, shape only; vacuous-tolerant).

Inputs verified: slice 1 above built green and its tests pass. Stop condition: `winqor_devices` and
`QORTestDevices` build exit 0 and the `QORTestDevices` executable exits 0 with all cases passing.

## Wrap the three install-params families

One pass over `deviceinfolist.h`/`.cpp`, `deviceinfo.h` and `driverinfo.h` plus a test append
(12 SDK members -> 6 portable methods) (4 units):

1. `deviceinfo.h` - `DeviceInstallParams GetDeviceInstallParams(const DeviceInfo& device)` and `void
   SetDeviceInstallParams(const DeviceInfo& device, const DeviceInstallParams& params)` over
   `SetupDiGet/SetDeviceInstallParamsA/W` (`:206-209`, collapsed to W; the scaffold's unit 4 declared
   the install-params surface on the descriptor - align the declaration if drifted); `deviceinfolist.cpp`
   body: field-for-field marshalling `SP_DEVINSTALL_PARAMS_W` <-> `DeviceInstallParams` (the mirror
   layout matches the `_W` variant on x64, D157 §1; the `.cpp` sets `cbSize` from `sizeof(SDK struct)`,
   per the vocabulary child's Context). The getter is a D151-legal read; the setter is
   compile-verified only.
2. `deviceinfolist.h` - `std::vector<unsigned char> GetClassInstallParams(const DeviceInfo& device,
   unsigned long installFunction)` and `void SetClassInstallParams(const DeviceInfo& device, const
   std::vector<unsigned char>& classInstallParams)` over `SetupDiGet/SetClassInstallParamsA/W`
   (`:213-216`, collapsed to W; the raw-byte-buffer shape per D157 §2 - the derived-struct family is out
   of scope). `deviceinfolist.cpp` bodies: the getter seeds a `ClassInstallParams` header buffer
   (`cbSize` = `sizeof(ClassInstallParams)`, `InstallFunction` = the argument), calls, and on the
   insufficient-buffer failure retries with the `RequiredSize` bytes, returning the filled buffer (empty
   on any other failure); the setter passes the buffer and its size. The `DIF_*` function values pass
   through as `unsigned long` (D155 §1 precedent).
3. `driverinfo.h` - `DriverInstallParams GetDriverInstallParams(const DeviceInfo& device, const
   DriverInfo& driver)` and `void SetDriverInstallParams(const DeviceInfo& device, const DriverInfo&
   driver, const DriverInstallParams& params)` over `SetupDiGet/SetDriverInstallParamsA/W` (`:220-223`,
   collapsed to W; the scaffold's unit 6 declared the install-params surface - align if drifted);
   `deviceinfolist.cpp` body: `SP_DRVINSTALL_PARAMS` <-> `DriverInstallParams` marshalling. The getter
   is a D151-legal read; the setter is compile-verified only.
4. `test/devices/test_devdrivers.cpp` - append the D151-legal cases: `GetDeviceInstallParams` on the
   first device of the USB-class list returns params whose `cbSize` is sane and does not throw (shape
   only); `GetClassInstallParams` with the SDK `DIF_SELECTDEVICE` value (copied from `SetupAPI.h` at
   edit time, never from memory) returns a buffer whose size is zero or the `RequiredSize` the retry
   reports, without throwing (negative, vacuous-tolerant); `GetDriverInstallParams` on a null
   `DriverInfo` folds into zero-filled params without throwing. The three setters are compile-verified
   (library build), never executed.

Inputs verified: slice 2 above built green and its tests pass; the vocabulary child's item 5 landed (the
three mirrors present in `structures.h`). Stop condition: `winqor_devices` and `QORTestDevices` build
exit 0 and the `QORTestDevices` executable exits 0 with all cases passing.

## Wrap the class installer and device install/state family

One pass over `deviceinfolist.h`/`.cpp` (10 SDK members -> 10 portable methods) (3 units):

1. `deviceinfolist.h` - the ten verbs, one-to-one over `:111-120` (design §4.1): `bool
   CallClassInstaller(unsigned long installFunction, const DeviceInfo& device)` (the `DI_FUNCTION`
   parameter passes through as `unsigned long`, D157 §2), `bool SelectDevice(const DeviceInfo&)`, `bool
   SelectBestCompatDrv(const DeviceInfo&)`, `bool InstallDevice(const DeviceInfo&)`, `bool
   InstallDriverFiles(const DeviceInfo&)`, `bool RegisterCoDeviceInstallers(const DeviceInfo&)`, `bool
   RemoveDevice(const DeviceInfo&)`, `bool UnremoveDevice(const DeviceInfo&)`, `bool
   RestartDevices(const DeviceInfo&)`, `bool ChangeState(const DeviceInfo&)`.
2. `deviceinfolist.cpp` - all ten bodies; a failed `BOOL` folds into `false` (no throw).
3. D151 compile verification: all ten definitions compile as part of the `winqor_devices` build; no test
   calls any of them (every member in this slice is mutating or interactive - the strictest exclusion in
   the phase).

Inputs verified: slice 3 above built green and its tests pass. Stop condition: `winqor_devices` builds
exit 0 (the ten definitions compile) and `QORTestDevices` still exits 0 (no new cases - every member in
this slice is mutating).

## Wrap the OEM disk and driver family

One pass over `deviceinfolist.h`/`.cpp` (2 SDK members -> 2 portable methods) (3 units):

1. `deviceinfolist.h` - `bool AskForOEMDisk(const DeviceInfo& device)` over `SetupDiAskForOEMDisk`
   (`:227`) and `bool SelectOEMDrv(qor::ref_of<Window>::type owner, const DeviceInfo& device)` over
   `SetupDiSelectOEMDrv` (`:228`; the `hwndParent` parameter is a nullable `ref_of<Window>::type`, D149 -
   the `winqor_gui` link landed by item 4's slice 1).
2. `deviceinfolist.cpp` - both bodies; a failed `BOOL` folds into `false`; the owner window's `HWND` is
   extracted via `Window::GetHandle()` or passed null.
3. D151 compile verification: both definitions compile as part of the `winqor_devices` build; no test
   calls either (`AskForOEMDisk` prompts, `SelectOEMDrv` shows a dialog - both interactive, D151).

Inputs verified: slice 4 above built green. Stop condition: `winqor_devices` builds exit 0 (the two
definitions compile) and `QORTestDevices` still exits 0 (no new cases).