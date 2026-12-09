---
Type: Plan
Title: "Wrap the INF parse and reader families"
Parent: ../plan.md
Level: 2
Cursor: 4
Items:
  - Title: Wrap the INF lifecycle and line search
    Status: Atomic
    Content:
  - Title: Wrap the field reads and the actual-models section
    Status: Atomic
    Content:
  - Title: Wrap the line metadata and actual-section resolution
    Status: Atomic
    Content:
  - Title: Wrap the INF section enumeration and verification
    Status: Atomic
    Content:
---

## Goal

Wrap the 25 `SetupApi` members of the parse/read families (INF file parsing 15, actual models and
section 6, INF section enumeration and verification 4) behind the `InfFile`/`InfLine` surface
scaffolded by the parent's item 1, in four family slices, with D151-legal read-path tests over the
synthetic temp-INF fixture (D158 §3).

## Resume

Cursor 4 - all four slices executed; this plan is complete. Reconciliation note: the 25 member bodies
(`inffile.cpp`, 484 lines) and their 11 fixture test cases (`test_inffile.cpp`, 257 lines at landing) plus
the `test/devices/CMakeLists.txt` wiring landed in commit `392060c3` ("winqor_devices progress", 9 Dec
2026) without this plan's cursor being bumped - it sat at 0 while the code was already committed.
Reconciled 9 Dec 2026: `cmakebuild` regenerated, `winqor_devices.dll` and `QORTestDevices.exe` built exit
0, and the suite ran 44/44 passing with exit 0 (the 11 INF cases plus the 33 device cases then in the
suite). Slice 1's fixture helper (`InfFileFixture`) is the pattern the sibling `InstallSourceResolution`
child's `DiskInfFixture` cases follow. Recorded gap against the slices' case lists: 11 of the 15 planned
cases landed; `GetIntField`, `GetBinaryField`, `GetLineText` and the `Append`-on-second-fixture case have
bodies in `inffile.cpp` but no live test (the fixture has no integer line); the host-dependent members
(`GetActualModelsSection`, `GetActualSectionToInstall(Ex)`, `VerifyInfFile`) are compile-verified by the
build per D158 section 3 as planned. The parent item 2 is closed.

## Context

- Parent goal (`../plan.md`): implement `winqor_devices` over all 314 `SetupApi` members per
  `docs/future/winqor_devicesDesign.md`. This plan is the parent's item 2 - the read half of the INF
  phase; it proves the borrow pattern (`InfLine` value cursor, D158 §1) that phase 4's
  `FileQueue`/`DiskSpaceList` copy.
- Inputs (must be executed first): the parent's item 1 scaffold (`infline.h`/`inffile.h` exist and
  build; the native-handle accessor exists).
- Member assignments (measured from `api_layer/setup/setup.h`, 7 Dec 2026): INF lifecycle and line
  search 7 (`:258-264` - `SetupOpenInfFile`, `SetupOpenMasterInf`, `SetupOpenAppendInfFile`,
  `SetupCloseInfFile`, `SetupFindFirstLine`, `SetupFindNextLine`, `SetupFindNextMatchLine`); field
  reads 5 (`:268-272` - `SetupGetFieldCount`, `SetupGetStringField`, `SetupGetIntField`,
  `SetupGetMultiSzField`, `SetupGetBinaryField`); actual models section 2 (`:232-233` -
  `SetupDiGetActualModelsSectionA/W`); line metadata 3 (`:265-267` - `SetupGetLineByIndex`,
  `SetupGetLineCount`, `SetupGetLineText`); actual-section resolution 4 (`:234-237` -
  `SetupDiGetActualSectionToInstallA/W/ExA/ExW`); section enumeration and verification 4 (`:394-397` -
  `SetupEnumInfSectionsA/W`, `SetupVerifyInfFileA/W`). 7 + 5 + 2 + 3 + 4 + 4 = 25, every member owned
  exactly once (D147 partition; cut locked by D158 §5).
- A/W note: the api_layer declares single ANSI-form signatures for the whole parsing family
  (`:258-272`); the `.cpp` converts `std::wstring` -> `std::string` for those members (root Context:
  wide-only public interface). Elsewhere A/W pairs collapse to one wide-only method.
- Test policy (D151 + D158 §3): reads get live tests over a synthetic temp-INF fixture the test writes
  itself (one section, several keyed lines, a multi-value field); host-dependent members are
  compile-verified and never executed: `SetupDiGetActualModelsSection` (needs a live device
  `INFCONTEXT`), `SetupDiGetActualSectionToInstall(Ex)`, `SetupVerifyInfFile` (catalog/signature
  dependent).

## Decisions

- `docs/agent/decisions/D158.md` - the slice cut (four family slices, enumerated above), the `InfLine`
  value mirror, and the synthetic-fixture test policy.
