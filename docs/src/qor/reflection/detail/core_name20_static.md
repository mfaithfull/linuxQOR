# detail/core_name20_static.h contract

C++20 field-name extraction engine using non-type template parameters.

## Guarantees

- Provides `get_name<T, I>()` that returns the name of the field at index
  `I` as a `std::string_view`, using C++20 non-type template parameters
  to extract the identifier from the compiler's type representation.
- Provides `tie_as_names_tuple<T>()` that produces a sequence tuple of
  `std::string_view` names for all fields of `T`.
- Uses `fake_object<T>()` to obtain a value of non-default-constructible
  types for name extraction, since `std::declval` and `unsafe_declval`
  are not usable in the C++20 name-extraction context.
- Uses `fields_count`, `for_each_field`, and `make_index_sequence` to
  iterate over fields.

## Assumptions

- This engine requires `qor_pp_refl_name_enabled == 1`, which means
  C++20 with non-type template argument support or Clang 12+.
- The name extraction relies on compiler-specific type representation
  parsing, configured by `qor_pp_refl_core_name_parsing` in `config.h`.