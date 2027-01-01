# detail/size_t.h contract

Utility alias for compile-time size-indexed integral constants.

## Guarantees

- `size_t_<Index>` is an alias for
  `std::integral_constant<std::size_t, Index>`. It is used throughout
  the reflection engine as a compile-time index tag.

## Assumptions

- This header has no dependencies and can be included freely.