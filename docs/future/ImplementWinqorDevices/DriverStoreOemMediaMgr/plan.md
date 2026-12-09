---
Type: Plan
Title: "Implement DriverStore, OemMedia and DeviceManager"
Parent: ../plan.md
Level: 1
Cursor: 4
Items:
  - Title: Scaffold DriverStore, OemMedia and DeviceManager
    Status: Executed
  - Title: Wrap DriverStore
    Status: Executed
    Content:
  - Title: Wrap OemMedia
    Status: Executed
    Content:
  - Title: Wrap DeviceManager
    Status: Executed
    Content: ./DeviceManagerFamilies/plan.md
---

## Goal

Wrap the 58 `SetupApi` members of the driver-store, OEM-media, and device-manager families behind the
three stateless statics `DriverStore`, `OemMedia` and `DeviceManager`, per design §4.12 and the D147
partition, with every member compile-verified only (D162 §7 - all are mutating, interactive, or
process-global).

## Resume

Cursor 4 - all four items executed. Item 3 (Wrap OemMedia) landed the six wide-only verbs over the 13
`:340-343`/`:345-347`/`:349-354` members: `CopyOEMInf` (the `DestinationInfFileName` caller buffer folded
into a `std::wstring` return, the component out into the optional `std::wstring*`, D162 §2),
`UninstallOEMInf`, `IterateCabinet` (the `FileQueueProgress` bridge through the duplicated file-local thunk,
null progress passes null - D162 §5 / D159 §1), `PromptReboot` (the `const FileQueue&` borrow, nullable
`Window` owner, the `INT` status folded to `bool` with the success predicate `!= -1` - the api_layer's
`TCheckFailureValue<INT,-1>` binding excludes exactly that sentinel), and
`GetFileCompressionInfo`/`DecompressOrCopyFile` (the Ex caller-buffer form the primary path, the non-Ex
`PWSTR*` out folded into `ActualSourceFileName`, the `DWORD` status `== NO_ERROR`). Item 4 (Wrap
DeviceManager) executed through its terminal child `./DeviceManagerFamilies/plan.md` (cursor 7 there): all
seven `Atomic` family slices landed - hardware profile 7, icon loaders 2 (the `Icon(h, /*own=*/false)`
loaders, D150/D162 §1), error dialogs 8 (DPROMPT_SUCCESS predicate, D162 §2), disk prompt 2 (the two-raw-pass
path-buffer retry), class install actions 4 (the Ex fold, D161 §1), platform path override 2, backup and
non-interactive 6 (the `BackupQueueParams` mirror marshalled with cbSize from the SDK sizeof, the V2 shape).
`winqor_devices` builds exit 0 with zero error lines after every slice. The plan is complete.

## Context

- Parent goal (`../plan.md`): implement `winqor_devices` over all 314 `SetupApi` members per
  `docs/future/winqor_devicesDesign.md`. This plan is the parent's item 7 - phase 7, the final phase:
  three stateless statics (D147) and the first load-bearing use of the `winqor_gui` link (the
  owner-window parameters, D149 - the link itself landed with the phase-3 scaffold).
- Inputs (must be executed first): the sibling children `../../ApiRegistryAndRegKey/plan.md` and
  `../../VocabAndDeviceInfoList/plan.md` (the target, the harness, the vocabulary),
  `../../InfFileAndInfLine/plan.md` and `../../QueueAndDiskSpaceList/plan.md` (`FileQueue` landed -
  the queue-borrowing members here take `const FileQueue&`), and phases 5-6 (cursor order; nothing
  here consumes them).
- Member assignments (measured from `api_layer/setup/setup.h`, 7 Dec 2026): `DriverStore` - INF query
  and driver store 14 (`:241-254`); `OemMedia` - OEM INF/cabinet/reboot 7 (`:340-343`, `:345-347` -
  the queue-scoped `SetupUninstallNewlyCopiedInfs` `:344` stays in phase 4 per D147) + compression and
  decompress 6 (`:349-354`); `DeviceManager` - hardware profile 7 (`:185-191`), icon loaders 2
  (`:195-196`), error dialogs 8 (`:378-385`), `SetupPromptForDisk` 2 (`:375-376`), class install
  actions 4 (`:157-160`), platform path override 2 (`:280-281` - `SetupSetPlatformPathOverrideA/W`),
  backup and non-interactive 6 (`:473-478`). 14 + 13 + 31 = 58, every member owned exactly once (D147
  partition; cut locked by D162 §6).
