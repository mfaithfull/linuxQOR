---
Type: Plan
Title: "Establish the shared vocabulary and the DeviceInfoList anchor"
Parent: ../plan.md
Level: 1
Cursor: 5
Items:
  - Title: Add the portable structs and enums to structures.h
    Status: Refined
    Content: ./PortableStructsAndEnums/plan.md
  - Title: Add property keys and icon sizes to constants.h
    Status: Refined
    Content: ./PropertyKeysAndIconSizes/plan.md
  - Title: Scaffold DeviceInfoList, the descriptor headers and types.h
    Status: Atomic
    Content:
  - Title: Wrap the list core, element management and property families
    Status: Refined
    Content: ./ListCoreElementProperty/plan.md
  - Title: Wrap the interface families and the device reg keys
    Status: Refined
    Content: ./InterfaceFamiliesRegKeys/plan.md
  - Title: Wrap the driver, params, installer and OEM families
    Status: Refined
    Content: ./DriverParamsInstallerOem/plan.md
---

## Goal

Land the shared-tree portable vocabulary and the `DeviceInfoList`/`DeviceInfo`/`DeviceInterface`/
`DriverInfo` scaffold, then wrap the 86 `SetupApi` members assigned to this phase, proving the
marshalling pattern every later phase copies.

## Resume

Cursor 5 - item 5 (the interface families and the device reg keys) executed 9 Dec 2026 via its terminal child
`./InterfaceFamiliesRegKeys/plan.md` (all four `Atomic` family slices closed; cursor 4 there): slice 1 the
interface management reads (`setup.h:69-73`), slice 2 the interface management mutations (`:74-79`), slice 3
the interface registry keys (`:83-89`), slice 4 the device registry keys (`:124-127`); `winqor_devices.dll`
and `QORTestDevices.exe` build exit 0 and the executable exits 0 with all 28 cases passing. Item 4 (the list
core, element management and property families) executed 9 Dec 2026 via its
terminal child `./ListCoreElementProperty/plan.md` (all three `Atomic` family slices closed; cursor 3
there): slice 1 the list core (`setup.h:28-43`, `winqor_gui` link landed per D149/D154 §2), slice 2
element management + custom device property (`:47-53`/`:180-181`, mutating members compile-verified),
slice 3 device properties (`:57-65`, getters shape-tested, setters compile-verified); `winqor_devices.dll`,
`winqor_api_kernel.dll` and `QORTestDevices.exe` build exit 0 and the executable exits 0 with all 15 cases
passing. Item 1 (the `structures.h` vocabulary) executed 8 Dec 2026 via its terminal child
`./PortableStructsAndEnums/plan.md` (all five `Atomic` items closed; cursor 5 there). Item 2
(`constants.h`) executed 8 Dec 2026 via its terminal child `./PropertyKeysAndIconSizes/plan.md` (all six
`Atomic` items closed; cursor 6 there): all 201 `devpkey.h` keys landed as `constexpr DevPropKey` rows
plus the three icon sizes. Item 3 (the scaffold) executed 8 Dec 2026: the six files (`types.h`,
`deviceinfolist.{h,cpp}`, `deviceinfo.h`, `deviceinterface.h`, `driverinfo.h`) plus the CMakeLists
(`deviceinfolist.cpp` source, `winqor_api_setup` link), `winqor_devices.cpp` (the five includes) and
`purpose.md` (file table, links) edits; `winqor_devices.dll` builds exit 0 and the five headers' includes
are portable (no system, no `winqor_api*`; only the module-local `types.h`/`regkey.h` besides).

**Item 6 (the driver, params, installer and OEM families) executed 9 Dec 2026** via its terminal child
`./DriverParamsInstallerOem/plan.md` (cursor 5 there): all five slices completed:
- Slice 1 (driver info list, 6 members): 4 portable methods - `BuildDriverInfoList`, `DestroyDriverInfoList`,
  `EnumDriverInfo`, `GetDriverInfoDetail` - over `setup.h:93-98`. D151-legal reads tested (enum stops cleanly
  on unbuilt list, null driver folds to zero-filled detail). Mutating members compile-verified only.
