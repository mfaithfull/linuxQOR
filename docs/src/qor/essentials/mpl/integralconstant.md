# integralconstant contract

`integral_constant<T, val>` is the general integral-constant wrapper: any type
`T` and a constant `val`, exposed as `static constexpr T value`. It generalises
`bool_` and the `int_` wrappers to arbitrary integral types.

`eager::is_integral<T>` recognises these wrappers: it is true exactly when `T`
is an instantiation of `integral_constant`, and false for every other type. The
predicate resolves eagerly (no continuation) by matching the wrapper shape.