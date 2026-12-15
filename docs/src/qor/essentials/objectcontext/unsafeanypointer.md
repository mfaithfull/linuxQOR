# UnsafeAnyPointer contract

An untyped wrapper around a `void*` that presents the pointer as any type on
demand. It is the bottom layer of the pointer-erasure family: it stores a
pointer and nothing else, and every type it can be read as is the caller's
assertion, not a fact the class verifies.

## The contract

- The pointer is always weak. The wrapper does not own, extend or free the
  pointed-to object; copies and moves share the same target, and destroying
  the wrapper leaves the target untouched.
- `IsNull` reports whether no pointer is stored.
- The templated conversion reinterpret-casts the stored pointer to any
  requested type without any check. Reading it as a type other than the one
  actually stored is undefined behaviour; the class provides no protection
  and says so in its own comment.
- The class is polymorphic (virtual destructor) so it can be destroyed through
  a base reference, which is what the type-erased containers above it rely on.

## What it assumes of callers

- The caller knows the real type of the stored pointer with certainty and
  only converts to that type. The header comment states the rule plainly: do
  not use it unless you know what the real type is.

## Relationship to the family

`TypedAnyPointer` derives from this class and adds a typed view plus a null
check on member access; `AnyObject` stores this wrapper type-erased in a
fixed backing store. See `typedanypointer.md` and `anyobject.md` for the
layers above. The value-erasure sibling of this class is `UnsafeAnyProperty`.