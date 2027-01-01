# internalfactory.h contract

The default factory of the memory layer. `InternalFactory<T>` creates and disposes instances
of `T` and returns the reference type the class declares through `ref_of<T>::type`. It is the
type `factory_of<T>` names unless a type overrides it.

## Construction per reference type

- Construction and disposal are expressed as `factoryFunctor<T, ref_of<T>::type>`
  specialisations, one per supported reference type. Each pairs a construction operation with
  a disposal that hands the object back to `allocator_of<T>::type`, so the memory a factory
  gives out and the memory it takes back are always of the same kind.
- QOR's own `Ref<T>` route is different in kind: it builds the reference's shared control
  block in memory drawn from the source declared for the reference type itself, rather than
  through the object allocator. This is what keeps `Ref<T>` pointer sized while the inner
  shared reference owns the object pointer and its synchronisation.
- The `FlyerRef<T>` route does not allocate at all. It resolves the type by class identifier
  from the current thread's flyer map, hands out the flyer when it is present and a null
  reference when it is not, and unconfigures the flyer on disposal instead of releasing memory.

## Standard smart pointer integration

- Where a type declares that it is referenced by `std::unique_ptr<T>` or `std::shared_ptr<T>`,
  the matching specialisation builds the object through the allocator and wraps it with the
  internal deleter. The deleter is what routes destruction back through the memory layer, so
  a standard smart pointer can hold QOR-allocated memory while the caller sees nothing but the
  standard type. This is the integration the memory purpose describes; it does not extend to
  standard or pmr custom allocators.

## Guarantees and assumptions

- Callers receive an instance in the reference type the class declares. Constructor arguments
  are forwarded to the object's constructor through the allocator, and a requested count is
  honoured as the count of elements the reference is told about.
- Existing objects can be adopted into a reference by the factory rather than constructed,
  except on the flyer route, where the notion does not apply.
- A type can only be served by this factory if its reference, source and allocator traits are
  declared and mutually consistent. Nothing here validates that.
- The flyer route assumes the type has been configured on the current thread before it is
  requested, and assumes the class-identity and current-thread facilities are available.