- Design §3/§4.12 maps `DriverStore`: `GetInfInformation` returning the `InfInformation` value
  descriptor (D162 §3 - the variable-length `PSP_INF_INFORMATION` blob is owned as
  `std::vector<uint8_t>`, with `FileName`/`OriginalFile`/`Version` value methods routing back through
  `DriverStore` statics - the `DeviceInfo`/`DriverInfo` precedent), plus the driver-store location,
  published name, and INF file list queries. `OemMedia`: `CopyOEMInf` (wstring return + optional
  component out, D162 §2), `UninstallOEMInf`, `IterateCabinet` (the `FileQueueProgress` bridge through
  a duplicated file-local thunk in `oemmedia.cpp`, D162 §5 / D159 §1), `PromptReboot`, and the
  compression-info/decompress members (`FileCompressionInfo` value, D162 §4). `DeviceManager`: the
  seven family slices of the Level-2 child (hardware profile, icon loaders, error dialogs,
  PromptForDisk, class install actions, platform path override, backup/non-interactive).
- Owner-window parameters take nullable `ref_of<Window>::type` (D149). A/W note: A/W pairs collapse to
  one wide-only method; the `.cpp` selects W (root Context). The machine-qualified Ex variants fold
  per the D161 §1 pattern (optional `machineName`, `Reserved` parameters dropped).
- Test policy (D151 hard constraint + D162 §7): every member of this phase is compile-verified only -
  all 58 are mutating, interactive, or process-global (`GetNonInteractiveMode` included, kept with its
  family for consistency). No new test cases land; every slice's stop condition is build-only.

## Decisions

- `docs/agent/decisions/D162.md` - the seven phase-7 decisions: the icon-loader out-parameters (§1),
  the string-out/status-return folds (§2), the `InfInformation` value descriptor (§3), the phase-7
  vocabulary (§4), the `IterateCabinet` bridge thunk (§5), the 4-item cut with the recorded over-cap
  slices (§6), and the all-compile-verified test policy (§7).
- `docs/agent/decisions/D151.md` - read-path-only tests; hard constraint.
- `docs/agent/decisions/D147.md` - the family partition is authoritative (context).
- `docs/agent/decisions/D156.md` - the recorded-deviation mechanism the 14- and 13-member slices use.
- `docs/agent/decisions/D149.md` - owner-window parameters are nullable `ref_of<Window>::type`.
- `docs/agent/decisions/D150.md` - the icon loaders build `Icon(h, /*own=*/false)` (D162 §1).
- `docs/agent/decisions/D159.md` - the duplicated file-local bridge thunk precedent (§1) D162 §5 copies.

## Scaffold DriverStore, OemMedia and DeviceManager

One pass creating six files, two shared-tree edits, and two wiring edits (10 units):

1. Edit `src/platform/os/windows/common/structures.h`: add the `OriginalFileInfo` mirror of
   `SP_ORIGINAL_FILE_INFO_W` and the `BackupQueueParams` mirror of `SP_BACKUP_QUEUE_PARAMS_W` (field
   sets copied from SDK 10.0.26100.0 at edit time, never from memory; field types per the D157
   mapping). Landed here with the first consumer (D162 §4; D159 §3 / D157 precedent).
2. Edit `io/devices/types.h`: add `InfInformation` (owns the blob as `std::vector<uint8_t>`;
   `FileName(index)`, `OriginalFile(index, altPlatform*)`, `Version(index, key)` value methods routing
   back through `DriverStore` statics - the design §3 value-descriptor precedent, D162 §3) and
   `FileCompressionInfo { std::wstring ActualSourceFileName; unsigned long SourceFileSize; unsigned
   long TargetFileSize; unsigned long CompressionType; }` (D162 §4).
3. `io/devices/driverstore.h` - `DriverStore`: static class; the full design §4.12 surface declared
   (`GetInfInformation` -> `InfInformation`, the four `SetupQueryInf*` value methods, the driver-store
   location/published name/INF file list queries). No system or `winqor_api*` include. License header +
   `// doc:` line.
4. `io/devices/oemmedia.h` - `OemMedia`: static class; `CopyOEMInf`, `UninstallOEMInf`,
   `IterateCabinet`, `PromptReboot`, the compression-info pair, `DecompressOrCopyFile`. License header
   + `// doc:` line.
5. `io/devices/devicemanager.h` - `DeviceManager`: static class; the seven family slices' surface
   declared (hardware profile, the two icon loaders per D162 §1, the four error dialogs,
   `PromptForDisk`, the class install actions, the platform path override, backup/non-interactive).
   Owner-window parameters nullable `ref_of<Window>::type` (D149). License header + `// doc:` line.
6. `io/devices/driverstore.cpp` + `io/devices/oemmedia.cpp` + `io/devices/devicemanager.cpp` -
   skeletons (includes and module-internal helpers only; the member bodies land in the slices). License
   header + `// doc:` line.
