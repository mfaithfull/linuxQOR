---
Type: Plan
Title: "Implement winqor_devices"
Parent:
Level: 0
Cursor: 0
Items:
  - Title: Build winqor_api_registry and RegKey
    Status: Refined
    Content: ./ApiRegistryAndRegKey/plan.md
  - Title: Establish the shared vocabulary and the DeviceInfoList anchor
    Status: Refined
    Content: ./VocabAndDeviceInfoList/plan.md
  - Title: Implement InfFile and InfLine
    Status: Refined
    Content: ./InfFileAndInfLine/plan.md
  - Title: Implement FileQueue and DiskSpaceList
    Status: Refined
    Content: ./QueueAndDiskSpaceList/plan.md
  - Title: Implement FileLog and ClassImageList
    Status: Refined
    Content: ./FileLogAndClassImageList/plan.md
  - Title: Implement ClassInfo, SourceList and ApiLog
    Status: Refined
    Content: ./ClassInfoSrcListApiLog/plan.md
  - Title: Implement DriverStore, OemMedia and DeviceManager
    Status: Refined
    Content: ./DriverStoreOemMediaMgr/plan.md
---

## Goal

Implement `winqor_devices` (`src/platform/os/windows/io/devices`, namespace `qor::io::win::devices`) as
portable-interface objects over all 314 `SetupApi` members, per `docs/future/winqor_devicesDesign.md`,
with every leaf closing on a clean build and a green read-only test run.

## Resume

Cursor 0 - nothing executed yet. Item 1 is `Refined` (child `./ApiRegistryAndRegKey/plan.md` is terminal,
all three items `Atomic`). Item 2 is `Refined` (child `./VocabAndDeviceInfoList/plan.md` is terminal - all
six of its items: item 1 the `structures.h` vocabulary, five `Atomic` items (the fifth, the three
install-params struct mirrors, added by D157); item 2 `constants.h`, six `Atomic` items (all 201
`devpkey.h` keys + the three icon sizes, D153); item 3 `Atomic`; item 4 three `Atomic` family slices
(D154); item 5 four `Atomic` family slices (D155); item 6 five `Atomic` family slices over the 36
driver/params/installer/OEM members (D156), child
`./VocabAndDeviceInfoList/DriverParamsInstallerOem/plan.md`). Item 3 is `Refined` (child
`./InfFileAndInfLine/plan.md` is terminal - item 1 the scaffold `Atomic`, items 2-3 refined into
terminal Level-2 children (D158 §5: parse/readers 25 members in four `Atomic` slices,
install/source-resolution 24 in three, the one recorded over-cap slice of 12), item 4 the reg-key
overloads `Atomic`, closing the D155 §2 deferral). Item 4 is `Refined` (child
`./QueueAndDiskSpaceList/plan.md` is terminal - item 1 the scaffold `Atomic`, items 2-3 refined into
terminal Level-2 children (D159 §5: FileQueue families 33 members in four `Atomic` slices - lifecycle 7,
copy 8, delete/rename 8, commit/scan/callbacks + uninstall 10 the largest recorded over-cap slice;
DiskSpaceList families 23 in three - lifecycle/queries 9, adjust/add 8, remove 6), the over-cap slices
recorded per D159 §5). Item 5 is `Refined` (child `./FileLogAndClassImageList/plan.md` is terminal -
all three items `Atomic`, cut locked by D160 §4: scaffold, FileLog families 9 over-cap recorded,
ClassImageList families 6). Item 6 is `Refined` (child `./ClassInfoSrcListApiLog/plan.md` is terminal -
item 1 the scaffold `Atomic`, item 2 refined into the terminal Level-2 child
`./ClassInfoSrcListApiLog/ClassInfoFamilies/plan.md` (D161 §5: four `Atomic` slices over 30 members,
the 12-member Ex fold recorded over-cap), items 3-4 `Atomic` (SourceList 11 and ApiLog 9, both recorded
over-cap)). Item 7 is `Refined` (child `./DriverStoreOemMediaMgr/plan.md` is terminal - item 1 the
scaffold `Atomic`, items 2-3 `Atomic` (DriverStore 14 and OemMedia 13, both recorded over-cap), item 4
refined into the terminal Level-2 child `./DriverStoreOemMediaMgr/DeviceManagerFamilies/plan.md`
(D162 §6: seven `Atomic` family slices over 31 members, the 8-member error-dialog slice recorded
over-cap)). The tree is terminal. Next action: execute the tree in cursor order - item 1
(`./ApiRegistryAndRegKey/plan.md`), item 2 (`./VocabAndDeviceInfoList/plan.md`), item 3's subtree
(`./InfFileAndInfLine/plan.md`, itself in cursor order), item 4's subtree
(`./QueueAndDiskSpaceList/plan.md`, itself in cursor order), item 5
(`./FileLogAndClassImageList/plan.md`), item 6's subtree (`./ClassInfoSrcListApiLog/plan.md`, itself in
cursor order), then item 7's subtree (`./DriverStoreOemMediaMgr/plan.md`, itself in cursor order).

