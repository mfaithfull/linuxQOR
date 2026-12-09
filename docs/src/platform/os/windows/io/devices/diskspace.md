# DiskSpaceList

Move-only RAII over the native `HDSKSPC`: disk-space accounting for a file-queue install.

## Contract

- Owns an `HDSKSPC` held as `PrimitiveHandle`. The constructor creates via `SetupCreateDiskSpaceListW` with the
  `DiskSpaceListFlags`; `Duplicate` folds `SetupDuplicateDiskSpaceListW`; the destructor destroys via
  `SetupDestroyDiskSpaceList` unless `Detach()`ed. Move-only; copy deleted. Detach-then-close ordering mirrors
  `RegKey`.
- **Queries:** `QueryDrives` (two-pass required-size read folded into a `std::vector<std::wstring>`; on a fresh
  list the required size is 0 and the result is empty) and `QuerySpaceRequired` (host-dependent).
- **Adjust/add/remove:** `Adjust`, `Add`, `AddSection`, `AddInstallSection` and the matching `Remove` triple.
  The INF borrows are `const InfFile&` resolved through the phase-3 native-handle accessor.
- The add/remove operation stays a plain `unsigned`: `DiskSpaceOperation` is a `Reserved = 0` placeholder in
  this build (D152 section 3), so the enum is not used at the boundary.
- `nativeHandle()` exposes the raw handle for cross-translation-unit use.

## Assumptions

- Mutating verbs are compile-verified rather than executed where D151 forbids running them on the host.
- The A/W pairs collapse to wide-only; the `.cpp` selects the `W` export.

## Related

- `inffile.h` - borrowed by the section add/remove verbs.
- `structures.h` - `DiskSpaceListFlags`, `DiskSpaceOperation`.