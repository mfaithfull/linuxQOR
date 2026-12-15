# divide contract

Computes `A::value / B::value` at compile time and yields a new `integral_constant`. Integer division truncates toward zero. `B::value` must be non-zero: division by zero in a constant expression is ill-formed.

Provides the lazy form `mpl::divide` — a continuation `C` (default `identity`) applied to the result through the nested alias `f` — and the eager form `mpl::eager::divide`.

Operands of mixed signedness undergo the usual arithmetic conversions, so a signed dividend paired with an unsigned divisor is evaluated in unsigned arithmetic.