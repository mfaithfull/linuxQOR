# Informative log contract

The normal-flow log level: things that are done — completions, opens, closes.

## What it is

`Informative` is a `Log` stamped `Level::Informative`. It is the everyday voice of the tree: normal operation reported, not exceptions. Unlike the other level classes it also offers move construction and assignment alongside copying, and its constructor accepts an explicit function context.

## Raising

- The `inform()` free functions raise an `Informative` issue through the `issue<>` path, immediately handled. The variadic form formats the message with `std::format`. Unlike `debug()`, raising is never compiled out: informative logs are raised in every build.
- The constructor forwards an explicit function context to the log base for the where slot; a null context falls back to the raising thread's current context.

## Handling

- `Handle()` dispatches to the `IssueHandler<Informative>` registered on the raising thread when one exists, otherwise to the general `IssueHandler<Log>`. The handler's verdict is not acted on — an informative log never escalates.
- With neither handler registered, the message is written to `std::cerr` marked as unhandled. This is the only log level with a direct-to-console fallback, and it is provisional: the intent is to route unhandled informative logs through `qor_reporting` instead.

## Assumptions of callers

- An informative log is a report, not a control signal: raising it never changes the program's flow.
- The console fallback writes raw text without the handler's formatting; a deployment that must not write to `std::cerr` should install a handler.