## Context

- Design: `docs/future/winqor_devicesDesign.md` (7 Dec 2026). Binding rules: no system or `winqor_api*`
  header in any `winqor_devices` header (SDK types never cross the boundary); no direct Win32 calls in the
  module; handles held as `qor::platform::win::PrimitiveHandle`
  (`src/platform/os/windows/common/handles/handle.h`); errors propagate unchanged from the api_layer
  (`Win32Error`); QOR conventions - license header, `// doc:` link to
  `docs/src/platform/os/windows/io/devices/<name>.md`, `qor_pp_module_interface(QOR_WINDOWSDEVICES)`,
  `new_ref` only, `purpose.md` in the module folder; wide-only public interface (`std::wstring`), A/W
  selection inside the `.cpp`.
- Measured surface (counted from `setup.h` on 7 Dec 2026): **314 members over 46 families**. The design's
  coverage table sums to 311 - its "API log and thread text log" row says 6 but `setup.h:445-469` holds 9
  (including the two header-inline variadic templates and `SetupWriteTextLogInfLine`). The design §6
  figures (typed 250, residual 83, "OemMedia 20") do not add up (250 + 83 = 333). **The authoritative cut
  is the family partition in the item bodies below: 86 + 49 + 56 + 15 + 50 + 58 = 314, every member owned
  exactly once** (D147).
- `src/platform/os/windows/io/devices/` exists and is empty. Wiring points:
  `src/platform/os/windows/api_layer/CMakeLists.txt` (add `add_subdirectory(registry)`, alphabetical
  between `opengl` and `setup`), `src/platform/os/windows/io/CMakeLists.txt` (add
  `add_subdirectory(devices)`), `test/CMakeLists.txt` (add `add_subdirectory(devices)` in the `if(WIN32)`
  block).
- Precedents: api_layer library = `api_layer/setup/CMakeLists.txt` (SHARED, PRIVATE module define, links
  `qor_module qor_error qor_issue winqor_api_kernel winqor_sharedbootstrap`); test executable =
  `test/uri/` (`qor::test::Factory` harness via `src/qor/tdd/test/test.h`, own `test_main.cpp`, WIN32
  DLL-copy post-build); singleton = `qor_pp_declare_instancer_of` + `SingletonInstancer`
  (`src/platform/platform.h:54-57`); vocabulary placement = `common/structures.h` / `common/constants.h`
  per design §2 (plain enums + PascalCase enumerators, `qor::GUID` qualified explicitly - the second
  `qor::platform::win::GUID` typedef at `structures.h:103-109` stays untouched).
- Tests (D151, hard constraint): unit tests exercise **read-path members only**; mutating members are
  compile-verified and never executed; tests assert shape, not the presence of specific devices.
- `winqor_api_setup` is complete and verified (`docs/future/FinishWinqorApiSetup/plan.md`, 7 Dec 2026:
  328 exports, all 314 members wrapped), so every member this tree wraps is callable today.

