# io.h contract

IO stream manipulator for aggregates. Provides `io` in namespace
`qor::reflection`, which enables `<<` and `>>` on types that do not have
their own stream operators.

## Guarantees

- `io(value)` returns an `io_impl<T>` wrapper. The `<<` and `>>` operators
  on this wrapper are selected by SFINAE:
  - If `T` is streamable (has `operator<<` or `operator>>` for the stream),
    the type's own operator is used.
  - Otherwise, `io_fields` from `io_fields.h` is used, which streams each
    field individually in `{ f1, f2, ... }` format.
- The `io` manipulator works with any `std::basic_ostream` or
  `std::basic_istream` character/trait combination.

## Assumptions

- Streamability detection uses `detail::ostreamable_detector` and
  `detail::istreamable_detector` from `detail/detectors.h`.
- The `io_impl` struct holds the value by forwarding, so the wrapper is
  a temporary. The `<<` and `>>` operators take `io_impl<T>&&`.