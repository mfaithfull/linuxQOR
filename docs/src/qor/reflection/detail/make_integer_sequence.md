# detail/make_integer_sequence.h contract

Portable `make_integer_sequence` and `index_sequence_for` implementations.

## Guarantees

- When `qor_pp_refl_use_std_make_integral_sequence` is 1, the standard
  `std::make_integer_sequence` is used directly.
- When it is 0 and `__make_integer_seq` builtin is available (Clang),
  the builtin is used.
- When neither is available, a custom divide-and-conquer implementation
  is used. It builds the sequence by joining two halves recursively,
  avoiding deep template instantiation.
- `make_index_sequence<N>` and `index_sequence_for<Ts...>` are provided
  as aliases for `std::size_t` sequences.

## Assumptions

- The custom implementation has O(log N) template instantiation depth,
  which avoids compiler limits on template recursion depth.
- The `qor_pp_refl_use_std_make_integral_sequence` macro is set by
  `config.h` based on the standard library's known capabilities.