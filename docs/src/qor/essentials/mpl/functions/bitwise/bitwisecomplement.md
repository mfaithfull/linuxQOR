# bitwise_complement contract

Computes `~A::value` at compile time and yields a new `integral_constant`. The result type is the promoted type of the operand.

Provides the lazy form `mpl::bitwise_complement` — a continuation `C` (default `identity`) applied to the result through the nested alias `f` — and the eager form `mpl::eager::bitwise_complement`.

This is the bitwise inversion of a numeric constant; the truthiness inversion used for conditions is `logical/logicalnot.h`.