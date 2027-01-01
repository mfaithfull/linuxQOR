# Debug log contract

The lowest log level: raised only in debug builds, compiled out of release builds completely.

## What it is

`Debug` is a `Log` stamped `Level::Debug` — the firehose level, for everything. Its handling gives handlers a chance to see debug traffic; there is no fallback that records it anywhere when no handler is registered.

## Raising

- The `debug()` free functions raise a `Debug` issue through the `issue<>` path, immediately handled. The variadic form formats the message with `std::format` before raising.
- Both forms are compiled out entirely when `NDEBUG` is defined. In a release build the call does not format, does not construct an issue, and does nothing at all — the removal is a guarantee of the header, not a hoped-for optimisation.

## Handling

- `Handle()` dispatches to the `IssueHandler<Debug>` registered on the raising thread when one exists, otherwise to the general `IssueHandler<Log>`; with neither, the log is dropped silently. The handler's verdict is not acted on — a debug log never escalates.

## Assumptions of callers

- Code that raises `debug()` should expect nothing in a release build; anything relying on debug logs for operational behaviour silently stops working there.
- A handler installed for `IssueHandler<Debug>` sees debug traffic directly; one installed only for `IssueHandler<Log>` sees it through the fallback.