## Decisions

- Mop-up split - `docs/agent/decisions/D147.md`: `DriverStore` (14), `OemMedia` (13), `DeviceManager` (31);
  the family partition in the item bodies supersedes the design's counts.
- Registry scope - `docs/agent/decisions/D148.md`: `winqor_api_registry` wraps `RegCloseKey` only;
  `RegKey` is a close-handle RAII, not a registry API.
- GUI dependency - `docs/agent/decisions/D149.md`: `winqor_devices` links `winqor_gui`; owner-window
  parameters are nullable `ref_of<Window>::type`; nothing gated.
- Icon sizing - `docs/agent/decisions/D150.md`: icon-size constants land in `common/constants.h` with the
  phase-2 vocabulary; `Icon(h, /*own=*/false)` sidesteps the recorded `m_owning` defect.
- Test constraint - `docs/agent/decisions/D151.md`: read-path-only unit tests, hard constraint.
- Vocabulary pinning - `docs/agent/decisions/D152.md`: the mirror enums carry their explicit SDK values
  (`constants.h` narrowed to the `DEVPKEY_*` keys + icon sizes); `DevPropKey` mirrors the SDK;
  `DiskSpaceOperation` is a `Reserved = 0` placeholder with `DiskSpaceListFlags` separate; the design §2
  prefixes are corrected to the SDK; `qor::GUID` is qualified explicitly.
- Constants scope - `docs/agent/decisions/D153.md`: `constants.h` mirrors all 201 `devpkey.h` keys as
  `constexpr DevPropKey` rows; icon sizes `IconSizeSmall` 16 / `IconSizeLarge` 32 / `IconSizeJumbo` 256.
- INF phase cut - `docs/agent/decisions/D158.md`: `InfLine` is a value mirror of `INFCONTEXT`
  (`InfContext` in `structures.h`, landed by the phase scaffold); install params take nullable refs with
  the `FileQueueProgress` bridge wired in phase 3; read tests use a synthetic temp-INF fixture; the
  reg-key INF overloads close D155 §2; the 49 members cut into 4 items with one recorded over-cap slice.
- Phase-4 refinement - `docs/agent/decisions/D159.md`: the bridge is a duplicated file-local thunk in
  `filequeue.cpp`; queue flags and the sub-queue op stay plain unsigned (the SDK publishes no constants
  for either); the `FileCopyParams` mirror lands in `structures.h` under the phase scaffold; the
  default callbacks fold into `CommitWithDefaultProgress` and the raw callbacks stay api_layer-only;
  the 56 members cut into 3 items with the families kept whole and the over-cap slices recorded.
- Phase-5 refinement - `docs/agent/decisions/D160.md`: the FileLog singleton is hybrid (an explicit
  static `Initialize` before the first `TheFileLog()` overrides, otherwise it self-initializes once with
  a default `qor_setupapi.log` under the temp directory and flags 0, `Shutdown()` terminating); the
  ClassImageList Ex/Destroy members are owned but not re-exposed (D159 §4 precedent); the `FileLogInfo`
  mirror and the deferred `SPFILELOG_OEMFILE` enumerator land under the phase scaffold; the 15 members
  cut into 3 `Atomic` items; ClassImageList init is the phase's only live test.
- Phase-6 refinement - `docs/agent/decisions/D161.md`: the machine-qualified Ex variants fold into an
  optional `machineName` parameter on the base wide-only method (reserved parameters dropped);
  `GetINFClass` returns an `InfClassInfo` value in `types.h`; `SourceList::Query` folds Query + Free
  into one RAII-in-cpp call; the ApiLog writers are `std::format` templates with the formatted-writer
  hop in `apilog.cpp`; the 50 members cut into 4 items with one Level-2 child; the slug abbreviates to
  `ClassInfoSrcListApiLog` (the full concatenation is 25 chars, over the cap).
