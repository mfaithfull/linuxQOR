# detail/io.h contract

Field-by-field stream output and input implementations.

## Guarantees

- `print_impl<I, N>::print(out, value)` writes fields at index `I` onward,
  separated by `, `. The base case `I == N` is a no-op. String fields are
  written using `std::quoted`; all other fields are written directly.
- `read_impl<I, N>::read(in, value)` reads fields at index `I` onward,
  expecting `, ` between fields. The base case `I == N` is a no-op.
  String fields are read using `std::quoted`.
- `quoted_helper` overloads: `std::string` (const and non-const) and
  `std::string_view` (when C++17 and `<string_view>` is available) use
  `std::quoted`. All other types are forwarded as-is.

## Assumptions

- The read implementation sets `failbit` on mismatched separators rather
  than throwing, allowing the caller to check the stream state.
- The `quoted_helper` for `string_view` is conditionally available based
  on `__has_include(<string_view>)` and `qor_pp_refl_use_cpp17`.