# detail/for_each_field.h contract

Internal `for_each_field` implementation that dispatches over the active
reflection engine.

## Guarantees

- `for_each_field(value, func)` calls `func` for each field of `value`.
  The field count is computed once at compile time and used to generate
  the index sequence.
- The lambda passed to `for_each_field_dispatcher` recomputes `fields_count`
  inside its body as an MSVC workaround: MSVC lambdas cannot capture
  constexpr variables.

## Assumptions

- The function delegates to `for_each_field_impl` from
  `for_each_field_impl.h`, which applies the callable to each field.
- The `is_rvalue_reference` flag controls whether fields are moved or
  copied into the callable.