---
Type: Plan
Title: "Implement FileQueue and DiskSpaceList"
Parent: ../plan.md
Level: 1
Cursor: 3
Items:
  - Title: Scaffold FileQueue and DiskSpaceList
    Status: Atomic
    Content:
  - Title: Wrap the FileQueue families
    Status: Refined
    Content: ./FileQueueFamilies/plan.md
  - Title: Wrap the DiskSpaceList families
    Status: Refined
    Content: ./DiskSpaceFamilies/plan.md
---

## Goal

Wrap the 56 `SetupApi` members of the file-queue and disk-space-list families behind the move-only
`FileQueue` and `DiskSpaceList` RAII types, per design §4.5/§4.6, with D151-legal live tests on the
allow-listed members only.

## Resume

Cursor 3 - all three items executed 9 Dec 2026 (phase 4). Item 1 (scaffold `Atomic`) landed the
`FileCopyParams` mirror in `structures.h`, `filequeue.h`/`diskspace.h` (the full design §4.5/§4.6 surfaces
declared), the `filequeue.cpp`/`diskspace.cpp` skeletons, and the `io/devices/CMakeLists.txt` + `purpose.md`
wiring; `winqor_devices` built exit 0. Item 2 (FileQueue families, 33 members) executed via
`./FileQueueFamilies/plan.md` (cursor 4 there - four `Atomic` slices); item 3 (DiskSpaceList families,
23 members) executed via `./DiskSpaceFamilies/plan.md` (cursor 3 there - three `Atomic` slices).

Phase-4 member cut confirmed: 56 members, every member owned exactly once (D147). FileQueue 33 (lifecycle 7,
copy 8, delete/rename 8, commit/scan/callbacks 9 + `SetupUninstallNewlyCopiedInfs` 1) and DiskSpaceList 23
(lifecycle/queries 9, adjust/add 8, remove 6). The D151-allow-listed live tests landed (file queue
open/close/get-count; disk space create/`QueryDrives`/destroy); everything else is compile-verified.
`winqor_devices.dll` and `QORTestDevices.exe` build exit 0 and the executable exits 0 with all 56 cases
passing. Findings (the V2 `SP_ALTPLATFORM_INFO` marshalling gap in `SetAlternatePlatform`, the
`SetupDefaultQueueCallbackW` -> `PSP_FILE_CALLBACK_W` cast in `CommitWithDefaultProgress`, and the empty
fresh-list `QueryDrives`) are recorded in the two child Resumes. The subtree below this node is terminal.

## Context

- Parent goal (`../plan.md`): implement `winqor_devices` over all 314 `SetupApi` members per
  `docs/future/winqor_devicesDesign.md`. This plan is the parent's item 4 - the third and fourth handle
  families (`HSPFILEQ`, `HDSKSPC`) and the first consumer of `FileQueueProgress` as a commit-callback
  bridge.
- Inputs (must be executed first): the sibling children `../../ApiRegistryAndRegKey/plan.md` (the
  `winqor_devices` target and the `test/devices` harness exist and build),
  `../../VocabAndDeviceInfoList/plan.md` (vocabulary: `CopyStyle`, `FileQueueScanFlags`,
  `DiskSpaceListFlags`, `AlternatePlatformInfo`, the `DiskSpaceOperation` placeholder in
  `common/structures.h`; `FileQueueProgress` in `types.h`), and `../../InfFileAndInfLine/plan.md`
  (`InfFile` landed with the native-handle accessor - the `FileQueue`/`DiskSpaceList` verbs borrow
  `const InfFile&`). `io/devices/` holds `infline.h`/`inffile.h`/`inffile.cpp` after phase 3 executes.
- Member assignments (measured from `api_layer/setup/setup.h`, 7 Dec 2026, re-verified at this
  refinement): file queue lifecycle 7 (`:276-279`, `:282-284` - the family's `:280-281`
  platform-path-override pair goes to `DeviceManager` in phase 7), file queue copy 8 (`:288-295`), file
  queue delete and rename 8 (`:299-306`), file queue commit/scan/callbacks 9 (`:310-318`),
  `SetupUninstallNewlyCopiedInfs` 1 (`:344`, queue-scoped per D147), disk space lifecycle and queries 9
  (`:401-409`), adjust and add 8 (`:413-420`), remove 6 (`:424-429`). 7 + 8 + 8 + 9 + 1 + 9 + 8 + 6 =
  56, every member owned exactly once (D147).
- Design §4.5 maps these to `FileQueue` (move-only RAII over `HSPFILEQ` as `PrimitiveHandle`):
  constructor/dtor, `SetAlternatePlatform`, `GetCount`, `GetFlags`/`SetFlags`, the queue verbs,
  `Commit`/`CommitWithDefaultProgress`/`Scan`, `UninstallNewlyCopiedInfs`. §4.6 maps `DiskSpaceList`
  (RAII over `HDSKSPC`): constructor with `DiskSpaceListFlags`, static `Duplicate`, dtor, `QueryDrives`,
  `QuerySpaceRequired`, `Adjust`, `Add`/`AddSection`/`AddInstallSection`, the `Remove*` triple.
- Owner-window parameters (`Commit`/`Scan`/`CommitWithDefaultProgress` owner): nullable
  `ref_of<Window>::type` (D149; the `winqor_gui` link lands with the phase-3 scaffold).
