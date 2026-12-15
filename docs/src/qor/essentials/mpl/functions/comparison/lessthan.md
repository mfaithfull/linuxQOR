# less_than contract

Compares two compile-time constants and yields a `bool_` constant (`true_` or `false_`) that is `true` when the first is less than the second.

Provides the lazy form `mpl::less_than` — a continuation `C` (default `identity`) applied to the result through the nested alias `f` — and the eager form `mpl::less_than`.

Operands of mixed signedness undergo the usual arithmetic conversions before comparison, so a negative signed value is converted to a large unsigned value and loses the comparison. Operands should share signedness.