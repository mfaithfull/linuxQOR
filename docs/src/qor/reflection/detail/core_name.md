# detail/core_name.h contract

Engine selector for field-name extraction.

## Guarantees

- When `qor_pp_refl_name_enabled` is 1, includes `core_name20_static.h`
  which provides `get_name` and `tie_as_names_tuple` using C++20
  non-type template parameters.
- Otherwise, includes `core_name14_disabled.h` which provides `get_name`
  as a `static_assert` failure and `tie_as_names_tuple` as a stub.

## Assumptions

- Name extraction requires C++20 with non-type template argument support
  or Clang 12+. The configuration macro `qor_pp_refl_name_enabled` is
  set in the public `config.h`.