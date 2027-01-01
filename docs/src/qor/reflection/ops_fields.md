# ops_fields.h contract

Field-by-field comparison and hashing for aggregates. Provides `eq_fields`,
`ne_fields`, `lt_fields`, `gt_fields`, `le_fields`, `ge_fields`, and
`hash_fields` in namespace `qor::reflection`.

## Guarantees

- `eq_fields(lhs, rhs)` compares the first `N` fields of `lhs` and `rhs`
  where `N = min(tuple_size_v<T>, tuple_size_v<U>)`. Returns true if all
  paired fields are equal and the tuple sizes match.
- `ne_fields(lhs, rhs)` returns true if any paired field differs or the
  tuple sizes differ.
- `lt_fields`, `gt_fields`, `le_fields`, `ge_fields` perform lexicographic
  comparison: fields are compared in order; the first differing field
  decides, with tuple size as a tiebreaker.
- `hash_fields(x)` combines the hashes of all fields into a single
  `std::size_t`.

## Assumptions

- The field-by-field comparison uses `detail::binary_visit` with
  `equal_impl`, `not_equal_impl`, `less_impl`, `greater_impl`,
  `greater_equal_impl`, and `less_equal_impl` from `detail/functional.h`.
- On C++14 without the loophole engine, `hash_fields` uses
  `for_each_field_dispatcher` and recomputes `fields_count` inside the
  lambda to work around compiler issues with constexpr captures.
- The types must be reflectable aggregates. If either type is not
  reflectable, the behaviour is undefined.