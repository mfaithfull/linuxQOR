# Continuable contract

A recoverable error: the level the ladder climbs to from a warning.

## What it is

`Continuable` is an `ErrorBase` stamped `Continuable_Error`. It is the
level at which an error is expected to be handled and execution
continued — and the level `CLibResult` reports C failures at.

## Handling

- `Handle()` dispatches to the `IssueHandler<Continuable>` registered on
  the raising thread when one exists, otherwise to the general
  `IssueHandler<ErrorBase>`, resolving through the handler's verdict;
  with no handler registered at all the issue is resolved as unresolved.
- `Escalate()` raises a `Serious` error carrying the original message:
  an unresolved continuable error climbs one level of the ladder.
- `Ignore()` raises a warning recording that a continuable error was
  ignored, carrying the error's message, so the decision is itself
  reported.

## Assumptions of callers

- A handler that resolves a continuable error returns true; the raiser
  continues.
- The escalation raise runs through the same handling mechanism: an
  unresolved escalation throws from the escalate path, so escalation is
  not guaranteed to be survivable.