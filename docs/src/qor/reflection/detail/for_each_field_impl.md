# detail/for_each_field_impl.h contract

Low-level field iteration: applies a callable to each field of a tie tuple.

## Guarantees

- `for_each_field_impl(t, f, index_sequence, move_values)` applies `f` to
  each field extracted from the sequence tuple `t`. When `move_values` is
  true (the source is an rvalue), fields are moved; otherwise they are
  copied.
- `for_each_field_impl_apply` has two overloads: one that passes the field
  and an `integral_constant` index to `f`, and one that passes only the
  field. The overload is selected by whether `f(field, index)` is
  well-formed.
- On compilers with C++17 fold expressions (`__cpp_fold_expressions >=
  201603`), the iteration uses a fold expression. Otherwise, it uses an
  array-initialisation trick to expand the parameter pack.

## Assumptions

- The `size_t_<Index>` alias is `std::integral_constant<std::size_t, Index>`,
  used as the index argument to the callable.
- The callable's return value is discarded; `for_each_field_impl` returns
  `void`.