- A/W note: A/W pairs collapse to one wide-only method; the `.cpp` selects W (root Context).
- Test policy (D151 hard constraint + D159 §5): live tests only for file queue open/close/get-count and
  disk space list create/query (`QueryDrives`)/destroy; every other member here is mutating or
  host-dependent and compile-verified only.

## Decisions

- `docs/agent/decisions/D159.md` - the five phase-4 decisions: the duplicated file-local bridge thunk
  (§1), the plain-unsigned queue flags/op boundary (§2), the `FileCopyParams` mirror (§3), the
  default-callback folding (§4), and the 3-item cut with recorded over-cap slices (§5).
- `docs/agent/decisions/D151.md` - read-path-only tests; hard constraint.
- `docs/agent/decisions/D149.md` - owner-window parameters are nullable `ref_of<Window>::type`.
- `docs/agent/decisions/D158.md` - the phase-3 bridge (file-local thunk in `inffile.cpp`), the `InfFile`
  native-handle accessor, and the host-dependent compile-verify classification this phase copies.
- `docs/agent/decisions/D156.md` - the recorded-deviation mechanism the over-cap slices use.

## Scaffold FileQueue and DiskSpaceList

One pass creating four files, one shared-tree edit, and two wiring edits (7 units):

1. Edit `src/platform/os/windows/common/structures.h`: add the `FileCopyParams` mirror of
   `SP_FILE_COPY_PARAMS_W` (`um/SetupAPI.h:711-724`, copied from the SDK at edit time) in
   `qor::platform::win`, field types per the D157 mapping (`PVOID` -> `void*`, `UINT` ->
   `unsigned long`, strings `std::wstring` wide-only). Landed here, not in the vocabulary child
   (D159 §3; D157/D158 §1 precedent).
2. `io/devices/filequeue.h` - `FileQueue`: move-only RAII over the native `HSPFILEQ` held as
   `qor::platform::win::PrimitiveHandle`; the full design §4.5 surface declared (constructor opens; dtor
   closes unless `Detach()`ed; `SetAlternatePlatform(const AlternatePlatformInfo&, const
   std::wstring* catalogFile)`; `unsigned GetCount(unsigned subQueueOp)`; `unsigned GetFlags()`/
   `SetFlags(unsigned mask, unsigned flags)` per D159 §2; `QueueCopy`/`QueueCopyIndirect`/
   `QueueDefaultCopy`/`QueueCopySection`/`QueueDelete`/`QueueRename` (+Section variants);
   `Commit`/`CommitWithDefaultProgress`(+overload)/`Scan`; `UninstallNewlyCopiedInfs`), plus
   `Detach()` and a portable `void*` native-handle accessor. Nullable `Window` owner per D149;
   `const InfFile&` borrows per phase 3. No system or `winqor_api*` include. License header + `// doc:`
   line.
3. `io/devices/diskspace.h` - `DiskSpaceList`: move-only RAII over `HDSKSPC` as `PrimitiveHandle`; the
   full design §4.6 surface declared (constructor with `DiskSpaceListFlags`; static
   `Duplicate(const DiskSpaceList&)`; dtor destroys; `QueryDrives()` ->
   `std::vector<std::wstring>`; `QuerySpaceRequired(const std::wstring&)` -> `long long`; `Adjust`;
   `Add`/`AddSection`/`AddInstallSection`; `Remove`/`RemoveSection`/`RemoveInstallSection`). License
   header + `// doc:` line.
4. `io/devices/filequeue.cpp` + `io/devices/diskspace.cpp` - skeletons (includes and module-internal
   helpers only; the family bodies land in the slices). License header + `// doc:` line.
5. Edit `io/devices/CMakeLists.txt`: add `filequeue.cpp` and `diskspace.cpp` to the sources (the
   `winqor_gui` link already landed with the phase-3 scaffold, D149).
6. Edit `io/devices/purpose.md`: file-table rows for `filequeue.h`/`diskspace.h`/`filequeue.cpp`/
   `diskspace.cpp`.

Inputs verified: sibling children executed (`winqor_devices` target, `test/devices` harness, vocabulary,
`types.h` `FileQueueProgress`, `InfFile` + native-handle accessor exist); the `SP_FILE_COPY_PARAMS_W`
field set copied from SDK 10.0.26100.0 at edit time, never from memory. Stop condition: building target
`winqor_devices` exits 0 with zero error lines; a grep of `filequeue.h` + `diskspace.h` for `#include`
prints only `winqor_common`/`winqor_gui`/module-internal headers (no system, no `winqor_api*` header).

## Wrap the FileQueue families

Child: `./FileQueueFamilies/plan.md` (Level 2, terminal - four `Atomic` slices over 33 members: file
queue lifecycle 7, file queue copy 8, file queue delete and rename 8, commit/scan/callbacks + uninstall
10 - the largest recorded over-cap slice, D159 §5). Slice 1 lands the D151-allow-listed live tests
(open/close/get-count); slice 4 lands the file-local progress bridge thunk with `Commit`/`Scan`
(D159 §1); slices 2-4 are compile-verified only (D151).

## Wrap the DiskSpaceList families

Child: `./DiskSpaceFamilies/plan.md` (Level 2, terminal - three `Atomic` slices over 23 members: disk
space lifecycle and queries 9, adjust and add 8, remove 6; the 9- and 8-member slices are recorded
over-cap deviations, D159 §5). Slice 1 lands the D151-allow-listed live tests (create/destroy,
`QueryDrives` shape); slices 2-3 and `Duplicate`/`QuerySpaceRequired`/`Adjust` are compile-verified only
(D151 + D159 §5).