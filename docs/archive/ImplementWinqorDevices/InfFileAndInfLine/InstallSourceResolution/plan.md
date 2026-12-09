---
Type: Plan
Title: "Wrap the INF install and source-resolution families"
Parent: ../plan.md
Level: 2
Cursor: 3
Items:
  - Title: Wrap the INF section install and file install
    Status: Atomic
    Content:
  - Title: Wrap the source file location, size and target
    Status: Atomic
    Content:
  - Title: Wrap the directory id and source info
    Status: Atomic
    Content:
---

## Goal

Wrap the 24 `SetupApi` members of the install/source-resolution families (INF section install 8, file
install 4, source file location/size/target 6, directory id and source info 6) behind the `InfFile`
install surface, in three family slices, with the `FileQueueProgress` bridge and the nullable
`Window`/`RegKey` wiring landing in slice 1 (D158 §2); every mutating member compile-verified only
(D151).

## Resume

Cursor 3 - all three slices executed 9 Dec 2026; this plan is complete. Slice 1 (12 SDK members -> 6
portable methods + bridge): the file-local `FileProgressThunk` (`PSP_FILE_CALLBACK_W` bridge pinning the
`FileQueueProgress` through `Context`, folding the bool to `FILEOP_DOIT`/`FILEOP_ABORT`, extracting
Target/Source from `FILEPATHS_W` on the per-file notifications only) plus `InstallFromInfSection`,
`InstallFilesFromInfSection` (raw `void* fileQueue` - the native `HSPFILEQ`; the `FileQueue` type lands in
phase 4), `InstallServicesFromInfSection(Ex)` (null device-info params), `InstallFile`/`Ex` (the
`InfLine` context passed as `reinterpret_cast<::PINFCONTEXT>`, layout-identical). Slice 2 (6 members -> 3
methods): `GetSourceFileLocation`, `GetSourceFileSize`, `GetTargetPath` with the two-pass buffer/
`RequiredSize` retry, plus the `DiskInfFixture` test helper. Slice 3 (6 members -> 3 methods):
`SetDirectoryId`/`Ex`, `GetSourceInfo`. D151 compile-verification: the six install verbs and the
`SetDirectoryId` family are referenced from `infInstallAndDirectoryMembersCompileVerification`
(`test_inffile.cpp`), never executed. Stop conditions met: `winqor_devices.dll` and `QORTestDevices.exe`
build exit 0 and the suite runs 49/49 passing with exit 0 (44 pre-existing + 4 source-resolution cases +
the install/directory compile-verification case).

Findings recorded against the slices' test policy (D156 mechanism):

- `GetSourceFileLocation`/`GetSourceFileSize` return FALSE on the minimal synthetic fixture - they resolve
  against the actual source environment (the real source files/disks the INF names), not the fixture text.
  Slice 2's expected "resolves a fixture source file to a path-shaped string" and "returns the fixture's
  declared size" do not hold (the fixture declares no size at all). The two members are reclassified as
  file-dependent readers, extending D158 section 3's host-dependent classification; the live case
  (`sourceFileQueriesCompleteSafelyOnSyntheticFixture`) asserts safe completion - the handle stays valid -
  not resolution.
- `GetSourceInfo` does not validate the source id - it returns TRUE for an absent id (999). Slice 3's
  "absent ids fail cleanly" holds only as the no-throw safety property;
  `getSourceInfoWithAbsentSourceIdIsSafe` asserts the handle stays valid after the call. The two planned
  shape cases pass as written: `getTargetPathReturnsSectionTargetPath` and
  `getSourceInfoReturnsShapedResultForKnownSourceId`.

The parent item 3 is now complete with `../ParsingAndReaders/plan.md`; the next parent item is 4 (the
reg-key overloads), executed the same day.

## Context

- Parent goal (`../plan.md`): implement `winqor_devices` over all 314 `SetupApi` members per
  `docs/future/winqor_devicesDesign.md`. This plan is the parent's item 3 - the mutating half of the
  INF phase. Phase 4's `FileQueue`/`DiskSpaceList` borrow `const InfFile&` and reuse this slice's
  bridge.
- Inputs (must be executed first): the parent's item 1 scaffold, and the sibling child
  `../ParsingAndReaders/plan.md` executed (the fixture helper and the `InfFile` open/find surface are
  live).