- Slice 2 (selected device and driver, 6 members): 4 portable methods - `GetSelectedDriver`,
  `SetSelectedDriver`, `GetSelectedDevice`, `SetSelectedDevice` - over `setup.h:102-107`. D151-legal reads
  tested (null descriptors when nothing selected). Setters compile-verified only.
- Slice 3 (install-params families, 12 members): class install params implemented (2 methods:
  `GetClassInstallParams`, `SetClassInstallParams`) over 4 SDK members (`setup.h:213-216`). Device and driver
  install params remain in `DeviceInfo` and `DriverInfo` descriptors (already declared in scaffold). The
  raw-byte-buffer shape per D157 §2 is implemented with two-pass `RequiredSize` retry.
- Slice 4 (class installer and device install/state, 10 members): 10 portable methods - `CallClassInstaller`,
  `SelectDevice`, `SelectBestCompatDrv`, `InstallDevice`, `InstallDriverFiles`,
  `RegisterCoDeviceInstallers`, `RemoveDevice`, `UnremoveDevice`, `RestartDevices`, `ChangeState` - over
  `setup.h:111-120`. All mutating/interactive members compile-verified only (no tests, per D151 strictest
  exclusion).
- Slice 5 (OEM disk and driver, 2 members): 2 portable methods - `AskForOEMDisk`, `SelectOEMDrv` - over
  `setup.h:227-228`. Both interactive members compile-verified only (no tests, per D151).

**Total wrapped in item 6**: 34 of 36 SDK members (22 portable methods) over all five slices. All driver info
list, selected device and driver, class install params, class installer, and OEM disk/driver members are
wrapped.

**Build/test state after item 6**: `winqor_devices.dll` builds exit 0, `QORTestDevices.exe` builds exit 0,
and the executable exits 0 with all 33 cases passing (28 prior cases + 5 new driver-related cases in
`test_devdrivers.cpp`).

**Phase totals**: items 1-6 complete; 84 of 86 members wrapped (item 6 wrapped 34 of 36). Item 6's child is
terminal (cursor 5).

