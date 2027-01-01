# functors.h contract

Standard-library-like functors for aggregates. Provides `equal_to`,
`not_equal`, `greater`, `less`, `greater_equal`, `less_equal`, and `hash`
in namespace `qor::reflection`.

## Guarantees

- Each comparison functor (`equal_to<T>`, `not_equal<T>`, etc.) has an
  `operator()` that delegates to the corresponding `qor::reflection::*`
  function from `ops.h`.
- The `<void>` specialisations of each comparison functor are transparent:
  they accept two different types and carry `is_transparent` as a member
  typedef. This allows use as comparator in associative containers with
  heterogeneous lookup.
- `hash<T>` delegates to `qor::reflection::hash_value`.

## Assumptions

- The functors are stateless and trivially copyable.
- They assume the types they operate on are reflectable aggregates, or
  have their own comparison operators (since `ops.h` falls through to
  the type's own operator when available).