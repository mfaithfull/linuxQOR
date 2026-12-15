# ThreadContext contract

Per-thread state for QOR beyond what standard-library threads provide: a
stack of function contexts and the thread's flyer map. It is held by value
inside the per-thread `CurrentThread` instance, so all of its state is
confined to one thread.

## The function-context stack

- `RegisterFunctionContext` pushes a context as the current one and returns
  the context it replaced (null when the stack was empty). The first context
  pushed also becomes the root context.
- `UnregisterFunctionContext` pops back to the supplied parent. When the
  context being left is the root, the stack becomes empty instead.
- The stack discipline is the caller's: the context argument of unregister is
  not inspected, so callers must unregister in last-in first-out order. An
  out-of-order unregister corrupts the stack silently rather than being
  detected.
- Contexts are held as non-owning pointers. The context objects outlive their
  registration by caller design; the stack never destroys or extends their
  lifetime.

## The flyer map

- `GetFlyerMap` exposes the thread's flyer registry. The map's own contract,
  including its thread confinement, is recorded in `flyermap.md`.

## Lifetime and copying

- The context is not copyable or movable; a thread has exactly one, created
  with its `CurrentThread`. Its destructor clears the flyer map, so flyer
  instances held there are released when the thread ends.
- Per-thread state is only materialised when used, via the current-thread
  thread-singleton; a thread that never touches QOR context never constructs
  one.

## What it assumes

- It assumes single-threaded access by construction: nothing here is
  synchronised, because confinement to the owning thread is guaranteed by the
  holder, not by this class.