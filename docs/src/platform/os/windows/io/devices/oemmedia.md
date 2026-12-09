# OemMedia

Stateless statics over the OEM INF, cabinet, reboot, compression and decompress families.

## Contract

- No instance state; every member is static.
- **`CopyOEMInf`** folds the `DestinationInfFileName` caller buffer into a `std::wstring` return (the copied-INF
  path) and the component out into an optional `std::wstring*` (D162 section 2). The required size of the copied
  path is in characters; the component pointer is a caller-freed wide string, read from the filled buffer on
  success.
- **`UninstallOEMInf`** passes the reserved parameter null.
- **`IterateCabinet`** bridges the `FileQueueProgress` through a file-local `FileProgressThunk`; null/absent
  progress passes a null `MsgHandler` (D162 section 5 / D159 section 1).
- **`PromptReboot`** borrows the phase-4 `FileQueue` through its native-handle accessor, takes the nullable
  `Window` owner, and folds the `INT` status to bool with the success predicate `!= -1` (the api_layer's
  `TCheckFailureValue<INT,-1>` check excludes the -1 failure sentinel).
- **`GetFileCompressionInfo`** fills one `FileCompressionInfo`: the Ex caller-buffer form is the primary path
  (required buffer length in characters including the null terminator), and the non-Ex `PWSTR*` out folds into
  `ActualSourceFileName` with its `NO_ERROR` success predicate (D162 sections 2 and 4).
- **`DecompressOrCopyFile`** folds the `DWORD` status to bool with the `NO_ERROR` success predicate.
- The queue-scoped `SetupUninstallNewlyCopiedInfs` stays with `FileQueue` per D147.

## Assumptions

- All thirteen members are mutating/interactive, so each is compile-verified only - referenced from the build,
  never executed (D162 section 7, D151).
- The A/W pairs collapse to wide-only; the `.cpp` selects the `W` export.

## Related

- `filequeue.h` - borrowed by `PromptReboot`.
- `types.h` - `FileCompressionInfo`, `FileQueueProgress`.