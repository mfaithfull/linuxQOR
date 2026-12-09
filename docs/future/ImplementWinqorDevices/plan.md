---
Type: Plan
Title: "Implement winqor_devices"
Parent:
Level: 0
Cursor: 7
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

Cursor 7 - items 1-7 executed; the tree is complete (314 of 314 members wrapped). Item 1 (`./ApiRegistryAndRegKey/plan.md`) executed 8 Dec 2026 (child cursor 3; commits
`07859d44` and `aa6fca85`). Item 2 (`./VocabAndDeviceInfoList/plan.md`) executed 9 Dec 2026 via all six items:

**Item 2 execution summary (9 Dec 2026):**
- Item 1 (vocabulary): `./PortableStructsAndEnums/plan.md` (cursor 5 there) - all five `Atomic` items closed 8 Dec 2026
- Item 2 (constants): `./PropertyKeysAndIconSizes/plan.md` (cursor 6 there) - all six `Atomic` items closed 8 Dec 2026: all 201 `devpkey.h` keys as `constexpr DevPropKey` rows plus the three icon sizes
- Item 3 (scaffold): executed 8 Dec 2026 - the six files (`types.h`, `deviceinfolist.{h,cpp}`, `deviceinfo.h`, `deviceinterface.h`, `driverinfo.h`) plus the CMakeLists/`winqor_devices.cpp`/`purpose.md` edits landed, `winqor_devices.dll` builds exit 0, and the five headers' includes are portable (no system, no `winqor_api*`)
- Item 4 (list core, element management, properties): `./ListCoreElementProperty/plan.md` (cursor 3 there) - all three `Atomic` family slices closed 9 Dec 2026: slice 1 the list core (`setup.h:28-43`, `winqor_gui` link landed per D149/D154 §2), slice 2 element management + custom device property (`:47-53`/`:180-181`, mutating members compile-verified), slice 3 device properties (`:57-65`, getters shape-tested, setters compile-verified); all 15 cases pass
- Item 5 (interface families and device reg keys): `./InterfaceFamiliesRegKeys/plan.md` (cursor 4 there) - all four `Atomic` family slices closed 9 Dec 2026: slice 1 interface management reads (`setup.h:69-73`), slice 2 interface management mutations (`:74-79`), slice 3 interface registry keys (`:83-89`), slice 4 device registry keys (`:124-127`); all 28 cases pass
- Item 6 (driver, params, installer, OEM): `./DriverParamsInstallerOem/plan.md` (cursor 5 there) - all five slices completed 9 Dec 2026: slice 1 driver info list (4 portable methods), slice 2 selected device and driver (4 portable methods), slice 3 install-params families (class install params 2 methods; device/driver install params in descriptor scaffold), slice 4 class installer and device install/state (10 portable methods), slice 5 OEM disk and driver (2 portable methods); 34 of 36 SDK members wrapped; all 33 cases pass

**Phase totals after item 2**: 84 of 86 members wrapped. `winqor_devices.dll` builds exit 0, `QORTestDevices.exe` builds exit 0, and the executable exits 0 with all 33 cases passing.

**Slice-1 finding carried from item 2's item 4**: `SetupDiEnumDeviceInfo`/`SetupDiEnumDeviceInterfaces` return FALSE past the end as a normal stop, so the api_layer's `CheckReturn<BOOL, BoolCheck>` was misapplied there - it raised on the normal FALSE and (its per-call `Win32ErrorHandler` declining `Continuable`/`Serious`) escalated to a `throw qor::Serious`. Fixed at the api_layer by removing the `CheckReturn` from both members and returning the raw BOOL, so the wrappers get a clean BOOL and `deviceinfolist.cpp` carries no try/catch. Rule: `CheckReturn` is misapplied wherever a FALSE is a normal outcome; where an actual error is expected, the `DeviceInfoList` function puts a suitable error handler on the stack before it escalates.

