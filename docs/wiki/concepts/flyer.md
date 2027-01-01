---
Type: WikiPage
PageType: concept
Title: "flyer"
Status: current
LastVerified: 2027-01-01
Claims: 9
Summary: "The flyer pattern: a per-thread object stacked on the function call stack, registered under its type's GUID in the thread's flyer map and found by weak lookup on the raise path - the mechanism interception, error, log and locale flyers share; the top of the stack is always current and unwinds with the stack itself."
Anchors:
  - { kind: in-tree, path: src/qor/flyers/interception/flyer.h, symbol: Flyer, verified: 2027-01-01 }
  - { kind: in-tree, path: src/qor/essentials/current/detail/flyermap.h, symbol: FlyerMap, verified: 2027-01-01 }
  - { kind: in-tree, path: src/qor/memory/injection/typeidentity.h, symbol: guid_of, verified: 2027-01-01 }
  - { kind: in-tree, path: src/qor/memory/factory/internalfactory.h, symbol: factoryFunctor, verified: 2027-01-01 }
  - { kind: in-tree, path: src/qor/memory/reference/flyerref.h, symbol: FlyerRef, verified: 2027-01-01 }
  - { kind: in-tree, path: src/qor/flyers/error/handler.h, symbol: IssueHandler, verified: 2027-01-01 }
  - { kind: in-tree, path: src/qor/flyers/error/errorbase.cpp, symbol: ErrorBase, verified: 2027-01-01 }
  - { kind: in-tree, path: docs/flyer.md, verified: 2027-01-01 }
Judges:
  - cmake --build cmakebuild --target qor_interception --parallel 8
  - cmake --build cmakebuild --target qor_error --parallel 8
  - cmake --build cmakebuild --target qor_log --parallel 8
  - cmake --build cmakebuild --target qor_locale --parallel 8
---

# flyer - the per-thread pattern

A flyer is a per-thread object stacked on the function call stack: the instance at the top of the stack is
always the current one, and which one is current unwinds with the stack itself (`docs/flyer.md`). It is
the tree's signature mechanism - interception, issue, error, log and locale are all flyer families - but
no single file states the pattern end to end: the mechanics sit in the interception leaf, the registry in
the thread context, the weak lookup in the memory factory, and the handlers in each family.

## The mechanics

- `Flyer<T, baseT>` (`src/qor/flyers/interception/flyer.h`) turns a class into a per-thread stack object:
  `Push()` installs `this` in the current thread's flyer map under `guid_of<T>::guid()` and remembers the
  entry it displaced; `Pop()` removes the entry and restores the displaced one, so nesting unwinds. Copy
  construction and assignment are deleted - a flyer's identity is its registration.
- The registry is per thread and per type: `FlyerMap` (`src/qor/essentials/current/detail/flyermap.h`)
  holds one current instance per flyer GUID. Registration never crosses threads - a flyer is current only
  on the thread that pushed it.
- Identity is a GUID plus a reference specialisation: every flyer type declares its own GUID and `ref_of`
  (`src/qor/memory/injection/typeidentity.h`); the default `guid_of` yields the null GUID, so two unmarked
  types collide in the map.
- Lookup is weak: `new_ref` on a flyer type does not construct - the factory specialisation for `FlyerRef`
  (`src/qor/memory/factory/internalfactory.h`) looks the type's GUID up in the calling thread's map and
  hands back a `FlyerRef` to the registered instance, or an empty one when none is registered.
- The reference is a weak pointer that never owns: `FlyerRef` (`src/qor/memory/reference/flyerref.h`) is
  inherently single-threaded and points at an object already down the stack; the map holds references, not
  ownership, so a flyer must outlive its registration - which is why every flyer in the tree is a stack
  object.

## Using the pattern

- A handler derives from its family's handler base and lets the base do the bookkeeping: `IssueHandler<T>`
  (`src/qor/flyers/error/handler.h`) pushes on construction and pops on destruction, so a handler's scope
  is exactly its registration window.
- The raise side looks the handler up and decides its own fallback: `ErrorBase::Handle()` finds the
  `IssueHandler<ErrorBase>` registered on the raising thread and resolves through its verdict; with no
  handler registered the error escalates by its own fallback (`src/qor/flyers/error/errorbase.cpp`).
- The pattern is a per-thread singleton you can swap at any time by creating one on the stack - the shape
  an interceptor, error handler, log handler or locale takes when it would otherwise be threaded through
  every call signature (`docs/flyer.md`).
- The essay's n-dimensional framing (`docs/flyer.md`): a class already takes one implicit parameter
  (`this`); flyers add further automatically-passed per-thread context, so handling policy travels with
  the call stack instead of the signature.

## See also

[[qor_interception]] - the leaf that defines `Flyer` and the strap/interceptor shapes; [[qor_issue]] - the
where/when/what record the other flyers ride on; [[qor_error]] - the severity handlers that dispatch raised
errors through the map; [[qor_log]] - the top of the flyer stack, logs building on errors; [[qor_locale]] -
the simplest flyer, a thread locale pushed by construction and popped by destruction. The pattern's origin
statement is the orphan essay `docs/flyer.md`; the per-TU contracts are under `docs/src/qor/flyers/`.