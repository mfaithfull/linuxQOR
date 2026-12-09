# types

Composite, standard-library-typed value types that cannot live in `common/structures.h` because they carry
`std::wstring` / `std::vector` members or functions.

## Contract

- **`RegProperty`** - a tagged registry/device property value: a `RegPropertyType` tag plus `text`
  (`std::wstring`), `binary` (`std::vector<uint8_t>`) and `numeric` (`unsigned long`) payloads. Only the field
  selected by `type` is meaningful. `RegMultiSz` is carried as a single `text` with embedded NUL separators; the
  list structure is not preserved (a known limitation - typed accessors are an open improvement).
- **`InfClassInfo`** - the `{ClassGuid, ClassName}` pair that `SetupDiGetINFClass` yields, returned by value.
- **`FileQueueProgress`** - `std::function<bool(unsigned notification, const std::wstring& contextInfo)>`. The
  SDK file callback is bridged to this by file-local thunks in the consuming `.cpp` files; the `bool` folds to
  `FILEOP_DOIT`/`FILEOP_ABORT`.
- **`FileCompressionInfo`** - the four `SetupGetFileCompressionInfo` out-parameter groups as one value
  (`ActualSourceFileName`, `SourceFileSize`, `TargetFileSize`, `CompressionType`).
- **`InfInformation`** - a value descriptor over the variable-length `PSP_INF_INFORMATION` blob. It owns the
  blob as `std::vector<uint8_t>` and exposes `InfStyle()`, `InfCount()`, `IsNull()` and `Buffer()`. Its
  `FileName` / `OriginalFile` / `Version` value methods route back through the `DriverStore` statics defined in
  `driverstore.cpp` - the same descriptor-precedent the design uses for `DeviceInfo`/`DriverInfo`.

## Assumptions

- GUIDs are `qor::GUID` (portable, with comparison operators and `null_guid`); no SDK `GUID` crosses this
  header.
- The simple no-function structs and enums that mirror Windows types live in `common/structures.h`, and the
  flag/key constants in `common/constants.h`; this header holds only the composite types.

## Related

- `common/structures.h` - `RegPropertyType`, `DevPropKey`, the detail structs.
- `driverstore.cpp` - the `InfInformation` value-method routing targets.