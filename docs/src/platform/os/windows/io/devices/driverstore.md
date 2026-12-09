# DriverStore

Stateless statics over the INF query and driver-store information family, and the routing targets for the
`InfInformation` value descriptor's methods.

## Contract

- No instance state; every member is static.
- **`GetInfInformation`** over `SetupGetInfInformationW`: the required size is in BYTES (not characters), and the
  returned blob is the variable-length `SP_INF_INFORMATION`. `InfStyle` and `InfCount` are read back out of the
  filled header and the whole buffer moves into the `InfInformation` descriptor, which owns it as
  `std::vector<uint8_t>` (D162 section 3).
- **The `SetupQueryInf*` members** surface as the `InfInformation` descriptor's `FileName` / `OriginalFile` /
  `Version` value methods, which route back through these statics - the design section 3
  DeviceInfo/DriverInfo precedent. The SDK `PSP_INF_INFORMATION` pointer is recovered from the buffer's front;
  an empty descriptor yields null rather than a pointer into nothing.
- `QueryInfOriginalFileInformation` fills `SP_ORIGINAL_FILE_INFO_W` in place with `cbSize` from the SDK sizeof
  and copies field-for-field into the `OriginalFileInfo` mirror, bounded by the mirror's own capacity.
- **Driver-store queries:** `GetInfDriverStoreLocation`, `GetInfPublishedName`, `GetInfFileList`. The
  `GetInfFileList` null-terminated list with a trailing extra null folds into the vector; a null directory path
  searches `%windir%\inf`.
- The alternate-platform mirror marshals field-for-field into the SDK `SP_ALTPLATFORM_INFO`; the V3-only fields
  are not carried in this build (the filequeue.cpp precedent).

## Assumptions

- Every member is host/INF-dependent and mutating or process-stateful, so each is compile-verified only -
  referenced from the build, never executed (D162 section 7, D151).
- The A/W pairs collapse to wide-only; the `.cpp` selects the `W` export.

## Related

- `types.h` - `InfInformation`, whose value methods route through these statics.
- `structures.h` - `OriginalFileInfo`, `AlternatePlatformInfo`.