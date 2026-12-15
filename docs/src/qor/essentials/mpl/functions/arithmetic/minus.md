# minus contract

Computes `A::value - B::value` at compile time and yields a new `integral_constant`. Operands must be constant-like types exposing `static constexpr value`.

Provides the lazy form `mpl::minus` — a continuation `C` (default `identity`) applied to the result through the nested alias `f` — and the eager form `mpl::eager::minus`.

Operands of mixed signedness undergo the usual arithmetic conversions, so the result may be unsigned and wrap rather than go negative. Signed operands must not underflow — underflow is undefined behaviour and unchecked.