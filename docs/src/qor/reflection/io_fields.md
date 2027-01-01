# io_fields.h contract

Field-by-field IO manipulator for aggregates. Provides `io_fields` in
namespace `qor::reflection`, which streams each field of an aggregate
individually in `{ f1, f2, ... }` format.

## Guarantees

- `io_fields(value)` returns an `io_fields_impl<T>` wrapper.
- Output (`<<`): writes `{`, then each field separated by `, `, then `}`.
  The format is symmetric with input.
- Input (`>>`): reads `{`, then each field separated by `, `, then `}`.
  Stream exceptions and flags are saved and restored around the read.
  If the opening or closing brace is missing, `failbit` is set.
- Const-qualified and temporary wrappers are rejected by `static_assert`
  on the `>>` path, preventing reads into const or rvalue targets.

## Assumptions

- The field-by-field read/write uses `detail::print_impl` and
  `detail::read_impl` from `detail/io.h`, parameterised by field index
  and total field count.
- On C++14 without the loophole engine, `for_each_field_dispatcher` is used
  with a lambda that recomputes `fields_count` to avoid constexpr capture
  issues.
- Input and output are symmetric: streaming a value out and reading it back
  recovers the original value if each field's own stream operator is
  symmetric.