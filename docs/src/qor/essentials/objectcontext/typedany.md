# TypedAny contract

A type-aware container for a pointer to anything, derived from `AnyObject`.
It remembers the concrete type it was built with and exposes that type
directly, which is what the aspect-oriented machinery needs: a context that
knows what it holds without re-deriving the type at every use.

## The contract

- Constructed from a `T*`, it holds a `TypedAnyPointer<T>` inside the
  inherited `AnyObject` backing and reports `IsTypeTarget` true for `T*` and
  false for every other pointer type.
- Conversion to `T*` yields the held pointer. The conversion is unchecked: it
  dynamic-casts to the typed wrapper and dereferences the result, so it is
  only valid when the container actually holds a `T`. Converting when the held
  type is something else, or when nothing is held, dereferences a null pointer
  — the caller must know the type, which is the point of the class.
- It is intended for the AOP features of QOR, not as a general-purpose any.
  The folder purpose states that client code needing an any should use a
  maintained type-erasure container instead.

## What it assumes of callers

- The caller constructs it with the type it will later convert to, or has
  verified the type with `IsTypeTarget` first. There is no runtime protection
  against a mismatch beyond the null result of the dynamic cast, which the
  conversion operator does not check.
- The held pointer is weak, as in `AnyObject`: the container does not own the
  pointed-to object.

## Relationship to the family

`TypedAny` is the typed face of the objectcontext family. Its erasure base is
`AnyObject`, its storage wrapper is `TypedAnyPointer`, and the unchecked
variants `UnsafeAnyPointer` and `UnsafeAnyProperty` sit below it. See
`anyobject.md` for the shared lifetime and copying rules.