# core_name.h contract

Field-name access interface for aggregates. Provides `get_name`,
`names_as_array`, and `for_each_field_with_name` in namespace
`qor::reflection`.

## Guarantees

- `get_name<I, T>()` returns the name of the field at index `I` as a
  `std::string_view` (or equivalent). The name is the declared identifier
  of the field in the aggregate definition.
- `names_as_array<T>()` returns a `std::array` of names for all fields of `T`.
- `for_each_field_with_name(val, func)` calls `func` for each field with its
  name. The callable may accept `(string_view, U&&)`,
  `(string_view, U&&, std::size_t)`, or `(string_view, U&&, integral_constant)`.

## Assumptions

- Name extraction requires C++20 or later with non-type template argument
  support, or Clang 12+. On other compilers, `qor_pp_refl_name_enabled` is
  zero and name access is not available.
- The name of a field is the identifier used in the aggregate declaration.
  For fields introduced through base classes or other mechanisms, the name
  reflects the member as seen by the reflection engine.