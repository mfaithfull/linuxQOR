# flow contract

`if_<P, TC, FC>` is a type-level conditional over a dynamic type pack. It
applies the predicate `P` to the pack, reads the predicate's result's nested
`::value`, and then applies `TC` to the pack if the value is true, or `FC` if
it is false.

The unselected branch is not instantiated: selection happens through base-class
inheritance, so only the chosen continuation is completed. The contract
assumes `P::f<Ts...>` yields a type with a nested `::value` convertible to
`bool` (such as `bool_`), and that `TC` and `FC` are metafunction classes.