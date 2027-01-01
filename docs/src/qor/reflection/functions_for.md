# functions_for.h contract

Macro `qor_pp_refl_functions_for(T)` that defines comparison operators,
stream operators, and `hash_value` for an aggregate type `T`.

## Guarantees

Invoking `qor_pp_refl_functions_for(T)` at namespace scope defines:

- `operator==`, `operator!=`, `operator<`, `operator>`, `operator<=`,
  `operator>=` — all delegating to the `*_fields` variants.
- `operator<<` and `operator>>` for `std::basic_ostream` and
  `std::basic_istream` — delegating to `io_fields`.
- `hash_value` — delegating to `hash_fields`.

All generated functions are `inline` and marked `qor_pp_refl_maybe_unused`
(`[[maybe_unused]]` when available).

## Assumptions

- The macro must be invoked at namespace scope, not inside a class or
  function. The generated operators are free functions.
- The type `T` must be a reflectable aggregate for the `*_fields` and
  `io_fields` functions to work.
- The macro does not check whether `T` already has operators defined. If
  `T` already has `operator==` etc., the generated ones will conflict.
  Users must ensure no competing definitions exist in the same namespace.