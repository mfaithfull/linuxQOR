# bool contract

`bool_<Value>` wraps a compile-time boolean as a type, exposing it as
`static constexpr bool value`. `true_` and `false_` are the library's canonical
boolean result types.

Predicates resolve to these types, so a caller reads a result with `::value`
without depending on `std::bool_constant`, and the wrapper also lets the boolean
pass as a type in template arguments. The contract is that `value` is exactly
`Value` and the type carries no other state.