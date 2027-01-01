# Note contract

The lowest level: an informational issue that never escalates.

## What it is

`Note` is an `ErrorBase` stamped `Note`.

## Handling

- `Handle()` dispatches to the `IssueHandler<Note>` registered on the
  raising thread when one exists; the handler's verdict is not
  consulted — a handled note is simply reported and the raise returns.
- With no note handler registered it falls back to the general
  `IssueHandler<ErrorBase>` and resolves through that handler's verdict;
  with no handler at all it resolves as handled.
- `Escalate()` does nothing, and `Note` declares no `Ignore` of its own:
  a note never climbs the ladder and never halts anything, whatever any
  handler decides.

## Assumptions of callers

- Raising a note is always safe to do unconditionally: no path through
  it can throw or halt.
- A handler that wants to act on notes still sees them through
  `Handle`, but the raiser does not depend on the verdict.