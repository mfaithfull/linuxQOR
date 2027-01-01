# Serious contract

A severe error: resolvable by a handler, otherwise thrown.

## What it is

`Serious` is an `ErrorBase` stamped `Serious_Error`.

## Handling

- `Handle()` dispatches to the `IssueHandler<Serious>` registered on the
  raising thread when one exists, otherwise to the general
  `IssueHandler<ErrorBase>`, and resolves through the handler's verdict;
  with no handler registered at all the issue is resolved as unresolved.
- `Escalate()` throws the error itself, so an unresolved serious error
  travels as an exception through the raiser's stack.
- `Ignore()` does not let the error pass silently: it raises a warning
  recording that a serious issue was ignored, carrying the error's
  message, so the decision is itself reported.

## Assumptions of callers

- A handler that resolves a serious error returns true from `Handle`;
  the raiser then continues past the raise.
- Ignoring a serious error produces a further raise — a warning — on the
  ignoring thread; ignoring is not free of side effects.