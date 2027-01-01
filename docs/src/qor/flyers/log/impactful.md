# Impactful log contract

The flow-changing log level: events that alter control flow and functional outcomes.

## What it is

`Impactful` is a `Log` stamped `Level::Impactful` — serious errors and anything that will change the flow of control and functional outcomes. It is the level just below `Imperative`, and the highest level that describes an event rather than the program's own start or stop.

## Raising

- The `impact()` free functions raise an `Impactful` issue through the `issue<>` path, immediately handled. The variadic form formats the message with `std::format`. Raising happens in every build.

## Handling

- `Handle()` dispatches to the `IssueHandler<Impactful>` registered on the raising thread when one exists, otherwise to the general `IssueHandler<Log>`; with neither, the log is dropped silently. The handler's verdict is not acted on — an impactful log never escalates.

## Assumptions of callers

- An impactful log is still only a report: raising it does not throw, halt or otherwise change the program's flow, whatever the level name suggests. A condition that must change outcomes or stop the program is raised as an error, not logged.
- The level describes gravity, not consequence: what happens after an impactful log is raised is the caller's decision, made in ordinary code.