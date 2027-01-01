# detail/size_array.h contract

A constexpr-friendly array of `std::size_t` values with counting utilities.

## Guarantees

- `size_array<N>` holds `std::size_t data[N]` and provides `size()`,
  `count_nonzeros()`, and
  `count_from_opening_till_matching_parenthis_seq(from, open, close)`.
- `size_array<0>` is specialised to hold a dummy element and report
  `size() == 0` and `count_nonzeros() == 0`.
- `get<I>(a)` returns the element at index `I`, with a bounds
  `static_assert`.

## Assumptions

- The `count_from_opening_till_matching_parenthis_seq` method counts
  characters from a starting position until the matching closing
  parenthesis, tracking nesting depth. It is used by the name-parsing
  engine.