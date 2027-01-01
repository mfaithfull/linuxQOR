# Warning contract

The low end of the error ladder: reported, climbable, never fatal.

## What it is

`Warning` is an `ErrorBase` stamped `Warning`.

## Handling

- `Handle()` dispatches to the `IssueHandler<Warning>` registered on the
  raising thread when one exists, otherwise to the general
  `IssueHandler<ErrorBase>`, resolving through the handler's verdict;
  with no handler registered at all the issue is resolved as unresolved.
- `Escalate()` raises a `Continuable` error carrying the original
  message: an unresolved warning climbs one level of the ladder.
- `Warning` declares no `Ignore` of its own; ignoring a warning is the
  issue base's no-op.

## Assumptions of callers

- An unresolved warning does not end anything by itself — it climbs the
  ladder — so warnings are safe to raise in code paths that must keep
  running.
- A handler that resolves a warning returns true; the raiser continues.