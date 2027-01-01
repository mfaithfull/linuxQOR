# ops.h contract

Comparison and hashing operations for aggregates. Provides `eq`, `ne`, `lt`,
`gt`, `le`, `ge`, and `hash_value` in namespace `qor::reflection`.

## Guarantees

- Each comparison function (`eq`, `ne`, `lt`, `gt`, `le`, `ge`) has two
  overloads selected by SFINAE:
  - If `T` and `U` support the corresponding operator (detected via
    `detail::comp_*_detector`), the operator is used directly.
  - Otherwise, the field-by-field variant from `ops_fields.h` is used.
- `hash_value` has two overloads: if `std::hash<T>` is available, it is
  used; otherwise `hash_fields` from `ops_fields.h` is used.
- The SFINAE helpers (`enable_*_comp_t`, `enable_not_*_comp_t`,
  `enable_hashable_t`, `enable_not_hashable_t`) are in
  `qor::reflection::detail` and are implementation details.

## Assumptions

- The operator detection uses `not_appliable` from `detail/detectors.h`.
  A type is considered to support an operation if the expression
  `std::declval<T const&>() OP std::declval<U const&>()` is well-formed.
- When both operands are the same type and the type has an operator, the
  operator overload is preferred. When types differ, the field-by-field
  path is used if the operator is not available.