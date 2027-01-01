# detail/sequence_tuple.h contract

A tuple that stores its values in a supplied member order, used as the
internal representation of an aggregate's fields.

## Guarantees

- `base_from_member<N, T>` holds a single value of type `T` at index `N`.
- `tuple_base<index_sequence<I...>, Tail...>` inherits from
  `base_from_member<I, Tail>...`, giving each value a distinct base class
  and a unique index.
- `get<N>(t)` returns a reference to the value at index `N`. Overloads
  exist for const, volatile, const volatile, and rvalue references.
  Out-of-bounds access is a `static_assert` failure.
- `get_by_type_impl<T, N>(t)` returns a reference to the value of type `T`
  at index `N`. This is used for type-based field lookup.
- `tuple<Values...>` inherits from `tuple_base` and provides `size()` and
  `empty()`.
- `tuple_element<I, T>` resolves to the type of the field at index `I`.
- `make_sequence_tuple(args...)` constructs a `tuple` from the arguments.

## Assumptions

- The default constructor and copy/move constructors are defaulted without
  `noexcept` to avoid clang errors about exception specification mismatches.
- The value constructor is `noexcept` because it only initialises base
  classes from forwarded arguments.