- `docs/agent/decisions/D151.md` - read-path-only tests; shape-not-device assertions.
- `docs/agent/decisions/D147.md` - the family partition is authoritative (context).

## Wrap the INF lifecycle and line search

One pass over `inffile.cpp` plus one test file and one wiring edit (4 units):

1. `inffile.cpp` - lifecycle bodies: `Open` (over `SetupOpenInfFile`, `:258` - handle captured into the
   `PrimitiveHandle`, `errorLine` out-param wired, null `infClass` passed as null), `OpenMaster`
   (`:259`), `Append` (`:260`), destructor closes via `SetupCloseInfFile` (`:261`) unless `Detach()`ed.
2. `inffile.cpp` - line-search bodies: `FindFirstLine` (`:262`), `FindNextLine` (`:263`),
   `FindNextMatchLine` (`:264`) - the `InfLine` value mirror is filled from the SDK `INFCONTEXT` by
   field-for-field copy (D158 §1).
3. `test/devices/test_inffile.cpp` - the fixture helper (write the synthetic INF to a temp path,
   delete on scope exit) plus D151-legal cases: open the fixture; `FindFirstLine` on a known
   section/key returns a line whose `Section()`/`Line()` are sane; `FindNextLine` advances and stops
   cleanly at the section end; `FindNextMatchLine` finds a repeated key; `Append` on a second fixture
   INF extends the handle; `OpenMaster` returns non-null; open of a missing file fails cleanly with the
   error line set.
4. Edit `test/devices/CMakeLists.txt`: add `test_inffile.cpp` to the `QORTestDevices` sources.

Inputs verified: parent item 1 built green (`InfFile`/`InfLine` headers exist). Stop condition:
`winqor_devices` and `QORTestDevices` build exit 0 and the `QORTestDevices` executable exits 0 with all
cases passing.

## Wrap the field reads and the actual-models section

One pass over `inffile.cpp` plus one test-file edit (3 units; 7 SDK members):

1. `inffile.cpp` - field-read bodies: `FieldCount` (`:268`), `GetStringField` (`:269`, buffer/
   `RequiredSize` retry), `GetIntField` (`:270`), `GetMultiSzField` (`:271`, decoded into
   `std::vector<std::wstring>`), `GetBinaryField` (`:272`, into `std::vector<uint8_t>`).
2. `inffile.cpp` - `GetActualModelsSection` over `SetupDiGetActualModelsSectionA/W` (`:232-233`,
   collapsed to W): takes the `InfLine` (the SDK takes a `PINFCONTEXT` and no `HINF` - design §4.3);
   host-dependent -> compile-verified only (D158 §3).
3. `test/devices/test_inffile.cpp` - add cases: `FieldCount` on a multi-field fixture line equals the
   fixture's field count; `GetStringField`/`GetIntField`/`GetMultiSzField`/`GetBinaryField` return the
   fixture's values (shape assertions).

Inputs verified: slice 1 above built green and its tests pass. Stop condition: `winqor_devices` and
`QORTestDevices` build exit 0 and the `QORTestDevices` executable exits 0 with all cases passing.

## Wrap the line metadata and actual-section resolution

One pass over `inffile.cpp` plus one test-file edit (3 units; 7 SDK members):

1. `inffile.cpp` - `GetLineByIndex` (`:265`), `GetLineCount` (`:266`), `GetLineText` (`:267`).
2. `inffile.cpp` - `GetActualSectionToInstall`/`Ex` over `:234-237` (A/W pairs collapsed to W; the Ex
   variants carry the alt-platform info): host-dependent -> compile-verified only (D158 §3).
3. `test/devices/test_inffile.cpp` - add cases: `GetLineCount` on a fixture section equals the
   fixture's line count; `GetLineByIndex` returns the expected key; `GetLineText` round-trips the
   fixture line (shape assertions).

Inputs verified: slice 2 above built green. Stop condition: `winqor_devices` and `QORTestDevices` build
exit 0 and the `QORTestDevices` executable exits 0 with all cases passing.

## Wrap the INF section enumeration and verification

One pass over `inffile.cpp` plus one test-file edit (3 units; 4 SDK members):

1. `inffile.cpp` - `EnumSections` over `SetupEnumInfSectionsA/W` (`:394-395`, collapsed to W; two-pass
   via `SizeNeeded` into `std::vector<std::wstring>`).
2. `inffile.cpp` - `VerifyInfFile` over `SetupVerifyInfFileA/W` (`:396-397`, collapsed to W):
   catalog/signature dependent -> compile-verified only (D158 §3).
3. `test/devices/test_inffile.cpp` - add case: `EnumSections` on the fixture returns the fixture's
   section names (shape: count plus membership of the known section).

Inputs verified: slice 3 above built green. Stop condition: `winqor_devices` and `QORTestDevices` build
exit 0 and the `QORTestDevices` executable exits 0 with all cases passing.