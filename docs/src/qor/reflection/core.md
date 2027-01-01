# core.h contract

Tuple-like access interface for aggregates. Provides `get`, `tuple_element`,
`structure_to_tuple`, `structure_tie`, `for_each_field`, and
`tie_from_structure` in namespace `qor::reflection`.

## Guarantees

- `get<I>(val)` returns a reference to the field at index `I`. On a const
  aggregate the reference is const; on a non-const aggregate it is mutable.
  On an rvalue, the returned reference is an rvalue reference.
- `get<U>(val)` returns a reference to the unique field of type `U`. If no
  field of type `U` exists or more than one exists, the call is ill-formed.
- `tuple_element<I, T>::type` is the type of the field at index `I`.
- `structure_to_tuple(val)` produces a `std::tuple` of copies of all fields.
- `structure_tie(val)` produces a `std::tuple` of references to the fields
  of `val`. On a const aggregate the references are const. On a non-const
  aggregate the references are mutable and the tuple is assignable.
- `for_each_field(val, func)` calls `func` for each field. The callable may
  accept `(U&&)`, `(U&&, std::size_t)`, or `(U&&, integral_constant)`.
- `tie_from_structure(args...)` produces a tie tuple that, on assignment from
  an aggregate, assigns each field of the aggregate to the corresponding
  reference in `args...`.

## Assumptions

- On C++14 (non-C++17), `get` and `structure_tie` on a non-const non-assignable
  type are compile errors. This is enforced by a `static_assert` in the
  disabled overload.
- `structure_tie` on rvalue references is always a compile error.
- The interface assumes the type satisfies the aggregate requirements
  detectable by `detail::tie_as_tuple`. If the type is not reflectable,
  the behaviour is undefined.