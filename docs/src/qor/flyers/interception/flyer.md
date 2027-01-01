# Flyer contract

The generic registration base behind every flyer in the tree: interceptors,
error handlers, log handlers and the locale all derive from it.

## What it is

`Flyer<T, baseT>` is a template base that turns a class into a flyer — a
per-thread object that stacks on the thread's function call stack and is
found by its type's GUID. The base supplies the registration mechanics;
it does not decide when registration happens.

## Registration

- `Push()` wraps `this` (as `T*`, via `dynamic_cast`) in a typed any holding
  a `ref_of<T>` reference, installs it in the current thread's flyer map
  under `guid_of<T>::guid()`, and remembers the entry it displaced. The
  displaced entry is exposed both as the stored any (`m_anyPrevious`) and,
  when it is not null, as a typed `baseT*` (`m_Previous`) — the handle a
  derived interceptor uses to deactivate or reactivate the instance it
  replaced.
- `Pop()` removes the current entry for the type's GUID and restores the
  displaced entry, so nesting unwinds: the instance that was current before
  the pushed one becomes current again.
- The map holds references, not ownership (for interceptor-style flyers the
  reference is a `FlyerRef`, which is weak and thread-confined), so a flyer
  must outlive its registration. That is the design rule behind every flyer
  in the tree being a stack object: the registration lives exactly as long
  as the scope that pushed it.

## Identity

Registration is keyed by `guid_of<T>`, so a flyer type must carry its own
GUID. The default `guid_of` yields the null GUID, which would collide with
every other type that also lacks one; each concrete flyer declares a
distinct GUID (and, for lookup-based creation, a `ref_of` specialisation).

## Copying

The base deletes copy construction and copy assignment: a flyer's identity
is its registration, and a copy would duplicate the registration without
the stack discipline that makes it safe.

## Assumptions of callers

- A concrete flyer installs itself by calling `Push()` (by convention in its
  constructor) and withdraws by calling `Pop()` (in its destructor); the
  base does not do this automatically, so the derived class owns the
  balance.
- `guid_of<T>` and `ref_of<T>` are specialised for the flyer type before
  any `Push()`/`Pop()` runs.
- The current thread has a thread context to hold the flyer map; registration
  goes to the calling thread only and never crosses threads.