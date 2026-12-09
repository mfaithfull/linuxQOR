---
Type: Plan
Title: "Wrap the DiskSpaceList families"
Parent: ../plan.md
Level: 2
Cursor: 3
Items:
  - Title: Wrap the disk space list lifecycle and queries
    Status: Atomic
    Content:
  - Title: Wrap the disk space adjust and add
    Status: Atomic
    Content:
  - Title: Wrap the disk space remove
    Status: Atomic
    Content:
---

## Goal

Wrap the 23 `SetupApi` members of the disk-space-list families (lifecycle and queries 9, adjust and add
8, remove 6) behind the `DiskSpaceList` surface scaffolded by the parent's item 1, in three family
slices, with D151-legal live tests on the allow-listed members only (create/query/destroy; D159 §5).

## Resume

Cursor 3 - all three `Atomic` slices executed 9 Dec 2026 (phase 4, the `DiskSpaceList` half). The parent's
item-1 scaffold landed `diskspace.h` first; this child then landed all 23 members behind `DiskSpaceList` in
`diskspace.cpp`:

- Slice 1 (lifecycle and queries, 9 - recorded over-cap, D159 §5): constructor/destructor over
  `SetupCreateDiskSpaceListW`/`SetupDestroyDiskSpaceList`, static `Duplicate` over `SetupDuplicateDiskSpaceListW`
  (compile-verified, not on the D151 allow-list), `QueryDrives` over `SetupQueryDrivesInDiskSpaceListW`
  (two-pass via `RequiredSize` into `std::vector<std::wstring>`), and `QuerySpaceRequired` over
  `SetupQuerySpaceRequiredOnDriveW` (host-dependent, compile-verified per the D158 §3 classification). The
  D151-allow-listed live tests in `test_diskspace.cpp` (create/destroy cycle; `QueryDrives()` on a fresh list
  is empty).
- Slice 2 (adjust and add, 8 - recorded over-cap, D159 §5): `Adjust`/`Add`/`AddSection`/`AddInstallSection`.
  `Add`'s operation is a plain `unsigned` (D152 §3). Compile-verified.
- Slice 3 (remove, 6): `Remove`/`RemoveSection`/`RemoveInstallSection`. Compile-verified.

Findings recorded:

- **`QueryDrives` on a fresh list is empty**: a freshly created disk space list references no drives, so the
  first (null-buffer) pass reports `RequiredSize` 0 and the result is an empty vector - the D151-legal shape
  assertion.
- **`QuerySpaceRequired` returns `long long`**: the `LONGLONG` out-param is folded to `long long` per the design
  §4.6; the reserved parameters pass null.
- **Build/test gate**: `winqor_devices.dll` and `QORTestDevices.exe` build exit 0; the executable exits 0 with
  all 56 cases passing (the 50 carried from phases 1-3 plus phase 4's 6 new cases - the 3 DiskSpaceList cases
  here and the 3 FileQueue cases in the sibling child).

## Context

- Parent goal (`../plan.md`): implement `winqor_devices` over all 314 `SetupApi` members per
  `docs/future/winqor_devicesDesign.md`. This plan is the parent's item 3 - the `DiskSpaceList` half of
  phase 4; the phase's second handle family (`HDSKSPC`) and the first consumer of the
  `DiskSpaceListFlags` vocabulary (phase 2) and of the `InfFile` borrow inside a list verb.
- Inputs (must be executed first): the parent's item 1 scaffold (`filequeue.h`/`diskspace.h` exist and
  build).
- Member assignments (measured from `api_layer/setup/setup.h`, 7 Dec 2026): lifecycle and queries 9
  (`:401-409` - `SetupCreateDiskSpaceListA/W`, `SetupDuplicateDiskSpaceListA/W`,
  `SetupDestroyDiskSpaceList`, `SetupQueryDrivesInDiskSpaceListA/W`,
  `SetupQuerySpaceRequiredOnDriveA/W`); adjust and add 8 (`:413-420` - `SetupAdjustDiskSpaceListA/W`,
  `SetupAddToDiskSpaceListA/W`, `SetupAddSectionToDiskSpaceListA/W`,
  `SetupAddInstallSectionToDiskSpaceListA/W`); remove 6 (`:424-429` - `SetupRemoveFromDiskSpaceListA/W`,
  `SetupRemoveSectionFromDiskSpaceListA/W`, `SetupRemoveInstallSectionFromDiskSpaceListA/W`). 9 + 8 +
  6 = 23, every member owned exactly once (D147 partition; cut locked by D159 §5).
