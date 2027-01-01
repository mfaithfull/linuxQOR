# typeregentry.h contract

Registration bridge objects that connect the type registry to the construction layer.
A `TypeRegEntry` is instantiated as a member of a class that wants factory-driven
construction; on construction it registers its factory with the type registry under the
implementation type's GUID, and on destruction it unregisters itself. Factories then use
the registered entry to decide which concrete object type to make when an instance is
requested.

## Structure

- `IndirectFactory<I>` is what gets registered in the registry: an erased factory surface
  with virtual `Construct(count)` and `Destruct(ptr, count)`, defaulting to the standard
  internal factory behaviour for `I`.
- `IndirectFactorywithParams<I, _p...>` extends it with construction that forwards
  additional parameters to the internal factory.
- `TypeRegEntry<T, I>` (default `I = T`) registers under `guid_of<I>::guid()` and
  constructs by asking the internal factory for `T` and re-expressing the result as
  `ref_of<I>::type`. `I` is the real implementation type; `T` is the type being
  registered for, so a registered GUID can hand back a derived object.
- `TypeRegEntryWithParams<T, I, _p...>` is the parameterised variant: it adds
  parameterised `Construct` overloads and routes destruction through a dynamic cast so a
  pointer that is not a `T` is destructed via the implementation type's factory instead.

## Lifecycle and registration guarantees

- Registration happens in the constructor and unregistration in the destructor, so an
  entry is registered for exactly as long as it exists. A registry lookup can never
  return a factory whose owning object is gone.
- Registration uses the entry's own pointer typed as `IndirectFactory<I>`; the dynamic
  cast is a downcast within the entry's own hierarchy and cannot fail for the types this
  header defines.
- The registry is reached through `TheTypeRegistry()`; entries assume a live type
  registry instance exists in the binary (supplied by the module's translation unit).

## Assumptions

- `guid_of<I>` must be specialised with a real GUID; otherwise the entry registers under
  the null GUID and collides with every other unregistered type.
- `T` must be a type the internal factory machinery can construct, and `I` must be a
  type expressible as a reference of `T` (`AsRef<I>`); a mismatch is a compile-time
  failure.
- Destructors receive pointers as raw `I*`; the entries handle the cast to the owning
  factory's type internally, callers need not know the concrete implementation.