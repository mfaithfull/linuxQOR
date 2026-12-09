---
Type: Plan
Title: "Wrap the FileQueue families"
Parent: ../plan.md
Level: 2
Cursor: 4
Items:
  - Title: Wrap the file queue lifecycle
    Status: Atomic
    Content:
  - Title: Wrap the file queue copy verbs
    Status: Atomic
    Content:
  - Title: Wrap the file queue delete and rename
    Status: Atomic
    Content:
  - Title: Wrap the file queue commit, scan and callbacks
    Status: Atomic
    Content:
---

## Goal

Wrap the 33 `SetupApi` members of the file-queue families (lifecycle 7, copy 8, delete and rename 8,
commit/scan/callbacks 9 + uninstall 1) behind the `FileQueue` surface scaffolded by the parent's item 1,
in four family slices, with D151-legal live tests on the allow-listed members only (open/close/
get-count; D159 §5) and the file-local progress bridge landing with `Commit` (D159 §1).

## Resume

Cursor 4 - all four `Atomic` slices executed 9 Dec 2026 (phase 4, the `FileQueue` half). The parent's item-1
scaffold landed `filequeue.h`/`diskspace.h` and the `FileCopyParams` mirror first; this child then landed all
33 members behind `FileQueue` in `filequeue.cpp`:

- Slice 1 (lifecycle, 7): constructor/destructor over `SetupOpenFileQueue`/`SetupCloseFileQueue`, the
  `SetAlternatePlatform`/`GetFlags`/`SetFlags` bodies, and the D151-allow-listed live tests in
  `test_filequeue.cpp` (open/close cycle; `GetCount(0)` == 0 on a fresh queue). `SetAlternatePlatform` is
  compile-verified only (D159 §5).
- Slice 2 (copy, 8 - recorded over-cap, D159 §5): `QueueCopy`/`QueueCopyIndirect`/`QueueDefaultCopy`/
  `QueueCopySection` over the W members. `QueueCopyIndirect` assembles `SP_FILE_COPY_PARAMS_W` from the
  `FileCopyParams` mirror with `cbSize`/`QueueHandle` filled internally and `LayoutInf` from the optional
  `InfFile` borrow through the phase-3 native-handle accessor (D159 §3). Compile-verified.
- Slice 3 (delete and rename, 8 - recorded over-cap, D159 §5): `QueueDelete`/`QueueDeleteSection`/
  `QueueRename`/`QueueRenameSection`. Compile-verified.
- Slice 4 (commit/scan/callbacks + uninstall, 10 - the largest recorded over-cap slice, D159 §5): the
  file-local `FileQueueProgress` -> `PSP_FILE_CALLBACK_W` thunk (D159 §1, mirroring `inffile.cpp`),
  `Commit`, `CommitWithDefaultProgress` and its alternate-window overload (via
  `SetupInitDefaultQueueCallbackEx`), `Scan`, and `UninstallNewlyCopiedInfs`. `SetupDefaultQueueCallbackW` is
  exercised through `CommitWithDefaultProgress` but stays api_layer-only (D159 §4). Compile-verified.

Findings recorded:

- **`SetAlternatePlatform` marshals the V2 `SP_ALTPLATFORM_INFO`**: `USE_SP_ALTPLATFORM_INFO_V3` is not defined
  anywhere in the tree, so `PSP_ALTPLATFORM_INFO` resolves to `SP_ALTPLATFORM_INFO_V2` (SDK
  `um/SetupAPI.h:248-252`). The phase-2 `AlternatePlatformInfo` mirror is V3-shaped (carries
  `ProductType`/`SuiteMask`/`BuildNumber`), so those three fields are not carried into the SDK struct; the
  V2-compatible fields are. `SetAlternatePlatform` is compile-verified only, so the gap is inert.
- **`CommitWithDefaultProgress` casts `SetupDefaultQueueCallbackW` to `PSP_FILE_CALLBACK_W`**: the api_layer
  declares it without `CALLBACK`, so the member pointer is `reinterpret_cast` to the SDK callback type (x64
  unifies the calling convention).
- **Build/test gate**: `winqor_devices.dll` and `QORTestDevices.exe` build exit 0; the executable exits 0 with
  all 56 cases passing (the 50 carried from phases 1-3 plus phase 4's 6 new cases - the 3 FileQueue cases here
  and the 3 DiskSpaceList cases in the sibling child).

