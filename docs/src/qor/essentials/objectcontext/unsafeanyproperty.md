# UnsafeAnyProperty contract

An untyped owner of a raw byte buffer that presents the buffer as any type on
demand. It is the bottom layer of the value-erasure family: it allocates and
frees a byte array of a recorded size, and every type it can be read as is
the caller's assertion, checked only as far as the recorded size and type name
allow.

## The contract

- Constructed with a size, it allocates a zeroed byte buffer of that size and
  owns it until destruction. The default-constructed property holds no buffer
  and reports null.
- `Ptr` exposes the buffer for in-place construction of a value; the typed
  sibling uses this to place-construct its value.
- `Size`, `Clone` and `TypeId` are virtual so a derived typed property can
  report what it actually holds. The base reports size zero, no clone, and the
  void type name.
- `GetAs` hands out a typed pointer to the buffer only when the requested
  type's size matches the recorded size and its type name matches the recorded
  type name; otherwise it returns null. The match is a name comparison, so it
  distinguishes types by their reported names rather than by any runtime type
  identity the compiler could guarantee.
- The class is polymorphic (virtual destructor) so it can be destroyed through
  a base reference.

## Ownership and copying

- The buffer is owned with raw allocation and raw deallocation. This is a
  deliberate exception at this layer: the family is documented as unsafe and
  internal, the buffer is a fixed-size slab behind a virtual interface, and
  the reference-counted ownership the rest of QOR uses does not express
  "one exclusive owner, raw pointer out". The convention still forbids raw
  new/delete elsewhere, so this is an accepted local deviation, not a pattern
  to copy.
- The base does not define copying, so an implicit copy would share the owned
  buffer and double-free it. Derived typed properties define their own copy
  behaviour; the base must never be copied as-is.

## What it assumes of callers

- The caller knows the real type stored in the buffer and only reads it as
  that type. `GetAs` is a size-and-name check, not a guarantee.
- A derived class that places a value in the buffer is responsible for
  destroying that value before the buffer is freed.

## Relationship to the family

`TypedAnyProperty` derives from this class and adds typed construction, copy,
assignment and clone over the owned buffer. Its pointer-erasure sibling is
`UnsafeAnyPointer`. See `typedanyproperty.md` and `unsafeanypointer.md`.