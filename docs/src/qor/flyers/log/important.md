# Important log contract

The off-happy-path log level: unexpected events, missing resources, failures.

## What it is

`Important` is a `Log` stamped `Level::Important`. It marks things that are unexpected or off the happy path — missing resources, exceptions caught, failures — without claiming they change the outcome. It sits between the everyday `Informative` level and the flow-changing `Impactful` level.

## Raising

- The `important()` free functions raise an `Important` issue through the `issue<>` path, immediately handled. The variadic form formats the message with `std::format`. Raising happens in every build.

## Handling

- `Handle()` dispatches to the `IssueHandler<Important>` registered on the raising thread when one exists, otherwise to the general `IssueHandler<Log>`; with neither, the log is dropped silently. The handler's verdict is not acted on — an important log never escalates.

## Assumptions of callers

- An important log records that something went wrong without acting on it: raising it never throws, never halts, and never changes control flow. Code that must act on a failure raises an error instead.
- With no handler registered the log vanishes; callers that need failures to be visible must install a handler.