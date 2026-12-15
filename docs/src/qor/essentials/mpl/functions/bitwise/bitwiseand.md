# bitwise_and contract

Computes `A::value & B::value` at compile time and yields a new `integral_constant`. The result type is the common type of the two operands after the usual arithmetic conversions.

Provides the lazy form `mpl::bitwise_and` — a continuation `C` (default `identity`) applied to the result through the nested alias `f` — and the eager form `mpl::eager::bitwise_and`.