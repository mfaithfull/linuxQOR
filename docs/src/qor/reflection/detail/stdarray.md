# detail/stdarray.h contract

Conversion helpers from the internal sequence tuple to `std::array`.

## Guarantees

- `make_stdarray(types...)` produces a `std::array` whose element type is
  `std::common_type_t<Types...>`.
- `make_stdarray_from_tietuple(t, index_sequence, int)` extracts each field
  from the sequence tuple `t` and builds the array.
- The empty-index-sequence overload returns `std::array<std::nullptr_t, 0>`,
  avoiding a `common_type` of an empty pack.

## Assumptions

- The `int` and `long` tag parameters distinguish the non-empty and empty
  index-sequence overloads at compile time.