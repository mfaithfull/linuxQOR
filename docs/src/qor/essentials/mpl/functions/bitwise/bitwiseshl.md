# bitwise_shl contract

Computes `A::value << B::value` at compile time and yields a new `integral_constant`. The result type is the promoted type of the left operand.

Provides the lazy form `mpl::bitwise_shl` — a continuation `C` (default `identity`) applied to the result through the nested alias `f` — and the eager form `mpl::eager::bitwise_shl`.

The shift count must lie in `[0, width of the promoted left operand)` and the left operand must be non-negative; anything else is undefined behaviour and unchecked.