# FileQueue

Move-only RAII over the native `HSPFILEQ`: a file-operation queue that is built up with copy/delete/rename
verbs and then committed or scanned.

## Contract

- Owns an `HSPFILEQ` held as `PrimitiveHandle`. The constructor opens via `SetupOpenFileQueue`; the destructor
  closes via `SetupCloseFileQueue` unless `Detach()`ed. Move-only; copy deleted. Detach-then-close ordering
  mirrors `RegKey` so a raising close cannot leave a non-null handle behind.
- **Lifecycle:** `SetAlternatePlatform` (marshals the `AlternatePlatformInfo` mirror field-for-field into the
  SDK `SP_ALTPLATFORM_INFO`; the V3-only fields are not carried in this build), `GetCount`, `GetFlags`,
  `SetFlags`.
- **Copy verbs:** `QueueCopy`, `QueueCopyIndirect` (assembles `SP_FILE_COPY_PARAMS_W` from the `FileCopyParams`
  mirror, filling `cbSize`/`QueueHandle` internally and resolving `LayoutInf` from the optional `InfFile`
  borrow), `QueueDefaultCopy`, `QueueCopySection`.
- **Delete/rename verbs:** `QueueDelete`, `QueueDeleteSection`, `QueueRename`, `QueueRenameSection`.
- **Execution:** `Commit` / `CommitWithDefaultProgress` (the default-callback Init/Ex/Term path folds into the
  two overloads) / `Scan`, all bridging the `FileQueueProgress` through a file-local `FileProgressThunk` and
  taking the owner window as a nullable `ref_of<Window>::type`. `UninstallNewlyCopiedInfs` is the queue-scoped
  uninstall.
- `nativeHandle()` exposes the raw handle for the `DeviceManager` borrow (`PromptReboot`, `InstallClass`,
  `GetBackupInformation`, `PrepareQueueForRestore`).

## Assumptions

- Mutating verbs are compile-verified rather than executed where D151 forbids running them on the host.
- The queue flags and the sub-queue op stay plain `unsigned` (D159 section 2); the file callback is bridged
  internally (D159 section 1).
- `SetupDefaultQueueCallbackW` is exercised through the default-progress path but stays api_layer-only.

## Related

- `inffile.h` - borrowed by the section copy/delete/rename verbs.
- `types.h` - `FileQueueProgress`, `FileCopyParams` (in `structures.h`).
- `devicemanager.h` - borrows the queue for the reboot prompt and backup/restore.