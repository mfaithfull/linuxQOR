# ApiLog

Stateless statics over the process-global Setup API log: error reporting, the thread text-log token and the
`std::format` text-log writers.

## Contract

- No instance state; every member is static over process-global state.
- `OpenLog` / `CloseLog` / `LogError` mutate process-global state or write the log and are compile-verified
  only (D151).
- **Thread token:** `ThreadLogToken` / `SetThreadLogToken` carry `std::uint32_t` per D161 section 4 even though
  `SP_LOG_TOKEN` is `DWORDLONG`; the defined `LOGTOKEN_*` values are small, so the 32-bit carry is lossless for
  them. The discrepancy is recorded as a finding, not a defect.
- **`std::format` writers (D161 section 4):** `WriteTextLog` / `WriteTextLogError` are format templates whose
  bodies never name `SetupApi`. Each formats to a `std::wstring` and forwards to a non-template
  "formatted-writer hop" (`WriteTextLogFormatted` / `WriteTextLogErrorFormatted`) declared here and defined in
  the `.cpp`, where the setup.h variadic member is called with the finished string and an empty varargs tail.
  This keeps the SDK type out of the template body while preserving the portable-header rule.
- The SDK text-log writers are ANSI-only, so the formatted-writer hop narrows the wide message one char per
  `wchar_t` - a lossy boundary for non-ASCII text (D161 section 4).
- `WriteTextLogInfLine` borrows the `InfFile` handle and a field-for-field copy of the `InfLine` context (the SDK
  may mutate the context in place, so the copy keeps the borrowed line untouched).
- The `LogSeverity` macro in setupapi.h would expand the phase-2 enum, so the `.cpp` `#undef`s it before the
  bodies (the messagebox.cpp precedent).

## Assumptions

- The API log is process-global; the format string must be a compile-time constant.
- Mutating writers are compile-verified only.

## Related

- `infline.h`, `inffile.h` - borrowed by `WriteTextLogInfLine`.
- `filelog.h` - the separate process-wide file log.