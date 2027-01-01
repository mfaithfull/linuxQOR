# Fatal contract

The most severe error level: raising it ends the process.

## What it is

`Fatal` is an `ErrorBase` stamped `Fatal_Error`. Its handling gives
handlers a chance to see the error, but its fallback is termination —
there is no resolution path out of a fatal error.

## Handling

- `Handle()` dispatches to the `IssueHandler<Fatal>` registered on the
  raising thread when one exists, otherwise to the general
  `IssueHandler<ErrorBase>`; in both cases the issue is resolved as
  unresolved, so the handler's verdict is deliberately disregarded and
  escalation always follows. Handlers can observe and react to a fatal
  error but can never prevent the halt.
- `Escalate()` pauses briefly before halting, so other threads that may
  still be logging can catch up or clean up, then terminates the process.
- `Ignore()` escalates: the most severe level cannot be ignored.

## Assumptions of callers

- Code that raises `fatal()` should expect the process to end; anything
  the raiser wanted to finish will not run after the raise.
- Handlers that need to act on a fatal error — flush, report, shut down
  cleanly — do their work in `Handle()`, knowing the halt follows
  regardless of the verdict returned.