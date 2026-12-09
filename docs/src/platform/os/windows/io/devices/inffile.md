# InfFile

Move-only RAII over the native `HINF`, and the home for INF parsing, line search, section enumeration and the
INF-driven installs and source-resolution queries.

## Contract

- Owns an `HINF` held as `PrimitiveHandle`. Opened via `Open` / `OpenMaster` / the constructor, appended via
  `Append`; the destructor closes via `SetupCloseInfFile` unless `Detach()`ed. Move-only; copy deleted.
- **Line search**: `FindFirstLine` and `GetLineByIndex` return an `InfLine` by value, null on failure (`InfLine::IsNull`);
  `FindNextLine` and `FindNextMatchLine` advance an `InfLine` in place and return bool. The native `INFCONTEXT` is
  copied field by field into the `InfLine`; the SDK mutates contexts in place, so the copy keeps the borrowed line
  untouched.
- **Field reads** operate on an `InfLine`: `FieldCount` returns a count, `GetStringField` / `GetMultiSzField` /
  `GetBinaryField` return `std::wstring` / `std::vector` by value (empty on failure), and `GetIntField` keeps
  `bool` + out-parameter because 0 is a legitimate field value with no sentinel. Wide-string and multi-string reads
  use the two-pass probe-then-allocate pattern; the multi-string walk stops at the first NUL within the allocated
  region, so an ambiguous required-size unit cannot overrun.
- **Section and actual-section resolution**: `EnumSections` returns `std::vector<std::wstring>` by value, and
  `GetActualModelsSection` and `GetActualSectionToInstall(Ex)` return `std::wstring` by value (empty on failure).
  All fold the A/W pairs to wide-only; `VerifyInfFile` returns bool.
- **Install surface** (`InstallFromInfSection`, `InstallFilesFromInfSection`, `InstallServicesFromInfSection(Ex)`,
  `InstallFile(Ex)`) bridges the `FileQueueProgress` callback through a file-local `FileProgressThunk` and takes
  the owner window as a nullable `ref_of<Window>::type`. `InstallFilesFromInfSection` takes the file queue as a
  `const FileQueue&` borrow resolved through the queue's own native-handle accessor; `FileQueue` is
  forward-declared in this header and `filequeue.h` is included in the `.cpp`, so no raw handle crosses the
  public boundary.
- **Source-resolution queries** are D151-legal reads: `GetSourceFileLocation` returns the path as `std::wstring`
  and takes an optional `unsigned long* sourceId` out-pointer (null by default), `GetTargetPath` and `GetSourceInfo`
  return `std::wstring` by value (empty on failure), and `GetSourceFileSize` keeps `bool` + out-parameter because 0
  is a legitimate size. The `SetDirectoryId(Ex)` family is compile-verified only. The optional `InfContext`
  parameter passes null on every query.
- `nativeHandle()` exposes the raw handle for cross-translation-unit use (the queue and disk-space borrows).

## Assumptions

- Mutating installs and the `SetDirectoryId` family are compile-verified rather than executed where D151 forbids
  running them on the host.
- The A/W pairs collapse to wide-only; the `.cpp` selects the `W` export, and the `WideSetupParam` helper hands
  wide bytes to the AW-bound `PCSTR`-declared members under `qor_pp_unicode`.

## Related

- `infline.h` - the line value type.
- `filequeue.h`, `diskspace.h` - borrowed by the section installs (`FileQueue` is forward-declared in this
  header; the include lives in the `.cpp`).
- `apilog.h` - borrows the handle and a line context for `WriteTextLogInfLine`.