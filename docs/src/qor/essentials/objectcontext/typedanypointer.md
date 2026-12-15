# TypedAnyPointer contract

A typed view over an untyped pointer. It stores a `void*` in its
`UnsafeAnyPointer` base and presents it as a `T*`, adding a checked member
access that refuses a null pointer.

## The contract

- Constructed from a `T*`, it stores the pointer as `void*` and converts back
  to `T*` by reinterpretation. The conversion is unchecked by design: this is
  the layer where the caller has already committed to a type.
- `operator->` throws a logic error when the stored pointer is null, so member
  access through a null typed pointer fails loudly rather than crashing. The
  plain `T*` conversion has no such guard and yields null for a null pointer.
- Copies copy the stored pointer. The pointer is weak: the class does not own,
  extend or free the pointed-to object, and a copy shares the same target.

## What it assumes of callers

- The caller guarantees that the stored pointer really is a `T*` for as long
  as it is read as one. Nothing in the class verifies this; the name of the
  family ("unsafe") records that the check is the caller's.
- The pointed-to object outlives the wrapper. There is no ownership transfer
  anywhere in the family.

## Relationship to the family

`TypedAnyPointer` adds the typed, partially-checked view to
`UnsafeAnyPointer`, which is the unchecked `void*` wrapper it derives from.
`AnyObject` stores this wrapper type-erased, and `TypedAny` presents a typed
container over it. See `anyobject.md` and `unsafeanypointer.md` for the layers
below.