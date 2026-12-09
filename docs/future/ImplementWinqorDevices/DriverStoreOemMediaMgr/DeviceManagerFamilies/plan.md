---
Type: Plan
Title: "Wrap the DeviceManager families"
Parent: ../plan.md
Level: 2
Cursor: 7
Items:
  - Title: Wrap the hardware profile families
    Status: Executed
    Content:
  - Title: Wrap the icon loaders
    Status: Executed
    Content:
  - Title: Wrap the error dialogs
    Status: Executed
    Content:
  - Title: Wrap the disk prompt
    Status: Executed
    Content:
  - Title: Wrap the class install actions
    Status: Executed
    Content:
  - Title: Wrap the platform path override
    Status: Executed
    Content:
  - Title: Wrap the backup and non-interactive members
    Status: Executed
    Content:
---

## Goal

Wrap the 31 `SetupApi` members of the seven `DeviceManager` families (hardware profile 7, icon loaders
2, error dialogs 8, disk prompt 2, class install actions 4, platform path override 2, backup and
non-interactive 6) behind the `DeviceManager` surface scaffolded by the parent's item 1, in seven
family slices, all compile-verified only (D162 §7).

## Resume

Cursor 7 - all seven items executed. Item 1 (hardware profile): `GetHwProfileList` over
`SetupDiGetHwProfileList`/`SetupDiGetHwProfileListExW` (PDWORD array, RequiredSize in DWORDs, the
currently-active index out; Ex fold per D161 §1) and `GetHwProfileFriendlyName` over
`SetupDiGetHwProfileFriendlyNameW`/`SetupDiGetHwProfileFriendlyNameExW` (wide string, RequiredSize in
characters). Item 2 (icon loaders): `LoadClassIcon` over `SetupDiLoadClassIcon` and `LoadDeviceIcon` over
`SetupDiLoadDeviceIcon` - the D162 §1 out-parameters (`ref_of<Icon>::type&`, `int&`), the device resolved by
re-enumerating the owning list's handle at the descriptor's index (the deviceinfo.cpp shape), and both
constructing `Icon(h, /*own=*/false)` via `new_ref` (D150). Item 3 (error dialogs, 8 members): the four
dialogs fold the DPROMPT_* UINT to bool with the success predicate `== DPROMPT_SUCCESS` (the raw
pass-through binding at errdialogs.cpp, D162 §2); `CopyError` runs the path-buffer retry as two raw passes
(the probe populates PathRequiredSize under ExpectedBufferLengthHandler, the filled pass reports the final
DPROMPT_* value and the path out is the filled buffer). Item 4 (disk prompt): `PromptForDisk` over
`SetupPromptForDiskW` - the D162 §2 signature, the same two-raw-pass path-buffer retry folded into the
`std::wstring&` path out and the UINT status to bool. Item 5 (class install actions): `InstallClass` over
`SetupDiInstallClassW` (the `const FileQueue&` borrow through its native-handle accessor) with the Ex pair
folded as an optional interface-class-GUID parameter per D161 §1. Item 6 (platform path override):
`SetPlatformPathOverride` over `SetupSetPlatformPathOverrideW` - the process-global override the pair moved
here from the phase-4 family per D147. Item 7 (backup and non-interactive): `GetBackupInformation` over
`SetupGetBackupInformationW` (the BackupQueueParams mirror marshalled with cbSize from the SDK sizeof, the
V2 shape in this build), `PrepareQueueForRestore` over `SetupPrepareQueueForRestoreW` (the `const
FileQueue&` borrow), and `SetNonInteractiveMode`/`GetNonInteractiveMode` over :477-478 folded to bool.
`winqor_devices` builds exit 0 with zero error lines. The plan is complete. No live tests land in this plan
(D162 §7); every stop condition was build-only.

## Context

- Parent goal (`../plan.md`): implement `winqor_devices` over all 314 `SetupApi` members per
  `docs/future/winqor_devicesDesign.md`. This plan is the parent's item 4 - the `DeviceManager` half of
  phase 7; it carries the load-bearing `winqor_gui` owner-window parameters (D149) and the D150 icon
  construction.
- Inputs (must be executed first): the parent's item 1 scaffold (`devicemanager.h` exists and builds;
  the `OriginalFileInfo`/`BackupQueueParams` mirrors are in `structures.h`).
