# conditional contract

`conditional<B>` is a compile-time branch: `conditional<true>::f<A, B>` yields
`A`, `conditional<false>::f<A, B>` yields `B`. The primary template is only
declared, so any value other than true or false fails to compile rather than
silently choosing an arm.

It is the type-level if the rest of the library builds on: predicates produce
`bool_` results and `conditional` selects between two types based on such a
value.