- A/W note: A/W pairs collapse to one wide-only method; the `.cpp` selects W. The constructor takes the
  phase-2 `DiskSpaceListFlags` enum (`SPDSL_*`); `Add`'s operation stays a plain `unsigned` per D152 §3
  (`DiskSpaceOperation` is the `Reserved = 0` placeholder); `QuerySpaceRequired` returns `long long`
  (`LONGLONG`).
- Test policy (D151 hard constraint + D159 §5): live tests only for create/destroy and `QueryDrives`
  shape on a fresh list; `Duplicate` (not on the allow-list), `QuerySpaceRequired` (host-dependent,
  D158 §3 classification), `Adjust`, the `Add*` family and the `Remove*` triple are compile-verified
  and never executed.

## Decisions

- `docs/agent/decisions/D159.md` - the slice cut (three family slices, enumerated above) and the
  `Duplicate`/`QuerySpaceRequired` test classifications (§5).
- `docs/agent/decisions/D151.md` - read-path-only tests; mutating members compile-verified.
- `docs/agent/decisions/D147.md` - the family partition is authoritative (context).
- `docs/agent/decisions/D156.md` - the recorded-deviation mechanism the 9/8-member slices use.

## Wrap the disk space list lifecycle and queries

One pass over `diskspace.cpp` plus one test file and one wiring edit (4 units; 9 SDK members - recorded
over-cap slice, D159 §5):

1. `diskspace.cpp` - constructor/destructor and `Duplicate`: the constructor creates via
   `SetupCreateDiskSpaceListW` (`:402`, `DiskSpaceListFlags` marshalled, reserved params null); the
   destructor destroys via `SetupDestroyDiskSpaceList` (`:405`) unless `Detach()`ed; static `Duplicate`
   over `SetupDuplicateDiskSpaceListW` (`:404`) - not on the D151 allow-list, compile-verified (D159 §5).
2. `diskspace.cpp` - query bodies: `QueryDrives` over `SetupQueryDrivesInDiskSpaceListW` (`:407`,
   two-pass via `RequiredSize` into `std::vector<std::wstring>`); `QuerySpaceRequired` over
   `SetupQuerySpaceRequiredOnDriveW` (`:409`, `long long` out) - host-dependent, compile-verified
   (D158 §3 classification, D159 §5).
3. `test/devices/test_diskspace.cpp` - D151-allow-listed cases: construct a `DiskSpaceList` (create
   succeeds); `QueryDrives()` on the fresh list returns a well-formed empty result (shape); the
   destructor destroys cleanly (a create/destroy cycle without error).
4. Edit `test/devices/CMakeLists.txt`: add `test_diskspace.cpp` to the `QORTestDevices` sources.

Inputs verified: parent item 1 built green (`diskspace.h` exists). Stop condition: `winqor_devices` and
`QORTestDevices` build exit 0 and the `QORTestDevices` executable exits 0 with all cases passing.

## Wrap the disk space adjust and add

One pass over `diskspace.cpp` plus one compile-verification pass (2 units; 8 SDK members - recorded
over-cap slice, D159 §5):

1. `diskspace.cpp` - `Adjust` over `SetupAdjustDiskSpaceListW` (`:414`, `long long` amount), `Add` over
   `SetupAddToDiskSpaceListW` (`:416`, plain `unsigned` operation per D152 §3), `AddSection` over
   `SetupAddSectionToDiskSpaceListW` (`:418`, `const InfFile&` + optional list-INF borrow),
   `AddInstallSection` over `SetupAddInstallSectionToDiskSpaceListW` (`:420`, `const InfFile&` +
   layout-INF borrow). All mutating -> compile-verified only (D151).
2. Compile-verification pass per the D151 rule (the verbs referenced from the build; never executed).

Inputs verified: slice 1 above built green. Stop condition: `winqor_devices` builds exit 0 with zero
error lines.

## Wrap the disk space remove

One pass over `diskspace.cpp` plus one compile-verification pass (2 units; 6 SDK members):

1. `diskspace.cpp` - `Remove` over `SetupRemoveFromDiskSpaceListW` (`:425`, plain `unsigned` operation
   per D152 §3), `RemoveSection` over `SetupRemoveSectionFromDiskSpaceListW` (`:427`, `const InfFile&`
   + optional list-INF borrow), `RemoveInstallSection` over
   `SetupRemoveInstallSectionFromDiskSpaceListW` (`:429`, `const InfFile&` + layout-INF borrow). All
   mutating -> compile-verified only (D151).
2. Compile-verification pass per the D151 rule (the verbs referenced from the build; never executed).

Inputs verified: slice 2 above built green. Stop condition: `winqor_devices` builds exit 0 with zero
error lines.