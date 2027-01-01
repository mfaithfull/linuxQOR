# sharedref.h contract

The inner, owning layer of the two-layer smart pointer: `qor::detail::SharedRef<R>` holds
the object pointer, the atomic reference count, the synchronisation section and the
deleter. It is not copyable or assignable — sharing happens exclusively through outer
`Ref<T>` handles, which is what makes the ownership bookkeeping single-sourced.

## Construction

- Constructing from a count (optionally with constructor arguments) allocates the object
  through `allocator_of<R>` via the instancer route. Abstract types cannot be allocated:
  construction throws rather than yielding a dangling handle.
- Constructing from a raw pointer adopts it, wiring the deleter so the object is returned
  to the memory system when the last reference goes.
- The default construction yields an empty shared reference, attachable later via
  `Attach`, which only succeeds while the referent is null.

## Counting and deletion

- `AddRef`/`Release` manage the count. The deleter runs on the final release: it destroys
  the object through `internal_del_ref`, drops the pointer, unlocks, and then frees the
  shared reference itself through `source_of<Ref<R>>` — the shared reference's own memory
  comes from the source layer, not the allocator layer. The deleter is responsible for
  unlocking, so `Release` does not unlock after the count reaches zero.
- Destruction of a shared reference that still holds an object throws: a leaked object at
  teardown is treated as a contract violation, not a silent condition.
- `Reset` drops the object pointer under the lock and is only for callers who know the
  real object has gone for good.

## Synchronisation

- The synchronisation section comes from `sync_of<R>`, so a type's own traits decide
  whether locking is real or null. `LockIsReal` reports this at compile time; the
  outer `Ref<T>` uses it to police unsynchronised access in debug builds.
- `IsLocked` is explicitly a guide for warning about unlocked access, not a reliable
  query.
- Count mutation happens under the lock in `Release`, keeping the decrement and the
  deleter decision atomic with respect to other releasing threads.

## Reconfiguration

- `Configure` replaces the referent with a different concrete type, but only when this
  shared reference is the sole owner; it releases the old instance through the instancer
  and allocates the new one under the lock, reporting success or failure. This is how a
  declared type can be swapped for a derived or alternate implementation in place.

## Macros

`qor_shared` and `qor_unlocked` are expression-splicing macros that turn a referent
expression into a locked (or unlocked-inside-locked) access at the call site. They exist
so the locking discipline is written once, at the point of use.

## Guarantees and assumptions

- Everything is `mutable` and logically const: `Ref<T>` holds the shared reference as a
  pointer and mutates count, section and object through const operations, so callers may
  hold `const` handles and still share.
- The class assumes the allocator, instancer and source layers named by the traits behave
  as the memory layering promises; the deleter's correctness depends on
  `internal_del_ref` matching the allocation route.