Item 4's slice-3 findings, carried up (full detail in the child's Resume): `ERROR_INVALID_REG_PROPERTY`
(0xE0000209) is the absent-registry-property code and is now swallowed by `ExpectedBufferLengthHandler`;
`GetLastErrorAsString()` must restore `GetLastError` after `FormatMessageA`/`LocalFree` clobber it; the
scaffold declared the property setters `bool` (this tree's text said `void`) and the scaffold's `bool` was
kept; `ExpectedBufferLengthHandler` is not exported from `winqor_devices.dll`, so the test carries its own
swallower; `SetupDiGetDeviceInstanceIdW` sizes are in characters, not bytes; `DEVPROP_TYPE_*` numbering
differs from `REG_*` (no `DEVPROP_TYPE_BOOL`). Item 3's execution findings remain carried up: the descriptor
headers declare the design §4.2 surface but define nothing (each descriptor holds a `DeviceInfoList*` plus
its index, the native struct stays in the list's `.cpp`); the AW-bound `setup.h` members declare `PCSTR`
buffers while `qor_pp_unicode` binds their `*W` exports, so `deviceinfolist.cpp` carries a file-local
`WideSetupParam` helper plus an `InitCbSize` template.

## Context

- Parent goal (`../plan.md`): implement `winqor_devices` over all 314 `SetupApi` members per
  `docs/future/winqor_devicesDesign.md`. This phase is design §9 step 2: vocabulary + the anchor object.
- Sibling phases at the parent: registry/RegKey (refined, terminal), `InfFile`/`InfLine` (49 members),
  `FileQueue`/`DiskSpaceList` (56), `FileLog`/`ClassImageList` (15), `ClassInfo`/`SourceList`/`ApiLog`
  (50), `DriverStore`/`OemMedia`/`DeviceManager` (58).
- Vocabulary placement (design §2, refined by D152): simple portable structs (no member functions) and
  plain `enum` mirrors - each enum carrying its explicit SDK values - go in
  `src/platform/os/windows/common/structures.h` (namespace `qor::platform::win`, existing
  `ByHandleFileInformation`/`FileIDDescriptor` precedent, unscoped enums + PascalCase enumerators per the
  file's style); `src/platform/os/windows/common/constants.h` holds only the `DEVPKEY_*` well-known
  property keys - all 201 in `shared/devpkey.h` per D153 - the D150/D153 icon sizes and any non-flag
  constant (D152 §1 narrows design §2's
  enums-in-structures.h / values-in-constants.h split); only composite `std`-library types (`RegProperty`,
  `FileQueueProgress`) go in `winqor_devices/types.h`. GUIDs use `qor::GUID`
  (`src/qor/essentials/datastructures/guid.h`) - qualify it explicitly in the new `structures.h`
  additions (D152 §5); the second `qor::platform::win::GUID` typedef (`structures.h:103-109`) stays
  untouched.
- Member assignments for this phase (86, measured from `setup.h`): lifecycle 5 (`:28-32`), enumeration 2
  (`:36-37`), list queries 3 (`:41-43`), element management 7 (`:47-53`), device properties 9
  (`:57-65`), custom device property 2 (`:180-181`), interface management 11 (`:69-79`), interface
  registry keys 7 (`:83-89`), device registry keys 4 (`:124-127`), driver info list 6 (`:93-98`),
  selected device and driver 6 (`:102-107`), class installer and device install/state 10 (`:111-120`),
  device install params 4 (`:206-209`), class install params 4 (`:213-216`), driver install params 4
  (`:220-223`), OEM disk and driver 2 (`:227-228`).
- Test policy (D151, hard constraint): read-path members get `test/devices` cases; mutating members
  (`Create*`, `Set*`, `Delete*`, `Register*`, `Install*`, `Remove*`, `CallClassInstaller`, `ChangeState`,
  `Restart*`, `AskForOEMDisk`, `SelectOEMDrv`, reg-key create/delete) are compile-verified only. Every
  leaf's stop condition: `winqor_devices` builds clean **and** `QORTestDevices` exits 0.
- The sibling child `../ApiRegistryAndRegKey/plan.md` creates the `winqor_devices` target, `RegKey`, and
  `test/devices` - this phase's items 3-6 consume them as verified inputs once that subtree executes.

## Decisions

- `docs/agent/decisions/D147.md` - family partition authoritative; this phase owns the 86 members listed
  in Context.
- `docs/agent/decisions/D152.md` - vocabulary pinned: the mirror enums carry their explicit SDK values
  (so `constants.h` is narrowed to the `DEVPKEY_*` keys + icon sizes); `DevPropKey` mirrors the SDK
  (`{GUID; ULONG}`, not the design's `unsigned short Pid`); `DiskSpaceOperation` is a `Reserved = 0`
  placeholder with `DiskSpaceListFlags` separate; the design §2 prefixes are corrected to the SDK
  (`SPDIT_*`, `SPINT_*`/`DIODI_*`/`SPRDI_*`, no `DS_*`); `qor::GUID` is qualified explicitly.
- `docs/agent/decisions/D153.md` - `constants.h` scope pinned: all 201 `devpkey.h` keys mirrored as
  `constexpr DevPropKey` rows; icon sizes `IconSizeSmall` 16 / `IconSizeLarge` 32 / `IconSizeJumbo` 256.
- `docs/agent/decisions/D150.md` - icon-size constants land in `common/constants.h` in item 2 below.
- `docs/agent/decisions/D151.md` - read-path-only tests; shape-not-device assertions.
- `docs/agent/decisions/D149.md` - owner-window parameters (`hwndParent` in lifecycle/element/interface
  calls, class installer calls) take nullable `ref_of<Window>::type`; the `winqor_gui` link is added to
  `io/devices/CMakeLists.txt` by the first leaf that needs it (item 4's scaffold-adjacent slice or the
  item-4 slice that first wraps an `hwndParent` member), not before.

## Add the portable structs and enums to structures.h

Child: `./PortableStructsAndEnums/plan.md` (Level 2, terminal - five `Atomic` items, each one edit-pass
against the single named artifact `structures.h`). It splits the vocabulary into 30 enumerated units, every
field set and flag value verified against SDK 10.0.26100.0 at refinement: item 1 lays the four length
constants (`LineLen` 256, `MaxPathName` 260, `MaxMachineNameLen` 263, `MaxDevicePathLen` 512) and the four
list/interface structs (`DeviceInfoData`, `DeviceInterfaceData`, `DeviceInfoListDetail`,
`DeviceInterfaceDetail`) plus the `// doc:` line and the `qor::GUID` include; item 2 lays `DevPropKey`,
`DriverInfoData`, `DriverInfoDetail`, `AlternatePlatformInfo`; item 3 lays the eight device/interface/
driver/registry enums (`RegPropertyType`, `DeviceScanFlags`, `DeviceCreateFlags`, `DeviceOpenFlags`,
`DeviceInterfaceOpenFlags`, `DeviceRegisterFlags`, `DeviceInterfaceFlags`, `DriverType`); item 4 lays the
seven copy/INF/queue/log/disk-space enums (`CopyStyle`, `InfStyle`, `FileQueueScanFlags`, `FileLogFlags`,
`LogSeverity`, the `DiskSpaceOperation` placeholder, `DiskSpaceListFlags`). Item 5 (added by D157 at the
item-6 refinement) lays the three install-params struct mirrors (`DeviceInstallParams`,
`ClassInstallParams`, `DriverInstallParams`) item 6's params families wrap, so item 3's scaffold compiles.
Enums carry their explicit SDK
values and `constants.h` is narrowed accordingly (D152 §1). Stop condition (of the child): per item,
`winqor_common` builds clean and a grep prints every enumerated name.

## Add property keys and icon sizes to constants.h

Child: `./PropertyKeysAndIconSizes/plan.md` (Level 2, terminal - six `Atomic` items, each one
edit-pass against the single named artifact `constants.h`). Scope pinned by D153: **all 201**
`DEFINE_DEVPROPKEY` keys in `shared/devpkey.h` (measured 7 Dec 2026: `Device_*` 114,
`DeviceContainer_*` 52, `DeviceClass_*` 18, `DeviceInterface_*` 7, `DeviceInterfaceClass_*` 2, misc 8)
land as `static constexpr DevPropKey` rows named `DevPropKey<Family><Name>` PascalCase, each
initialised field-by-field from the SDK argument list; plus the three D150/D153 icon sizes
(`IconSizeSmall` 16, `IconSizeLarge` 32, `IconSizeJumbo` 256). Item 1 also wires the one new include
(`structures.h`, full repo path per the common-folder style). Input: sibling child item 2 lands
`DevPropKey` first. Stop condition (of the child): per item, `winqor_common` builds clean and a grep
counts the enumerated rows (final: exactly 201 `DevPropKey` rows + the 3 icon sizes).

## Scaffold DeviceInfoList, the descriptor headers and types.h

One pass creating six files and making three edits (9 units), inputs verified by items 1-2 above
(vocabulary present) and by the sibling child's executed items (target `winqor_devices` exists,
`test/devices` harness exists):

1. `src/platform/os/windows/io/devices/types.h` - `RegProperty` (tag enum `RegPropertyType` +
   `std::wstring`/`std::vector<uint8_t>`/`unsigned long` payloads) and `FileQueueProgress`
   (`std::function<bool(unsigned, const std::wstring&)>`); license header + `// doc:` line; no system or
   api_layer include.
2. `src/platform/os/windows/io/devices/deviceinfolist.h` - move-only class, `PrimitiveHandle` member for
   `HDEVINFO`, `Detach()`, constructors per design §4.1 (empty + class-guid/machine), `static
   GetClassDevs(...)`, destructor declared; close happens in the `.cpp`.
3. `src/platform/os/windows/io/devices/deviceinfolist.cpp` - RAII destruction via
   `SetupDiDestroyDeviceInfoList`, `qor_pp_useswinapi` binding plumbing for the family it will grow; the
   marshalling helpers the phase reuses (`cbSize` init, buffer/`RequiredSize` retry, A/W selection) live
   here as file-local functions.
4. `src/platform/os/windows/io/devices/deviceinfo.h` - descriptor: `GUID ClassGuid()`,
   `std::wstring InstanceId()`, `std::wstring Description()`, property getters/setters, install params -
   pure values, state kept by the list's `.cpp` (design §4.2).
5. `src/platform/os/windows/io/devices/deviceinterface.h` - descriptor: `GUID InterfaceClass()`,
   `DeviceInterfaceDetail GetDetail()`, property get/set, `Alias`, `SetDefault`, `Remove`, reg-key
   create/open/delete.
6. `src/platform/os/windows/io/devices/driverinfo.h` - descriptor: provider/date/description strings,
   `GUID ClassGuid()`, `DriverInfoDetail GetDetail()`, install params get/set.
7. Edit `io/devices/CMakeLists.txt`: add `deviceinfolist.cpp` to the target sources and add
   `winqor_api_setup` to the link set (every family slice in this phase calls `SetupApi` from the
   `winqor_devices` target itself; the phase-1 scaffold deliberately did not link it).
8. Edit `io/devices/winqor_devices.cpp`: include the five new headers so the build compile-verifies them.

Inputs verified: items 1-2 landed (enums/structs/constants present); sibling child executed
(`winqor_devices` target builds). Stop condition: `winqor_devices` builds exit 0; a grep of the five new
headers for `#include` prints only `src/qor`, `src/platform/os/windows/common`, and std headers (no
system, no `winqor_api*`).

## Wrap the list core, element management and property families

Child: `./ListCoreElementProperty/plan.md` (Level 2, terminal - three `Atomic` family slices over
the 28 members, cut pinned by D154): slice 1 the list core (lifecycle 5 + enumeration 2 + list queries
3, `setup.h:28-43`, live tests, lands the `winqor_gui` link per D149/D154 §2), slice 2 element
management + custom device property (7 + 2, `:47-53`/`:180-181`, mutating members compile-verified
only), slice 3 device properties (9, `:57-65`, getters shape-tested, setters compile-verified). A/W
pairs collapse to wide-only portable methods. Stop condition (of the child): build green +
`QORTestDevices` exits 0 per slice.

## Wrap the interface families and the device reg keys

Child: `./InterfaceFamiliesRegKeys/plan.md` (Level 2, terminal - four `Atomic` family slices over the
22 members, cut pinned by D155): slice 1 interface management reads (5, `setup.h:69-73`, live tests),
slice 2 interface management mutations (6, `:74-79`, compile-verified only per D151), slice 3 interface
registry keys (7, `:83-89`, family whole - the two property readers and `OpenDeviceInterfaceRegKey` with
`KEY_READ` get live tests, create/delete/setter compile-verified), slice 4 device registry keys (4,
`:124-127`, family whole - `OpenDevRegKey` with `KEY_READ` live-tested, the rest compile-verified). A/W
pairs collapse to wide-only portable methods (17 total); the create-reg-key wrappers omit the INF
parameters and pass `NULL` until root-phase 3 (D155 §2). (`SetupDiEnumDeviceInterfaces` (`:37`) is *not*
among these 22 - the family partition puts it in the enumeration family, owned by item 4's slice 1 as
`EnumInterface`; this child's slice-1 tests consume that wrapper.) Stop condition (of the child): build
green + `QORTestDevices` exits 0 per slice.

## Wrap the driver, params, installer and OEM families

Child: `./DriverParamsInstallerOem/plan.md` (Level 2, terminal - five `Atomic` family slices over the
36 members, cut pinned by D156): slice 1 driver info list (6, `setup.h:93-98`, the enum and detail reads
live-tested, Build/Destroy compile-verified), slice 2 selected device and driver (6, `:102-107`, the two
getters live-tested), slice 3 the three install-params families grouped (12, `:206-223`, the three
getters live-tested; the class family moves raw bytes per D157 §2), slice 4 class installer and device
install/state (10, `:111-120`, family whole - all compile-verified), slice 5 OEM disk and driver (2,
`:227-228`, both compile-verified). A/W pairs collapse to wide-only portable methods (36 SDK members ->
26 portable methods). Slices 3-4 exceed the D154 slice cap by record (D156 §2). The densest family set
in the phase and the strictest D151 exclusion: only the seven read members get tests. Stop condition (of
the child): build green + `QORTestDevices` exits 0 per slice.