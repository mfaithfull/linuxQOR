# ref.h contract

The outer layer of QOR's two-layer smart pointer. A `Ref<T>` is a pointer-sized handle to
the inner `detail::SharedRef<T>`, which owns the object pointer, the reference count and
the synchronisation object. The split keeps `Ref<T>` cheap to copy while the shared
reference can carry a full synchronisation section for safe multithreaded access — a
deliberate departure from the std smart-pointer design.

## Ownership and lifetime

- Copying or assigning a `Ref<T>` adds a reference to the shared reference; destroying a
  `Ref<T>` (or reassigning over one) releases it. The last release destroys the object and
  the shared reference itself.
- Move operations transfer the handle without touching the count.
- An empty `Ref<T>` refers to nothing; equality compares handles, not objects.
- `DeOwn` releases this reference and empties the handle; `Reset` asks the shared reference
  to drop its object pointer. Both are explicit ownership manipulations; callers use them
  when they know what they are doing.

## Access rules

- Dereferencing an empty reference is a contract violation: `operator()`, `operator->` and
  the reference conversion throw `std::logic_error` rather than returning garbage.
- The implicit `T*` conversion exists for convenience but is the weak path: in a debug
  build, using a synchronised object without locking raises, steering callers to the
  locked path. Release builds do not police this.
- `operator()` returns a temporary `Access` that locks the shared reference on creation
  and unlocks it on destruction; nested `Unlock()` inside an `Access` yields an `Unlocked`
  guard that holds the object with the section released, re-locking on destruction. This
  is the intended way to touch synchronised objects: the lock's lifetime is the scope of
  the temporary.
- `Lock`/`Unlock` are exposed directly for callers managing critical sections by hand.

## Type operations

- `As` and `AsRef` perform a dynamic downcast of the referent; `AsRef` yields an empty
  reference when the cast fails. The conversion operator to `Ref<D>` does the same, giving
  an implicit up/downcast path between reference types.
- `IsNull`/`IsNotNull` account for both an empty handle and a shared reference whose
  object pointer is null. `IsOwner` is true only when this handle is the sole reference.
- `Configure` replaces the referent's concrete type through the allocator/instancer
  machinery and succeeds only while this reference is the sole owner; it reports success
  or failure rather than throwing on that condition.

## Guarantees and assumptions

- The class assumes `SharedRef<T>` maintains its own count and synchronisation correctly;
  `Ref<T>` never inspects the object beyond handle comparisons and the dynamic casts.
- Throwing is the current failure posture for contract violations (null use, unsynchronised
  access in debug); the intent recorded in the code is eventually to route these through
  reporting instead.
- `Ref<T>` is a member-storage-friendly handle: it can be declared via ref traits and
  stored in containers without reference-counting surprises beyond the shared reference.