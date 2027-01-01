# detail/make_flat_tuple_of_references.h contract

Builds a flat sequence tuple of references to the fields of an aggregate,
used by the C++14 engines for `tie_as_tuple`.

## Guarantees

- Provides the machinery to produce a `sequence_tuple` of references to
  each field of an aggregate type, flattening nested aggregates where
  required by the engine.
- Supports both lvalue and rvalue reference sources, producing mutable
  or const references accordingly.

## Assumptions

- This header is an internal implementation detail used by
  `core14_classic.h` and `core14_loophole.h`. It is not part of the
  public API.