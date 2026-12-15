# AnyObject contract

A type-erased container for a typed pointer to anything. It stores a pointer
to an object of an unknown-at-declaration-time type and lets the holder be
converted back to a typed pointer when the true type is known. It is the
container the flyer map and the function-context machinery use to hold
per-thread objects without naming their types.

## The contract

- An `AnyObject` constructed from a `T*` remembers that it holds a
  `TypedAnyPointer<T>`. Converting it to `T*` yields the stored pointer when
  the held type is exactly `T`, and yields null for any other requested type
  or for a null-held object. The conversion is checked by dynamic cast, so a
  wrong guess returns null rather than reinterpretating the pointer.
- A default-constructed object is null; `IsNull` reports whether nothing is
  held.
- Copies behave like the source: a copied object converts to the same types
  as the one it was copied from. The copy is a raw byte copy of the stored
  wrapper, which works because every `TypedAnyPointer<T>` instantiation has
  the same layout; the backing store is sized for one such wrapper and relies
  on that layout uniformity as an invariant.
- `EmptyObject` returns a shared static null object. Callers must treat it as
  read-only: handing out a mutable reference to a shared sentinel means any
  caller could assign through it and corrupt every other miss.
- `Ptr` exposes the underlying unsafe wrapper for callers that deliberately
  want unchecked access.

## What it assumes of callers

- The held pointer is weak: `AnyObject` does not own, extend or free the
  pointed-to object. The caller guarantees the object outlives the container.
- Type discipline is the caller's. The dynamic-cast conversion is safe for
  any requested type, but code that converts to a type it does not know is
  held for is relying on the null result, not on a match.

## Relationship to the family

This is the erasure layer of the objectcontext family: `UnsafeAnyPointer` is
the unchecked pointer wrapper it stores, `TypedAnyPointer` adds the checked
typed view, and `TypedAny` is the typed container used by the aspect-oriented
machinery. The folder purpose records that the whole family is deliberately
unsafe and suited to internal use, not to client code.