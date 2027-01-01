# Issue contract

The common base of every raisable issue in the tree: errors derive from
Issue, and logs derive from errors. An Issue is the payload object that
carries what happened, where it happened and when, and it defines the
handling protocol around them.

## What it is

`Issue<WhatT>` is a template over the payload type. It holds three
optional context references, all protected so a derived issue fills them
during construction:

- the payload, of type `WhatT` — the derived issue type decides what the
  payload carries; errors carry a severity-tagged message, logs carry a
  formatted message string;
- a `Where` — the code and runtime context of the raise;
- a `When` — the instant of the raise.

Each slot may be empty, and any combination of present and absent slots
is valid. The `Has*` queries report presence without throwing; the
`when()`, `where()` and `what()` accessors throw `std::logic_error` when
their slot is absent, so a caller never receives a null reference.

Issue is not a Flyer. It is never registered in the thread's flyer map
and carries no registration state. The handling side lives in the flyer
mechanism: `IssueHandler<T>` in the error module registers itself per
thread, and a derived issue's `Handle()` finds the handler for its type
by GUID and hands itself to it.

## Raising

The free function `issue<t_Issue>(...)` constructs a new issue of type
`t_Issue` from the forwarded arguments and immediately calls `Handle()`.
This is the single raise path — every error and log helper funnels
through it. The issue lives only for the raise call: when `Handle()`
returns, the reference that owned it disposes it. A handler that needs
the issue beyond the call must copy what it needs; the copy constructors
make that possible because they duplicate the present contexts rather
than share them.

## Handling protocol

- `Handle()` is pure virtual. The derived type decides how the issue is
  dispatched; the canonical implementation looks up a registered
  `IssueHandler` and resolves through it.
- `Catch()` defaults to `Handle()` — catching an issue means dispatching
  it again.
- `Resolve(bHandled)` escalates when the handler reports failure to
  resolve. The base implements the decision, so a derived type supplies
  only `Handle` and `Escalate`.
- `Escalate()` is pure virtual: the fallback when an issue is
  unresolved. Errors escalate by throwing themselves.
- `Ignore()` is a no-op: the explicit "this issue needs no action" path.

## Copying

Copy construction and assignment duplicate the present contexts: the
payload is re-created from the source payload through `new_ref<WhatT>`,
and the when and where slots through their reference-accepting
constructors. Assignment disposes of slots the source lacks, so a copy
never inherits stale context. Self-assignment is ignored.

## Invariants

- The three context slots are independent references; presence is
  always queryable via `Has*` before an accessor is called.
- An accessor throws rather than returning null; callers either test
  presence first or accept the logic error.
- Issue is polymorphic and is heap-allocated through `new_ref` by the
  raise path; it is never stack-allocated by the framework.

## Assumptions of callers

- The payload type must be constructible from a reference to itself,
  because the copy path re-creates it that way; payload types satisfy
  this by carrying a reference constructor.
- A derived issue must implement `Handle()` and `Escalate()`; the base
  supplies the protocol around them but dispatches nothing itself.
- Whether a raised issue is actually handled depends on a matching
  `IssueHandler` being registered on the raising thread. With no handler
  registered, the derived `Handle()` decides the fallback; errors throw.