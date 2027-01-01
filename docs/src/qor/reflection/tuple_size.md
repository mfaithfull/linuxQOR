# tuple_size.h contract

Tuple-like size interface for aggregates. Provides `tuple_size` and
`tuple_size_v` in namespace `qor::reflection`.

## Guarantees

- `tuple_size<T>` is an alias for `detail::size_t_<fields_count<T>()>`,
  which has a `static constexpr std::size_t value` member equal to the
  number of fields in `T`.
- `tuple_size_v<T>` is a `constexpr std::size_t` variable with the same
  value.

## Assumptions

- The field count is computed by `detail::fields_count<T>()` from
  `detail/fields_count.h`, which uses the active reflection engine.
- `T` must be a reflectable aggregate. If `T` is not reflectable, the
  field count is undefined.