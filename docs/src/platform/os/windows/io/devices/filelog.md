# FileLog

Singleton over the native `HSPFILELOG`: the process-wide Setup API file log.

## Contract

- A singleton via `SingletonInstancer`; `TheFileLog()` hands out the one instance and self-initializes on first
  use. The instance is never destructed by the caller.
- **Hybrid initialization (D160 section 1):** a static `Initialize(path, flags)` called before the first
  `TheFileLog()` fixes the log path and flags; otherwise the constructor self-initializes once with a default
  `qor_setupapi.log` under `std::filesystem::temp_directory_path()` and flags 0. `Shutdown()` terminates the log
  over `SetupTerminateFileLog` and clears the handle so a terminated handle is never reused. Shutdown is
  terminal - later writes/queries return false/empty and `TheFileLog()` does not re-open.
- **Instance operations** over the held handle: `WriteLog` (the SDK `SetupLogFile` verb; optional section,
  tagfile, description and other-info map empty to null), `RemoveEntry`, `Query` (two-pass required-size read).
  The writers write and `Query` needs an entry the D151 rule cannot create, so all are compile-verified only.
- The `FileLogFlags` mirror reproduces the SDK's own duplicate value: `SPFILELOG_SYSTEMLOG` and
  `SPFILELOG_OEMFILE` are both `0x01` in setupapi.h, so `FileLogSystemLog` and `FileLogOemFile` share a value.
  This is faithful to the SDK, not a defect.

## Assumptions

- Single log file per process; the singleton owns the handle for the process lifetime.
- The A/W pairs collapse to wide-only; the `.cpp` selects the `W` export.

## Related

- `structures.h` - `FileLogFlags`, `FileLogInfo`.
- `apilog.h` - the process-global API log, a separate facility.