# detail/core_name14_disabled.h contract

Stub name-extraction engine for compilers that do not support field names.

## Guarantees

- `get_name<T, I>()` is a `static_assert` failure with a message
  explaining that name extraction requires C++20.
- `tie_as_names_tuple<T>()` is a stub that compiles but does not produce
  useful names.

## Assumptions

- This engine is included when `qor_pp_refl_name_enabled == 0`.
- The stub exists so that code referencing name functions compiles on
  all toolchains, with the failure occurring only when the function is
  actually called.