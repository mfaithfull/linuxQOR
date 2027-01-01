# Error contract

The severity error family: one class per severity level and the free
functions that raise them.

## What it is

Each level of the `Severity` ladder has a class deriving from
`ErrorBase` — `Note`, `Warning`, `Continuable`, `Serious` and `Fatal` —
stamped with its own severity at construction. Each class is copyable
and assignable like its base.

The free functions `note()`, `warning()`, `continuable()`, `serious()`
and `fatal()` are the raise path: each takes a message, formats it with
`std::format` when arguments are given, and raises the matching issue
through `issue<>`, which constructs the error and immediately handles
it. The issue lives only for the raise call; a handler that needs it
beyond the call must copy what it needs.

## The escalation ladder

When an error is not resolved by a handler, escalation climbs the ladder
one level:

- a `Warning` escalates by raising a `Continuable` error;
- a `Continuable` escalates by raising a `Serious` error;
- a `Serious` escalates by throwing itself;
- a `Fatal` escalates by halting the process;
- a `Note` does not escalate.

Ignoring works in reverse: ignoring a `Serious` or `Continuable` error
raises a warning recording the decision, while ignoring a `Warning` or
`Note` is a no-op, and ignoring a `Fatal` escalates it — the most
severe level cannot be ignored.

## Assumptions of callers

- The formatted overloads treat the message as a format string; braces
  in the message are interpreted, and a message with no arguments still
  must be valid format text.
- Raising is synchronous: the free function returns only after the error
  has been handled or escalated. An escalation that throws or halts does
  not return.