## Context

- Parent goal (`../plan.md`): implement `winqor_devices` over all 314 `SetupApi` members per
  `docs/future/winqor_devicesDesign.md`. This plan is the parent's item 2 - the `FileQueue` half of
  phase 4; it is the first consumer of `FileQueueProgress` as a commit-callback bridge and the first
  use of the `InfFile` borrow inside a queue verb.
- Inputs (must be executed first): the parent's item 1 scaffold (`filequeue.h`/`diskspace.h` exist and
  build; the `FileCopyParams` mirror is in `structures.h`).
- Member assignments (measured from `api_layer/setup/setup.h`, 7 Dec 2026): lifecycle 7 (`:276-279`,
  `:282-284` - `SetupOpenFileQueue`, `SetupCloseFileQueue`, `SetupSetFileQueueAlternatePlatformA/W`,
  `SetupGetFileQueueCount`, `SetupGetFileQueueFlags`, `SetupSetFileQueueFlags`; the family's
  `:280-281` platform-path-override pair belongs to `DeviceManager` in phase 7); copy 8 (`:288-295` -
  `SetupQueueCopyA/W`, `SetupQueueCopyIndirectA/W`, `SetupQueueDefaultCopyA/W`,
  `SetupQueueCopySectionA/W`); delete and rename 8 (`:299-306` - `SetupQueueDeleteA/W`,
  `SetupQueueDeleteSectionA/W`, `SetupQueueRenameA/W`, `SetupQueueRenameSectionA/W`);
  commit/scan/callbacks 9 (`:310-318` - `SetupCommitFileQueueA/W`, `SetupScanFileQueueA/W`,
  `SetupInitDefaultQueueCallback`, `SetupInitDefaultQueueCallbackEx`, `SetupTermDefaultQueueCallback`,
  `SetupDefaultQueueCallbackA/W`) + `SetupUninstallNewlyCopiedInfs` 1 (`:344`). 7 + 8 + 8 + 9 + 1 = 33,
  every member owned exactly once (D147 partition; cut locked by D159 §5).
- A/W note: A/W pairs collapse to one wide-only method; the `.cpp` selects W. `QueueCopyIndirect` takes
  the `FileCopyParams` mirror and assembles `SP_FILE_COPY_PARAMS_W` internally (D159 §3); `Scan` takes
  the phase-2 `FileQueueScanFlags` enum; `GetCount`/`GetFlags`/`SetFlags` take plain `unsigned`
  (D159 §2).
- Test policy (D151 hard constraint + D159 §5): live tests only for open/close/get-count on a fresh
  queue (shape assertions, no commit); `GetFlags`/`SetFlags`, `SetAlternatePlatform`, all queue verbs,
  `Commit`/`Scan`/`CommitWithDefaultProgress` and `UninstallNewlyCopiedInfs` are compile-verified and
  never executed.

## Decisions

- `docs/agent/decisions/D159.md` - the slice cut (four family slices, enumerated above), the duplicated
  file-local bridge thunk (§1), the plain-unsigned queue flags/op boundary (§2), the `FileCopyParams`
  mirror (§3), and the default-callback folding (§4).
- `docs/agent/decisions/D151.md` - read-path-only tests; mutating members compile-verified.
- `docs/agent/decisions/D147.md` - the family partition is authoritative (context).
- `docs/agent/decisions/D156.md` - the recorded-deviation mechanism the 8/8/10-member slices use.

## Wrap the file queue lifecycle

One pass over `filequeue.cpp` plus one test file and one wiring edit (4 units; 7 SDK members):

1. `filequeue.cpp` - constructor/destructor: the constructor opens via `SetupOpenFileQueue` (`:276`,
   handle captured into the `PrimitiveHandle`); the destructor closes via `SetupCloseFileQueue` (`:277`)
   unless `Detach()`ed.
2. `filequeue.cpp` - query bodies: `SetAlternatePlatform` over `SetupSetFileQueueAlternatePlatformW`
   (`:279`, the `AlternatePlatformInfo` mirror marshalled field-for-field, catalog file a nullable
   `std::wstring*`), `GetCount` (`:282`, plain `unsigned` sub-queue op, D159 §2), `GetFlags`/`SetFlags`
   (`:283-284`, plain `unsigned` masks, D159 §2); `SetAlternatePlatform` is compile-verified only
   (D159 §5).
