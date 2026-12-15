# bitwise_shr contract

Computes `A::value >> B::value` at compile time and yields a new `integral_constant`. The result type is the promoted type of the left operand. Unsigned operands shift logically; a negative signed operand shifts arithmetically (sign-preserving) as C++20 defines.

Provides the lazy form `mpl::bitwise_shr` — a continuation `C` (default `identity`) applied to the result through the nested alias `f` — and the eager form `mpl::eager::bitwise_shr`.

The shift count must lie in `[0, width of the promoted left operand)`; anything else is undefined behaviour and unchecked.