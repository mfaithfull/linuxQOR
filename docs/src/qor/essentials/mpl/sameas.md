# sameas contract

`same_as<M, C>` is a continuation predicate comparing a dynamic type against the
fixed type `M`: `same_as<M>::f<T>` yields `C::f<std::is_same<M, T>>`, and with
the default continuation `identity` it yields the raw `std::is_same<M, T>`.

It answers "is this type M", used wherever a predicate must be bound to a
specific type. It is distinct from `qor::mpl::is_same` in
`traits/typetraits.h`, which compares two dynamic types and threads a
continuation through the result.