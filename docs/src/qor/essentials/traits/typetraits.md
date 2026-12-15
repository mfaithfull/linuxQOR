# typetraits contract

`qor::mpl` type traits in `typetraits.h` are continuation-style
mirrors of the standard `<type_traits>` predicates. Each trait exposes
one member template `f`: for an input type `T` it computes the
standard-library answer and passes it to `C::template f`, where `C` is
a continuation (default `qor::mpl::identity`). The result type is
whatever the continuation produces — `bool_` for the predicates, the
standard result type for the transformation traits (`remove_cv`,
`add_const`, `rank`, ...). This lets the meta-programming layer compose
trait answers without materialising `std` types at each step.

## Guarantees

- Every predicate answers exactly the question its `std::` namesake
  asks; the mapping is one-to-one and the trait adds no judgement of
  its own.
- `is_instance_of_v<T, U>` is true exactly when `T` is an instantiation
  of the template `U`, for any arity of arguments.
- The transformation traits (`remove_cv`, `make_signed`, `decay`, ...)
  forward to the corresponding `std` trait and hand the result type to
  the continuation unchanged.

## What it assumes of callers

- The continuation `C` must itself provide a `template <typename> using
  f` that accepts the computed answer; `identity` passes it through.
- `is_final` uses the compiler intrinsic `__is_final` rather than
  `std::is_final`, so it is available only on toolchains that provide
  that intrinsic.