3. `test/devices/test_filequeue.cpp` - D151-allow-listed cases: construct a `FileQueue` (open
   succeeds); `GetCount(0)` on the fresh queue is 0 (shape); the destructor closes cleanly (an
   open/close cycle without error). No commit, no verbs.
4. Edit `test/devices/CMakeLists.txt`: add `test_filequeue.cpp` to the `QORTestDevices` sources.

Inputs verified: parent item 1 built green (`filequeue.h` exists). Stop condition: `winqor_devices` and
`QORTestDevices` build exit 0 and the `QORTestDevices` executable exits 0 with all cases passing.

## Wrap the file queue copy verbs

One pass over `filequeue.cpp` plus one compile-verification pass (2 units; 8 SDK members - recorded
over-cap slice, D159 §5):

1. `filequeue.cpp` - `QueueCopy` over `SetupQueueCopyW` (`:289`, OPTIONAL string params passed as
   null), `QueueCopyIndirect` over `SetupQueueCopyIndirectW` (`:291`, assembles
   `SP_FILE_COPY_PARAMS_W` from the mirror - `cbSize` and `QueueHandle` filled internally, `LayoutInf`
   from the optional `InfFile` borrow through the phase-3 native-handle accessor, D159 §3),
   `QueueDefaultCopy` over `SetupQueueDefaultCopyW` (`:293`, `const InfFile&` borrow),
   `QueueCopySection` over `SetupQueueCopySectionW` (`:295`, `const InfFile&` + optional list-INF
   borrow). All mutating -> compile-verified only (D151).
2. Compile-verification pass per the D151 rule (the verbs referenced from the build; never executed).

Inputs verified: slice 1 above built green. Stop condition: `winqor_devices` builds exit 0 with zero
error lines.

## Wrap the file queue delete and rename

One pass over `filequeue.cpp` plus one compile-verification pass (2 units; 8 SDK members - recorded
over-cap slice, D159 §5):

1. `filequeue.cpp` - `QueueDelete` over `SetupQueueDeleteW` (`:300`), `QueueDeleteSection` over
   `SetupQueueDeleteSectionW` (`:302`, `const InfFile&` + optional list-INF borrow), `QueueRename` over
   `SetupQueueRenameW` (`:304`), `QueueRenameSection` over `SetupQueueRenameSectionW` (`:306`,
   `const InfFile&` + optional list-INF borrow). All mutating -> compile-verified only (D151).
2. Compile-verification pass per the D151 rule (the verbs referenced from the build; never executed).

Inputs verified: slice 2 above built green. Stop condition: `winqor_devices` builds exit 0 with zero
error lines.

## Wrap the file queue commit, scan and callbacks

One pass over `filequeue.cpp` plus one compile-verification pass (3 units; 10 SDK members - the largest
recorded over-cap slice, D159 §5):

1. `filequeue.cpp` - the file-local `FileQueueProgress` -> `PSP_FILE_CALLBACK_W` thunk (D159 §1,
   mirroring `inffile.cpp`'s): pins the `std::function` for the call's duration and forwards
   (notification, context info) to it; null progress passes null.
2. `filequeue.cpp` - execution bodies: `Commit` over `SetupCommitFileQueueW` (`:311`, nullable `Window`
   owner per D149, thunk + context wired); `CommitWithDefaultProgress(owner)` over
   `SetupInitDefaultQueueCallback`/`SetupTermDefaultQueueCallback` (`:314`, `:316` - init context,
   commit, term) and the overload `CommitWithDefaultProgress(owner, alternateProgressWindow)` via
   `SetupInitDefaultQueueCallbackEx` (`:315`, D159 §4); `Scan` over `SetupScanFileQueueW` (`:313`,
   `FileQueueScanFlags`, nullable `Window`, thunk, result out-param); `UninstallNewlyCopiedInfs`
   (`:344`). `SetupDefaultQueueCallbackA/W` (`:317-318`) stay api_layer-only - not re-exposed (D159
   §4). All mutating/interactive -> compile-verified only (D151).
3. Compile-verification pass per the D151 rule (the verbs referenced from the build; never executed).

Inputs verified: slice 3 above built green. Stop condition: `winqor_devices` builds exit 0 with zero
error lines.