# flyerref.h contract

A weak, non-owning reference: `FlyerRef<T>` is a bare pointer to an object that already
exists elsewhere, usually down the stack from where the reference is created. It provides
the same client surface as the owning references (null queries, dynamic downcast,
dereference) without participating in ownership, counting or lifetime.

## What it guarantees

- It never owns: disposal is a no-op, `IsOwner` is always false, and copying or assigning
  only duplicates the pointer. Nothing here extends or shortens an object's lifetime.
- Dereferencing an empty reference throws `std::logic_error`; the pointer conversion
  yields null instead. The `()` and `->` operators enforce the "must refer to an object"
  rule the same way the owning references do.
- `As`/`AsRef` dynamic-cast the referent; `AsRef` yields an empty flyer when the cast
  fails.

## Thread discipline

- A flyer is inherently single-threaded: it always refers to an object local to the thread
  that created it and must not be passed across threads. There is no synchronisation
  section and no counting, so nothing would protect a cross-thread use.

## Guarantees and assumptions

- Callers assume the referent outlives the flyer. Because the flyer holds no ownership,
  that lifetime agreement is the caller's responsibility and is not checked.
- The class assumes the dynamic-cast machinery is available for `T`; downcasts follow the
  usual polymorphic rules.