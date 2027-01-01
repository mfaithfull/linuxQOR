# factory.h contract

The selection point of the factory layer. `factory_of<T>::type` names the type that creates
and disposes instances of `T` when an object instance is requested. The instancers and the
creation entry points above this layer all ask `factory_of<T>::type`, so a type's routing
through the memory system is decided by this trait rather than by any caller.

## What it guarantees

- With no specialisation, `factory_of<T>::type` is `InternalFactory<T>`: the default route,
  which makes `T` itself through the source and allocator layers declared for `T`.
- Specialising the trait is the sanctioned override, and it is how a type whose concrete
  implementation must be resolved at run time opts out of the default route. The decision is
  a compile-time property recorded beside the type, not a lookup performed at each call site.
- The declaration macro writes the specialisation in one line, so the choice travels with the
  class it constrains instead of being scattered through a translation unit.

## Assumptions

- A specialised factory must offer what the rest of the layer expects of a factory:
  construction with and without a count and constructor arguments, disposal, and construction
  from an already existing instance. A factory missing any of these breaks every caller that
  routes through it, and the layer does not check.
- The trait is decoupled from any particular factory implementation: naming the default
  requires no memory machinery at the point of use, and a type that selects a different
  factory pulls in that factory's own header.
- This trait decides only which factory serves a type. Whether instances are fresh, recycled
  or shared is the instancer trait's decision, and where the memory comes from is the
  source and allocator traits'.