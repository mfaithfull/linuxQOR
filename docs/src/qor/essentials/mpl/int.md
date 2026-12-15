# int contract

`uint_<V>` and `int_<V>` wrap compile-time integers as types — `unsigned long
long` and `long long` respectively — exposing the value as
`static constexpr value`. The arithmetic and comparison metafunctions operate on
`::value`.

The contract is that the wrapped value is exactly `V` and the wrapper carries no
other state; which of the two to use follows the sign of the quantity being
modelled. Counts and sizes produced by the library are unsigned.