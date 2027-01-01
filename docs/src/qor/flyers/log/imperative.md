# Imperative log contract

The top log level: events that start or stop the program, including fatal conditions.

## What it is

`Imperative` is a `Log` stamped `Level::Imperative`, the most severe level of the ladder. It marks imperative events — the program starting and stopping — and fatal conditions reported at log level. Because it tops the ladder, no minimum-level filter excludes it: a handler configured to any level still sees imperative logs.

## Raising

- The `imperative()` free functions raise an `Imperative` issue through the `issue<>` path, immediately handled. The variadic form formats the message with `std::format`. Raising happens in every build.

## Handling

- `Handle()` dispatches to the `IssueHandler<Imperative>` registered on the raising thread when one exists, otherwise to the general `IssueHandler<Log>`; with neither, the log is dropped silently. The handler's verdict is not acted on — an imperative log never escalates.

## Assumptions of callers

- An imperative log does not end the process; the level describes the gravity of the event, not the handler's power. A condition that must halt the program is raised as a fatal error, which terminates; an imperative log only records that the program is starting or stopping.