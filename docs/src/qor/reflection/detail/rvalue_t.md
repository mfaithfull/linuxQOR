# detail/rvalue_t.h contract

Type aliases for rvalue-reference-constrained function parameters.

## Guarantees

- `rvalue_t<T>` is an alias for `T&&`. When
  `qor_pp_refl_detail_strict_rvalue_testing` is defined, it additionally
  constrains `T` to be an rvalue reference via `std::enable_if_t`,
  making the constraint part of the type rather than a separate SFINAE
  parameter.

## Assumptions

- The alias improves readability over `T&& + enable_if_t` in function
  signatures that require rvalue references.