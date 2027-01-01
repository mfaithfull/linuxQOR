# default.h contract

The default instancer: unconstrained instance handing. `DefaultInstancer` passes every request
straight to the factory of the requested type, so instances are always freshly constructed and
are always released straight back to the factory that made them.

## What it guarantees

- No limits, no recycling and no sharing. Each request produces a new instance and each release
  returns it to the type's factory. This is the policy that makes creation of an ordinary type
  equivalent to the creation entry points' own semantics.
- Requests and releases are forwarded with the count the caller asked for, so array creation
  and release behave the way the reference layer expects them to.
- The instancer is stateless — nothing per type, nothing per process — so it can serve any
  number of types concurrently with no coordination of its own.

## Design decisions

- Because the policy is a pass-through, the interesting decisions for a type live in its
  factory: which concrete object is made, and where its memory comes from. `DefaultInstancer`
  deliberately contributes no policy of its own, so that the default route stays transparent.
- Both factory routes are brought in here, the internal default and the registry-backed
  external factory, so a type's `factory_of` override is satisfied by whatever this header
  makes available rather than by a separate include at each use site.

## Assumptions

- Assumes `factory_of<T>` is declared for `T` and that the named factory can construct and
  dispose the type.
- Assumes releases arrive through the same route as acquisition. The reference layer does this
  automatically via the internal deleter; a client holding raw pointers must not free them
  directly, since that bypasses the allocator the object came from.