- Phase-7 refinement - `docs/agent/decisions/D162.md`: the icon loaders take out-parameters (both
  `Icon(h, /*own=*/false)`, D150); the string-out/status folds follow the established marshalling
  precedent, recorded in the D-entry rather than per member; `PSP_INF_INFORMATION` becomes an
  `InfInformation` value descriptor; `IterateCabinet` takes the `FileQueueProgress` bridge via a
  file-local thunk (D159 §1); the 58 members cut into 4 items with one Level-2 child; every member
  compile-verified only.

## Build winqor_api_registry and RegKey

Child: `./ApiRegistryAndRegKey/plan.md` (Level 1, terminal - three `Atomic` items). Stands up the
close-only advapi32 api_layer library, the `winqor_devices` target itself, the `RegKey` RAII type, and the
read-only smoke test that proves the chain. Unblocks the 11 `HKEY`-returning members in later phases.

## Establish the shared vocabulary and the DeviceInfoList anchor

Child: `./VocabAndDeviceInfoList/plan.md` (Level 1, terminal - six items: five refined into terminal
children plus one `Atomic` scaffold). Scope: the shared-tree vocabulary
(`common/structures.h` structs/enums, `common/constants.h` values and property keys, `types.h`
`RegProperty`/`FileQueueProgress`), the `DeviceInfoList`/`DeviceInfo`/`DeviceInterface`/`DriverInfo`
scaffold, and the 86 members assigned to this phase: lifecycle 5, enumeration 2, list queries 3, element
management 7, device properties 9, custom device property 2, interface management 11, interface registry
keys 7, device registry keys 4, driver info list 6, selected device and driver 6, class installer and
device install/state 10, device install params 4, class install params 4, driver install params 4, OEM
disk and driver 2. This phase proves the marshalling pattern (`cbSize`, buffer/`RequiredSize` retry, A/W
selection, `PrimitiveHandle` RAII) every later phase copies.

## Implement InfFile and InfLine

Child: `./InfFileAndInfLine/plan.md` (Level 1, terminal - four items: scaffold `Atomic`, parse/readers
refined into `./InfFileAndInfLine/ParsingAndReaders/plan.md` (four `Atomic` slices, 25 members),
install/source-resolution refined into `./InfFileAndInfLine/InstallSourceResolution/plan.md` (three
`Atomic` slices, 24 members), reg-key overloads `Atomic`). Scope: the same 49 members - actual models
and section 6, INF file parsing 15, INF section install 8, file install 4, source file
location/size/target 6, directory id and source info 6, INF section enumeration and verification 4.
Second handle family (`HINF`); proves the borrow pattern (`InfLine` over `INFCONTEXT`, `FileQueue`/
`DiskSpaceList` borrowing `const InfFile&` in phase 4). D158 locks: `InfLine` is a value mirror landed
by the scaffold; install params take nullable refs with the bridge wired now; synthetic temp-INF
fixture; the reg-key overloads close D155 §2. Inputs verified: phase-2 scaffold and vocabulary landed,
build green.

## Implement FileQueue and DiskSpaceList

Child: `./QueueAndDiskSpaceList/plan.md` (Level 1, terminal - three items: scaffold `Atomic`, FileQueue
families refined into `./QueueAndDiskSpaceList/FileQueueFamilies/plan.md` (four `Atomic` slices, 33
members), DiskSpaceList families refined into `./QueueAndDiskSpaceList/DiskSpaceFamilies/plan.md`
(three `Atomic` slices, 23 members)). Scope: the same 56 members - file queue lifecycle 7 (9 less
platform path override 2, which goes to `DeviceManager` in phase 7), file queue copy 8, delete and
rename 8, commit/scan/callbacks 9, `SetupUninstallNewlyCopiedInfs` 1, disk space lifecycle and queries
9, adjust and add 8, remove 6. `FileQueueProgress` (`std::function` bridge) is exercised here through a
duplicated file-local thunk (D159 §1); everything except the D151 allow-list (open/close/get-count,
create/query/destroy) is compile-verified only. Inputs verified: phase-3 `InfFile` landed.