7. Edit `io/devices/CMakeLists.txt`: add the three `.cpp` files to the sources (no new link - the
   `winqor_gui` dependency landed with the phase-3 scaffold, D162 §6).
8. Edit `io/devices/purpose.md`: file-table rows for the six new files.

Inputs verified: sibling children executed (`winqor_devices` target, `test/devices` harness,
`FileQueue`, the vocabulary exist); the two SDK struct field sets copied from SDK 10.0.26100.0 at edit
time. Stop condition: building target `winqor_devices` exits 0 with zero error lines; a grep of
`driverstore.h` + `oemmedia.h` + `devicemanager.h` for `#include` prints only
`winqor_common`/`winqor_gui`/module-internal headers (no system, no `winqor_api*` header).

## Wrap DriverStore

One pass over `driverstore.cpp` plus one compile-verification pass (2 units; 14 SDK members `:241-254`
- recorded over-cap slice per D156 §2 / D162 §6: one cohesive `setup.h` family block, one file pass):

1. `driverstore.cpp` - `GetInfInformation(infSpec, searchControl)` over `SetupGetInfInformationW`
   (`:242`): the buffer/`RequiredSize` retry, the blob owned by the `InfInformation` value descriptor
   (D162 §3). The four `SetupQueryInf*` members as the descriptor's value methods: `FileName(index)`
   over `SetupQueryInfFileInformationW` (`:244`), `OriginalFile(index, altPlatform*)` over
   `SetupQueryInfOriginalFileInformationW` (`:246`, the `OriginalFileInfo` mirror marshalled),
   `Version(index, key)` over `SetupQueryInfVersionInformationW` (`:248`) - each routing back through
   `DriverStore` statics. `GetInfDriverStoreLocation` over `SetupGetInfDriverStoreLocationW` (`:250`,
   nullable alternate-platform/locale), `GetInfPublishedName` over `SetupGetInfPublishedNameW`
   (`:252`), `GetInfFileList` over `SetupGetInfFileListW` (`:254`) - string returns via the
   buffer/`RequiredSize` retry. All host/INF-dependent -> compile-verified only (D162 §7).
2. Compile-verification pass per the D151 rule (the members referenced from the build; never executed).

Inputs verified: the scaffold item above built green (`driverstore.h` exists). Stop condition:
`winqor_devices` builds exit 0 with zero error lines.

## Wrap OemMedia

One pass over `oemmedia.cpp` plus one compile-verification pass (2 units; 13 SDK members `:340-343`,
`:345-347`, `:349-354` - recorded over-cap slice per D156 §2 / D162 §6):

1. `oemmedia.cpp` - `CopyOEMInf` over `SetupCopyOEMInfW` (`:341`): the destination-INF caller buffer
   folds into a `std::wstring` return (the copied-INF path) and the component out into an optional
   `std::wstring*` (D162 §2); `UninstallOEMInf` over `SetupUninstallOEMInfW` (`:343`); `IterateCabinet`
   over `SetupIterateCabinetW` (`:346`) taking the `FileQueueProgress` bridge through the duplicated
   file-local thunk in `oemmedia.cpp` (D162 §5 / D159 §1 - null progress passes null); `PromptReboot`
   over `SetupPromptReboot` (`:347`, `const FileQueue&` borrow, nullable `Window` owner per D149, the
   `INT` status folding to `bool` with the success predicate read from the SDK documentation at edit
   time, D162 §2); `GetFileCompressionInfo` over both forms - the non-Ex `PWSTR*` out folding to a
   `std::wstring` out and the Ex forms (caller buffer) the primary path, both landing with the A/W
   collapse each and filling one `FileCompressionInfo` (D162 §2/§4); `DecompressOrCopyFile` over
   `SetupDecompressOrCopyFileW` (`:354`, the `DWORD` status folding to `bool`, predicate read from the
   SDK documentation at edit time). All mutating/interactive -> compile-verified only (D162 §7).
2. Compile-verification pass per the D151 rule (the members referenced from the build; never executed).

Inputs verified: the DriverStore slice above built green (`oemmedia.h` exists). Stop condition:
`winqor_devices` builds exit 0 with zero error lines.

## Wrap DeviceManager

Child: `./DeviceManagerFamilies/plan.md` (Level 2, terminal - seven `Atomic` family slices over 31
members: hardware profile 7, icon loaders 2, error dialogs 8 (recorded over-cap), `SetupPromptForDisk`
2, class install actions 4, platform path override 2, backup and non-interactive 6). Every slice is
compile-verified only (D162 §7); slice 2 builds the `Icon(h, /*own=*/false)` loaders (D150/D162 §1) and
slices 3-5 carry the load-bearing `winqor_gui` owner-window parameters (D149).