# Issue handler contract

The handling side of the flyer pattern: per-thread handlers that raised
issues dispatch to.

## What it is

`IssueHandler<T>` is a flyer over an issue type `T`: a stack-scoped
object registered on the current thread under its type's GUID, found by
`new_ref` when an issue of that type is raised. `BaseIssueHandler` is
the common base of all handlers — an empty identity type carrying the
base GUID.

## Registration

- Constructing a handler pushes it into the current thread's flyer map
  under its type's GUID; destroying it pops it and restores whatever was
  registered before. Nesting unwinds: the handler current before the
  pushed one becomes current again.
- The registration is weak and thread-confined: the flyer map holds
  references, not ownership, so a handler must outlive its registration —
  which the stack discipline guarantees.

## The protocol

- `Handle(const T&)` receives the raised issue and returns whether it
  resolved it. The default implementation returns false — "not resolved"
  — so a handler that does not override `Handle` leaves the issue to
  escalate.
- `new_ref<IssueHandler<T>>` is the lookup: it returns a reference to
  the handler currently registered for `T` on the calling thread, or an
  empty reference when none is registered. It never constructs a handler;
  an empty reference means "no handler here", and the raiser decides the
  fallback.
- Each error type carries its own handler GUID — `IssueHandler<ErrorBase>`,
  `<Fatal>`, `<Serious>`, `<Continuable>`, `<Warning>` and `<Note>` — so
  a raiser can dispatch to the handler matching its exact type, or fall
  back to the `ErrorBase` handler when the specific one is absent.

## Assumptions of callers

- A handler is a stack object: its scope is its registration window.
  Keeping one registered longer requires a different mechanism.
- The GUID and `ref_of` specialisations must exist before any push or
  lookup runs; the declarations here are what make each handler type
  findable.