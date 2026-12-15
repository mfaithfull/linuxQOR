# TypedAnyProperty contract

A typed, owning value container over an untyped byte buffer. Where
`TypedAnyPointer` erases a pointer, `TypedAnyProperty` erases a value: it
holds a copy of a `T` inside a byte buffer whose size and type it records, so
the value can be carried through type-erased paths and read back as its true
type.

## The contract

- Constructed from a `T`, it allocates a zeroed buffer of the type's size and
  constructs a copy of the value in it. Copies construct a fresh value from
  the source, so each property owns an independent copy.
- Assignment from another property of the same type assigns the source value
  into the buffer; assignment from a `T` does the same directly. The buffer is
  reused, not reallocated: the property keeps its allocation and overwrites
  the value in place.
- Conversion to `T` and `Get` return a copy of the held value. `Size` reports
  the recorded type size, `TypeId` reports the type's name, and `Clone`
  produces a new independent property holding a copy of the value.
- The base `UnsafeAnyProperty` contract — raw buffer ownership, the virtual
  `Size`/`Clone`/`TypeId` interface, and the unchecked `GetAs` — applies
  unchanged; see `unsafeanyproperty.md`.

## What it assumes of callers

- The property must have been constructed with a value before assignment is
  meaningful: assignment writes into the existing buffer, and a property that
  was default-constructed has no buffer to write into.
- `Clone` hands back a raw pointer that the caller owns and must free through
  the virtual destructor. This raw ownership transfer is a deliberate feature
  of the unsafe layer, not an oversight; it is the one place the family steps
  outside the reference-counted ownership the rest of QOR uses.
- Callers read a property as the type it was constructed with. `GetAs` on the
  base checks size and type name before handing out a pointer, but the typed
  conversions here do not check anything.

## Relationship to the family

`TypedAnyProperty` is the value-owning sibling of `TypedAnyPointer`
(pointer-erasure). Both derive from the unsafe layer: `UnsafeAnyProperty`
here, `UnsafeAnyPointer` there. The folder purpose records that the family is
deliberately unsafe and intended for internal QOR machinery, not client code.