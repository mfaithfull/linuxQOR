# min contract

Returns the smaller of two compile-time constants. The result is one of the two operand types, unchanged — nothing is recomputed, so the operand's value type is preserved.

Provides the lazy form `mpl::min` — a continuation `C` (default `identity`) applied to the result through the nested alias `f` — and the eager form `mpl::eager::min`.

Operands of mixed signedness undergo the usual arithmetic conversions before comparison: a negative signed value is converted to a large unsigned value and loses the comparison, so the unsigned operand can be reported as the smaller. Operands should share signedness, or both be non-negative.