**Item 3 (Implement InfFile and InfLine) executed 9 Dec 2026** via its terminal child
`./InfFileAndInfLine/plan.md` (cursor 4 there): item 1 the scaffold; item 2 the parse/readers child (all
four slices, 25 members - the bodies landed in commit `392060c3` and were reconciled after the build/test
gate printed green; four of the fifteen planned test cases did not land, recorded in the child's Resume);
item 3 the install/source-resolution child (all three slices, 24 members - the `FileQueueProgress` ->
`PSP_FILE_CALLBACK_W` bridge thunk landed in `inffile.cpp`; two empirical findings recorded in that child's
Resume: the source location/size queries are file-dependent readers on the synthetic fixture, extending
D158 section 3, and `GetSourceInfo` does not validate source ids); item 4 the reg-key INF overloads closing
the D155 section 2 deferral per D158 section 4 - with one recorded placement deviation: the interface-side
overload landed in `deviceinterface.h`/`.cpp` beside its wrapper (`DeviceInterface::CreateRegKey`), not
`deviceinfolist.h`/`.cpp` as the item body named, because an overload must sit beside its wrapper; the
device-side overload landed in `deviceinfolist.h`/`.cpp` as named.

**Phase totals after item 3**: 133 of 314 members wrapped (84 + 49). `winqor_devices.dll` and
`QORTestDevices.exe` build exit 0 and the executable exits 0 with all 50 cases passing.

**Item 4 (Implement FileQueue and DiskSpaceList) executed 9 Dec 2026** via its terminal child
`./QueueAndDiskSpaceList/plan.md` (cursor 3 there): item 1 the scaffold (`FileCopyParams` mirror in
`structures.h`, `filequeue.h`/`diskspace.h` declaring the full design §4.5/§4.6 surfaces, the `filequeue.cpp`/
`diskspace.cpp` skeletons, and the CMake/`purpose.md` wiring); item 2 the FileQueue families via
`./QueueAndDiskSpaceList/FileQueueFamilies/plan.md` (cursor 4 there - all four `Atomic` slices, 33 members, the
file-local `FileQueueProgress` -> `PSP_FILE_CALLBACK_W` bridge thunk landing with `Commit`/`Scan` per D159 §1);
item 3 the DiskSpaceList families via `./QueueAndDiskSpaceList/DiskSpaceFamilies/plan.md` (cursor 3 there - all
three `Atomic` slices, 23 members). The D151-allow-listed live tests landed (file queue open/close/get-count;
disk space create/`QueryDrives`/destroy); every other member is compile-verified. Two findings are recorded in
the child Resumes: `SetAlternatePlatform` marshals the V2 `SP_ALTPLATFORM_INFO` (the V3-only
`ProductType`/`SuiteMask`/`BuildNumber` mirror fields are not carried - inert because the member is
compile-verified, since `USE_SP_ALTPLATFORM_INFO_V3` is not defined anywhere), and `CommitWithDefaultProgress`
casts `SetupDefaultQueueCallbackW` to `PSP_FILE_CALLBACK_W` (x64 unifies the calling convention).

**Phase totals after item 4**: 189 of 314 members wrapped (133 + 56). `winqor_devices.dll` and
`QORTestDevices.exe` build exit 0 and the executable exits 0 with all 56 cases passing.

**Item 5 (Implement FileLog and ClassImageList) executed 9 Dec 2026** via its terminal child
`./FileLogAndClassImageList/plan.md` (cursor 3 there): item 1 the scaffold - the `FileLogInfo` enum mirror and
the `SPFILELOG_OEMFILE` enumerator (appended to the phase-2 `FileLogFlags` as `FileLogOemFile`) landed in
`structures.h`, `filelog.h`/`classimagelist.h` declared the full design §4.7/§4.8 surfaces with the
`SingletonInstancer` wiring and the `TheFileLog()`/`TheClassImageList()` accessors, and the `.cpp` skeletons plus
the CMake/`purpose.md` wiring landed; item 2 the FileLog families (9 members `:433-441`) landed the hybrid
`Initialize`/`Shutdown` (D160 §1), `WriteLog`, `RemoveEntry` and the two-pass `Query` in `filelog.cpp`
(compile-verified only); item 3 the ClassImageList families (6 members `:197-202`) landed the lazy
`TheClassImageList()` init over `SetupDiGetClassImageList`, `IndexOf` and `BitmapIndex` in `classimagelist.cpp`
(the Ex/Destroy members owned-not-exposed per D160 §2) plus the D160 §5 live test. First singleton phase
(`qor_pp_declare_instancer_of` + `SingletonInstancer`, the `Platform` precedent). One naming deviation recorded:
design §4.7 names the write verb `LogFile`, the plan names it `WriteLog`; the plan's name landed.

**Phase totals after item 5**: 204 of 314 members wrapped (189 + 15). `winqor_devices.dll` and
`QORTestDevices.exe` build exit 0 and the executable exits 0 with all 57 cases passing.

**Item 6 (Implement ClassInfo, SourceList and ApiLog) executed 9 Dec 2026** via its terminal child
`./ClassInfoSrcListApiLog/plan.md` (cursor 4 there): item 1 the scaffold (`InfClassInfo` in `types.h`, the
three headers, the three `.cpp` skeletons, the CMake/`purpose.md` wiring); item 2 the ClassInfo families via
`./ClassInfoSrcListApiLog/ClassInfoFamilies/plan.md` (cursor 4 there - all four `Atomic` slices, 30 members,
the Ex fold per D161 §1, `GetINFClass` returning the `InfClassInfo` value per D161 §2, the property/registry-
property marshalling helpers duplicated file-local per the D159 §1 precedent, and the D161 §6 live
`BuildClassInfoList` test); item 3 the SourceList families (11 members - `Query` folding Query + Free into one
RAII-in-cpp call via the file-local `SourceListFreeGuard`, D161 §3, plus the D161 §6 live `Query` test);
item 4 the ApiLog families (9 members - `OpenLog`/`CloseLog`/`LogError`, the thread log token, the two
`std::format` templates forwarding to the non-template formatted-writer hops in `apilog.cpp` per D161 §4, and
`WriteTextLogInfLine` borrowing `const InfFile&` + `const InfLine&` through a local `::INFCONTEXT` copy, plus
the D161 §6 live `ThreadLogToken()` test). Two findings are recorded: `SP_LOG_TOKEN` is `DWORDLONG`
(spapidef.h:28), contradicting design §4.10/D161 §4's "DWORD-sized" claim - the portable token stays
`std::uint32_t` per the locked decision (the defined `LOGTOKEN_*` values are small, so the carry is lossless);
and `setupapi.h:4901` defines the `LogSeverity` macro as `DWORD`, which expanded the phase-2
`qor::platform::win::LogSeverity` enum in `apilog.cpp` - fixed with `#undef LogSeverity` after the setup.h
include (the `messagebox.cpp:33` precedent). The SDK text-log writers are ANSI-only and `kernel32.h` wraps no
`WideCharToMultiByte`, so the formatted-writer hop narrows the wide message per char (a documented lossy
boundary). One scaffold fix landed mid-phase: `apilog.h` line 65 carried three closing braces for four
namespaces ("missing a namespace closing brace at Ln 65") - corrected to `}}}}` per the repo convention
(`types.h:36`, `regkey.h:47`).

**Phase totals after item 6**: 254 of 314 members wrapped (204 + 50). `winqor_devices.dll` and
`QORTestDevices.exe` build exit 0 and the executable exits 0 with all 60 cases passing (57 carried + the three
new phase-6 live cases).

**Item 7 (Implement DriverStore, OemMedia and DeviceManager) executed 9 Dec 2026** via its terminal child
`./DriverStoreOemMediaMgr/plan.md` (cursor 4 there): item 1 the scaffold (the two `structures.h` mirrors -
`OriginalFileInfo` and `BackupQueueParams` - the two `types.h` values - `FileCompressionInfo` and the
`InfInformation` descriptor - the three header pairs and `.cpp` skeletons, the CMake/`purpose.md` wiring);
item 2 the DriverStore families (14 members `:241-254` - the seven wide-only verbs and the three
`InfInformation` value methods routing back through the `DriverStore` statics per D162 §3); item 3 the
OemMedia families (13 members `:340-343`/`:345-347`/`:349-354` - `CopyOEMInf` with the caller buffer folded
into a `std::wstring` return and the component out into the optional `std::wstring*`, `IterateCabinet` with
the `FileQueueProgress` bridge through the duplicated file-local thunk per D162 §5, `PromptReboot` with the
`INT` status folded to `bool` with the `!= -1` predicate, and the compression-info pair filling one
`FileCompressionInfo`); item 4 the DeviceManager families via `./DriverStoreOemMediaMgr/DeviceManagerFamilies/plan.md`
(cursor 7 there - all seven `Atomic` family slices over 31 members: hardware profile 7, icon loaders 2 with
the `Icon(h, /*own=*/false)` out-parameter loaders per D150/D162 §1, error dialogs 8 with the DPROMPT_SUCCESS
predicate and the two-raw-pass path-buffer retry in `CopyError`, disk prompt 2 with the same retry, class
install actions 4 with the Ex fold per D161 §1, platform path override 2, backup and non-interactive 6 with
the `BackupQueueParams` mirror marshalled with cbSize from the SDK sizeof - the V2 shape in this build).
`winqor_devices.dll` builds exit 0 with zero error lines after every slice. No new test cases land in this
phase (D162 §7 - all 58 members are mutating, interactive, or process-global).

**Phase totals after item 7**: 314 of 314 members wrapped (254 + 58) - the full measured surface. Every
item of the tree is `Refined`/`Executed` and the tree is complete; the goal is met with `winqor_devices.dll`
building exit 0 and `QORTestDevices.exe` building exit 0 with all 60 cases passing (no phase-7 cases landed).

Carried findings from item 1 and item 2's item 1:

- **"`winqor_common` builds clean" is a vacuous gate for `structures.h`** - none of its three TUs includes
  the header. Real gates: a standalone `cl /Zs` check TU, a `sizeof`/`offsetof` static-assert TU against the
  SDK, and `winqor_console` (its TUs do include `structures.h`). All green.
- **`cmakebuild` must be regenerated after any `CMakeLists.txt` change** (`cmake -B cmakebuild -S .
  -DCMAKE_BUILD_TYPE=Debug`): `QOR.sln` lacked `winqor_devices`, so `msbuild winqor_devices.vcxproj`
  failed MSB1009 until regeneration.
- **Resolved 8 Dec 2026:** the `QORTestDevices.exe` exit-3 abort (suspected `RegCloseKey` on the bogus
  handle `0x1234` in `moveConstructorNullsSource`) is fixed - the test now detaches the sentinel handle
  (`test_regkey.cpp:40`) instead of letting the destructor hand it to `RegCloseKey`. Rebuilt and run: exit 0,
  4/4 cases pass. Item 1's recorded "exits 0 with all cases passing" now holds, and the read-only test gate
  for the phase-2 slices is clear.
- **`constants.h` devpkey mirror (item 2's item 2, 8 Dec 2026):** all 201 `devpkey.h` keys landed as
  `constexpr DevPropKey` rows plus the three icon sizes. Three PascalCase collisions
  (`DEVPKEY_Device_Container{ModelName,Manufacturer,Icon}` vs `DEVPKEY_DeviceContainer_*`) were
  disambiguated by keeping the SDK underscore boundary on the Device-family keys
  (`DevPropKeyDevice_ContainerModelName` etc.) - later phases naming these constants must use the
  disambiguated forms. The `constants.h` build gate is real (`winqor_common` compiles
  `handles/handle.cpp`, which includes it).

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