- Member assignments (measured from `api_layer/setup/setup.h`, 7 Dec 2026): INF section install 8
  (`:322-329` - `SetupInstallFromInfSectionA/W`, `SetupInstallFilesFromInfSectionA/W`,
  `SetupInstallServicesFromInfSectionA/W/ExA/ExW`); file install 4 (`:333-336` - `SetupInstallFileA/W`,
  `SetupInstallFileExA/W`); source file location/size/target 6 (`:356-361` -
  `SetupGetSourceFileLocationA/W`, `SetupGetSourceFileSizeA/W`, `SetupGetTargetPathA/W`); directory id
  and source info 6 (`:387-392` - `SetupSetDirectoryIdA/W/ExA/ExW`, `SetupGetSourceInfoA/W`).
  8 + 4 + 6 + 6 = 24, every member owned exactly once (D147 partition; cut locked by D158 §5).
- Nullable parameters (D158 §2): owner window as `qor::ref_of<Window>::type` (HWND via `GetHandle()` or
  null, D149); `RelativeKeyRoot` as `RegKey*` (native HKEY or null); the file callback as
  `const FileQueueProgress*` bridged to `PSP_FILE_CALLBACK_W` by a file-local thunk in `inffile.cpp`
  (`types.h` signature: `std::function<bool(unsigned notification, const std::wstring& contextInfo)>`).
- Test policy (D151 + D158 §3): every slice-1 member is mutating -> compile-verified, never executed.
  Slice 2's readers are D151-legal reads -> live tests over a synthetic INF with
  `[SourceDisksNames]`/`[SourceDisksFiles]`. Slice 3: the `SetDirectoryId` family is `Set*` ->
  compile-verified (D151); `GetSourceInfo` is a read -> live test.

## Decisions

- `docs/agent/decisions/D158.md` - the slice cut (three family slices, enumerated above), the bridge and
  nullable-parameter wiring, and the recorded over-cap deviation of the 12-member slice.
- `docs/agent/decisions/D151.md` - read-path-only tests; mutating members compile-verified.
- `docs/agent/decisions/D149.md` - owner-window parameters are nullable `ref_of<Window>::type`.
- `docs/agent/decisions/D156.md` - the recorded-deviation mechanism the 12-member slice uses.

## Wrap the INF section install and file install

One pass over `inffile.cpp` plus one compile-verification pass (4 units; 12 SDK members - the one
recorded over-cap slice, D158 §5 per the D156 §2 mechanism: the family is cohesive, every member takes
an `HINF` plus a section name, and splitting it would strand the bridge):

1. `inffile.cpp` - the `FileQueueProgress` -> `PSP_FILE_CALLBACK_W` bridge: a file-local thunk that
   pins the `std::function` for the call's duration and forwards (notification, context info) to it;
   wired into every callback-taking install body; null progress passes null.
2. `inffile.cpp` - install bodies: `InstallFromInfSection` (`:322-323`, nullable owner window and
   `RelativeKeyRoot` per D158 §2), `InstallFilesFromInfSection` (`:324-325`),
   `InstallServicesFromInfSection`/`Ex` (`:326-329`).
3. `inffile.cpp` - `InstallFile`/`Ex` bodies (`:333-336`, the `InfLine` argument passed through the
   value mirror).
4. Compile-verification pass per the D151 rule (the verbs referenced from the build; never executed).

Inputs verified: parent item 1 and the `ParsingAndReaders` child executed. Stop condition:
`winqor_devices` builds exit 0 with zero error lines.

## Wrap the source file location, size and target

One pass over `inffile.cpp` plus one test-file edit (2 units; 6 SDK members):

1. `inffile.cpp` - `GetSourceFileLocation` (`:356-357`, buffer/`RequiredSize` retry, `SourceId`
   out-param), `GetSourceFileSize` (`:358-359`), `GetTargetPath` (`:360-361`).
2. `test/devices/test_inffile.cpp` - fixture extension: a second synthetic INF with
   `[SourceDisksNames]`/`[SourceDisksFiles]`; D151-legal cases: `GetSourceFileLocation` resolves a
   fixture source file to a path-shaped string; `GetSourceFileSize` returns the fixture's declared
   size; `GetTargetPath` returns the fixture's target-section path (shape assertions).

Inputs verified: slice 1 above built green. Stop condition: `winqor_devices` and `QORTestDevices` build
exit 0 and the `QORTestDevices` executable exits 0 with all cases passing.

## Wrap the directory id and source info

One pass over `inffile.cpp` plus one test-file edit (3 units; 6 SDK members):

1. `inffile.cpp` - `SetDirectoryId`/`Ex` (`:387-390`): `Set*` -> compile-verified only (D151).
2. `inffile.cpp` - `GetSourceInfo` (`:391-392`, buffer/`RequiredSize` retry).
3. `test/devices/test_inffile.cpp` - add case: `GetSourceInfo` on the disk fixture returns a shaped
   result for a known source id (shape only; absent ids fail cleanly without throwing).

Inputs verified: slice 2 above built green. Stop condition: `winqor_devices` and `QORTestDevices` build
exit 0 and the `QORTestDevices` executable exits 0 with all cases passing.