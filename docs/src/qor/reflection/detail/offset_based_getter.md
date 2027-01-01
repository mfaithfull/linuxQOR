# detail/offset_based_getter.h contract

Offset-based field access for the C++14 classic engine.

## Guarantees

- `offset_based_getter<U, S>` provides `get<idx>(u, size_t_<idx>)` that
  returns a reference to the field at index `idx` using offset arithmetic
  and `reinterpret_cast`. It has overloads for const, volatile, and
  const volatile qualifiers.
- The offset is computed at compile time from a layout-compatible
  `tuple_of_aligned_storage_t<S>`, which replaces each field type with
  `internal_aligned_storage<sizeof(T), alignof(T)>`.
- `static_assert` checks that `sizeof(U) == sizeof(S)` and
  `alignof(U) == alignof(S)`, ensuring layout compatibility.
- The rvalue overload is deleted to avoid template instantiation bloat.
- On GCC < 8 (non-x86_64, non-Cygwin), alignment is capped at 4 because
  `alignof` returned the optimal rather than minimal alignment.

## Assumptions

- `U` must be a user-defined struct that is layout-compatible with the
  sequence tuple `S`. The class is only used by the C++14 classic engine.
- The `internal_aligned_storage` is a custom `aligned_storage` because
  MSVC on Compiler Explorer fails to generate a default constructor for
  `std::aligned_storage`.