- Member assignments (measured from `api_layer/setup/setup.h`, 7 Dec 2026): hardware profile 7
  (`:185-191` - `SetupDiGetHwProfileList`, `SetupDiGetHwProfileListExA/W`,
  `SetupDiGetHwProfileFriendlyNameA/W`, `SetupDiGetHwProfileFriendlyNameExA/W`); icon loaders 2
  (`:195-196` - `SetupDiLoadClassIcon`, `SetupDiLoadDeviceIcon`); error dialogs 8 (`:378-385` -
  `SetupCopyErrorA/W`, `SetupRenameErrorA/W`, `SetupDeleteErrorA/W`, `SetupBackupErrorA/W` - recorded
  over-cap slice, D162 §6); `SetupPromptForDisk` 2 (`:375-376`); class install actions 4 (`:157-160` -
  `SetupDiInstallClassA/W`, `SetupDiInstallClassExA/W`); platform path override 2 (`:280-281` -
  `SetupSetPlatformPathOverrideA/W`); backup and non-interactive 6 (`:473-478` -
  `SetupGetBackupInformationA/W`, `SetupPrepareQueueForRestoreA/W`, `SetupSetNonInteractiveMode`,
  `SetupGetNonInteractiveMode`). 7 + 2 + 8 + 2 + 4 + 2 + 6 = 31, every member owned exactly once
  (D147 partition; cut locked by D162 §6). The class family's reg-key trio (`:161-163`) is wrapped in
  phase 6, not here.
- A/W note: A/W pairs collapse to one wide-only method; the `.cpp` selects W (root Context). The
  machine-qualified Ex variants fold per the D161 §1 pattern (optional `machineName`, `Reserved`
  parameters dropped).
- Test policy (D151 hard constraint + D162 §7): every member here is mutating, interactive, or
  process-global - compile-verified only; `GetNonInteractiveMode` is kept compile-verified with its
  family for consistency (the root ruling stands). No new test cases; build-only stop conditions.

## Decisions

- `docs/agent/decisions/D162.md` - the slice cut (seven family slices, enumerated above), the
  icon-loader out-parameters (§1), the string-out/status-return folds (§2), the phase-7 vocabulary (§4),
  and the all-compile-verified test policy (§7).
- `docs/agent/decisions/D151.md` - read-path-only tests; hard constraint.
- `docs/agent/decisions/D147.md` - the family partition is authoritative (context).
- `docs/agent/decisions/D156.md` - the recorded-deviation mechanism the 8-member slice uses.
- `docs/agent/decisions/D149.md` - owner-window parameters are nullable `ref_of<Window>::type` (the
  `winqor_gui` link).
- `docs/agent/decisions/D150.md` - `Icon(h, /*own=*/false)` sidesteps the recorded `m_owning` defect.
- `docs/agent/decisions/D153.md` - the `IconSizeSmall`/`Large`/`Jumbo` constants at the call site.

## Wrap the hardware profile families

One pass over `devicemanager.cpp` plus one compile-verification pass (2 units; 7 SDK members):

1. `devicemanager.cpp` - `GetHwProfileList` over `SetupDiGetHwProfileList` (`:185`) + ExW (`:187`,
   optional `machineName` per the D161 §1 pattern) returning the profile list with the currently-active
   index as an out-parameter (buffer/`RequiredSize` retry); `GetHwProfileFriendlyName(profile,
   machineName*)` over `SetupDiGetHwProfileFriendlyNameW` (`:189`) + ExW (`:191`) returning the
   `std::wstring` (buffer/`RequiredSize` retry). Host-dependent -> compile-verified only (D162 §7).
2. Compile-verification pass per the D151 rule (the members referenced from the build; never executed).

Inputs verified: the parent scaffold built green (`devicemanager.h` exists). Stop condition:
`winqor_devices` builds exit 0 with zero error lines.

## Wrap the icon loaders

One pass over `devicemanager.cpp` plus one compile-verification pass (2 units; 2 SDK members):

1. `devicemanager.cpp` - `LoadClassIcon(guid, largeIcon, miniIconIndex)` over `SetupDiLoadClassIcon`
   (`:195`): the out-parameters per D162 §1 - `ref_of<Icon>::type& largeIcon`, `int& miniIconIndex`,
   `bool` return; the `.cpp` constructs `Icon(h, /*own=*/false)` (D150). `LoadDeviceIcon(list, device,
   width, height, icon)` over `SetupDiLoadDeviceIcon` (`:196`): the phase-2 `DeviceInfoList`/
   `DeviceInfo` native handles marshalled, plain `unsigned` sizes with the D153 `IconSize*` constants
   available at the call site, `Icon(h, /*own=*/false)` (D150/D162 §1). Interactive -> compile-verified
   only (D162 §7).
