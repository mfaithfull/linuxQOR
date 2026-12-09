# DeviceManager

Stateless statics over the seven remaining Setup API families: hardware profile, icon loaders, error dialogs,
the disk prompt, class install actions, the platform path override, and backup/non-interactive mode.

## Contract

- No instance state; every member is static. This is the module's mop-up class for everything without an
  owning object (design section 4.12 / section 6).
- **Hardware profile:** `GetHwProfileList` (PDWORD array with the required size in DWORDs, the active index an
  optional out) and `GetHwProfileFriendlyName`; the `Ex` variants fold as a trailing optional `machineName`.
- **Icon loaders:** `LoadClassIcon` / `LoadDeviceIcon` take out-parameters (`ref_of<Icon>::type&`, `int&`) and
  construct `Icon(PrimitiveHandle(h), /*own=*/false)` in the `.cpp` (D150/D162 section 1), because the returned
  `HICON`s are OS-owned. The `LoadDeviceIcon` sizing parameters are plain `unsigned` with the `IconSize*`
  constants available at the call site.
- **Error dialogs:** `CopyError` (folds the path-buffer retry into a `std::wstring` out), `RenameError`,
  `DeleteError`, `BackupError`. All return a `DPROMPT_*` UINT with no failure sentinel, folded to bool with the
  success predicate `== DPROMPT_SUCCESS`.
- **Disk prompt:** `PromptForDisk` folds the path-buffer retry into the `std::wstring& path` out.
- **Class install:** `InstallClass` folds the `Ex` pair as an optional interface-class GUID and borrows the
  `FileQueue` through its native-handle accessor.
- **Platform path override:** `SetPlatformPathOverride`, the process-global override the alternate-platform
  members pair with.
- **Backup / non-interactive:** `GetBackupInformation` (marshals the `BackupQueueParams` mirror as an out with
  `cbSize` from the SDK sizeof), `PrepareQueueForRestore`, `SetNonInteractiveMode`, `GetNonInteractiveMode`.

## Assumptions

- Every member is mutating, interactive or process-global, so each is compile-verified only - referenced from
  the build, never executed (D162 section 7, D151).
- Owner-window parameters take nullable `ref_of<Window>::type` (D149); the `winqor_gui` dependency is committed.
- The A/W pairs collapse to wide-only; the `.cpp` selects the `W` export.

## Related

- `filequeue.h` - borrowed by the reboot/install/backup verbs.
- `gdiobjects/icon.h` - the portable `Icon` the loaders return.
- `driverstore.h`, `oemmedia.h` - the sibling stateless families split out of the original mop-up.