## Implement FileLog and ClassImageList

Child: `./FileLogAndClassImageList/plan.md` (Level 1, terminal - three `Atomic` items, cut locked by
D160 §4). Scope: the same 15 members - file log 9 (`:433-441`) and class icon and image list 6
(`:197-202`; the family's two icon loaders `:195-196` go to `DeviceManager` in phase 7). First singleton
phase (`qor_pp_declare_instancer_of` + `SingletonInstancer`, the `Platform` precedent): `TheFileLog()`
is hybrid-initialized (D160 §1 - explicit static `Initialize` before first use, else a default
`qor_setupapi.log` under the temp directory) and `TheClassImageList()` lazily initializes over
`SetupDiGetClassImageList` with the Ex/Destroy members owned-but-not-exposed (D160 §2). Phase-5
vocabulary (`FileLogInfo` mirror + the deferred `SPFILELOG_OEMFILE` enumerator) lands in `structures.h`
under the scaffold (D160 §3). Per D160 §5 only `TheClassImageList()` init is live-tested; everything
else is compile-verified. Inputs verified: phase-4 build green.

## Implement ClassInfo, SourceList and ApiLog

Child: `./ClassInfoSrcListApiLog/plan.md` (Level 1, terminal - four items: scaffold `Atomic`, ClassInfo
families refined into `./ClassInfoSrcListApiLog/ClassInfoFamilies/plan.md` (four `Atomic` slices over
30 members, D161 §5), SourceList `Atomic` (11, over-cap recorded), ApiLog `Atomic` (9, over-cap
recorded)). Scope: the same 50 members - class information 6, INF class lookup and class information
list 5, class information Ex 6 (folded per D161 §1 into the base methods' optional `machineName`
parameter), class reg keys 3 (the four install actions go to `DeviceManager` in phase 7), class property
6, class registry property 4 (the custom device property pair is owned by phase 2), source list 11
(less `SetupPromptForDisk` 2, which goes to phase 7), API log and thread text log 9 (the measured
count; the design's 6 is wrong). Stateless phase - no new handles; `GetINFClass` returns the
`InfClassInfo` value (D161 §2), `SourceList::Query` folds Query + Free into one RAII-in-cpp call
(D161 §3), the `ApiLog` writers are `std::format` templates with the formatted-writer hop in
`apilog.cpp` (D161 §4). Per D161 §6 only `BuildClassInfoList`, `SourceList::Query` and
`ThreadLogToken()` are live-tested. Inputs verified: phase-5 build green.

## Implement DriverStore, OemMedia and DeviceManager

Child: `./DriverStoreOemMediaMgr/plan.md` (Level 1, terminal - four items: scaffold `Atomic`,
DriverStore `Atomic` (14, over-cap recorded), OemMedia `Atomic` (13, over-cap recorded), DeviceManager
refined into `./DriverStoreOemMediaMgr/DeviceManagerFamilies/plan.md` (seven `Atomic` family slices
over 31 members, D162 §6)). Scope: the same 58 members in three stateless statics (D147) -
`DriverStore`: INF query and driver store 14 (`:241-254`), with `PSP_INF_INFORMATION` becoming the
`InfInformation` value descriptor (D162 §3); `OemMedia`: OEM INF/cabinet/reboot 7 + compression and
decompress 6 (the queue-scoped uninstall `:344` stays in phase 4; `IterateCabinet` takes the
`FileQueueProgress` bridge via a file-local thunk, D162 §5); `DeviceManager`: hardware profile 7, icon
loaders 2 (out-parameters, `Icon(h, /*own=*/false)`, D162 §1/D150), error dialogs 8, `SetupPromptForDisk`
2, class install actions 4, platform path override 2, backup and non-interactive 6. Owner-window
parameters take nullable `ref_of<Window>::type` (D149 - this is where the `winqor_gui` link becomes
load-bearing). Per D162 §7 every member here is compile-verified only: all are mutating or interactive.
Inputs verified: phases 2-6 build green.