2. Compile-verification pass per the D151 rule (the members referenced from the build; never executed).

Inputs verified: slice 1 above built green. Stop condition: `winqor_devices` builds exit 0 with zero
error lines.

## Wrap the error dialogs

One pass over `devicemanager.cpp` plus one compile-verification pass (2 units; 8 SDK members - recorded
over-cap slice, D162 §6):

1. `devicemanager.cpp` - `CopyError` over `SetupCopyErrorW` (`:379`): nullable `Window` owner per D149,
   the path-buffer retry folding into a `std::wstring` out (the D162 §2 `PromptForDisk` shape), `bool`
   return; `RenameError` over `SetupRenameErrorW` (`:381`), `DeleteError` over `SetupDeleteErrorW`
   (`:383`), `BackupError` over `SetupBackupErrorW` (`:385`): each folding the `UINT` status to `bool`
   with the success predicate read from the SDK documentation at edit time, never from memory (D162
   §2). All interactive -> compile-verified only (D162 §7).
2. Compile-verification pass per the D151 rule (the members referenced from the build; never executed).

Inputs verified: slice 2 above built green. Stop condition: `winqor_devices` builds exit 0 with zero
error lines.

## Wrap the disk prompt

One pass over `devicemanager.cpp` plus one compile-verification pass (2 units; 2 SDK members):

1. `devicemanager.cpp` - `PromptForDisk` over `SetupPromptForDiskW` (`:376`): the D162 §2 signature -
   `static bool PromptForDisk(ref_of<Window>::type owner, title, diskName, pathToSource, fileSought,
   tagFile, promptStyle, std::wstring& path)`; the path-buffer retry folds into the out-parameter and
   the `UINT` status to `bool`. Interactive -> compile-verified only (D162 §7).
2. Compile-verification pass per the D151 rule (the members referenced from the build; never executed).

Inputs verified: slice 3 above built green. Stop condition: `winqor_devices` builds exit 0 with zero
error lines.

## Wrap the class install actions

One pass over `devicemanager.cpp` plus one compile-verification pass (2 units; 4 SDK members):

1. `devicemanager.cpp` - `InstallClass` over `SetupDiInstallClassW` (`:158`): nullable `Window` owner
   per D149, `const FileQueue&` borrow (the phase-4 native handle); the Ex pair folds as an optional
   interface-class-GUID parameter per the D161 §1 pattern (`SetupDiInstallClassExW`, `:160`, `Reserved`
   parameters dropped). Mutating -> compile-verified only (D162 §7).
2. Compile-verification pass per the D151 rule (the members referenced from the build; never executed).

Inputs verified: slice 4 above built green. Stop condition: `winqor_devices` builds exit 0 with zero
error lines.

## Wrap the platform path override

One pass over `devicemanager.cpp` plus one compile-verification pass (2 units; 2 SDK members):

1. `devicemanager.cpp` - `SetPlatformPathOverride` over `SetupSetPlatformPathOverrideW` (`:281`): the
   process-global override the FileQueue families' alternate-platform members pair with (the pair
   moved here from the phase-4 family per D147). Mutating -> compile-verified only (D162 §7).
2. Compile-verification pass per the D151 rule (the members referenced from the build; never executed).

Inputs verified: slice 5 above built green. Stop condition: `winqor_devices` builds exit 0 with zero
error lines.

## Wrap the backup and non-interactive members

One pass over `devicemanager.cpp` plus one compile-verification pass (2 units; 6 SDK members):

1. `devicemanager.cpp` - `GetBackupInformation` over `SetupGetBackupInformationW` (`:474`): the
   `BackupQueueParams` mirror (scaffold item 1) marshalled as an out-parameter; `PrepareQueueForRestore`
   over `SetupPrepareQueueForRestoreW` (`:476`, `const FileQueue&` borrow); `SetNonInteractiveMode`/
   `GetNonInteractiveMode` over `:477-478` (`bool`). Mutating/process-global -> compile-verified only
   (`GetNonInteractiveMode` kept with the family for consistency, D162 §7).
2. Compile-verification pass per the D151 rule (the members referenced from the build; never executed).

Inputs verified: slice 6 above built green. Stop condition: `winqor_devices` builds exit 0 with zero
error lines.