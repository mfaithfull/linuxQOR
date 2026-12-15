# greater_than contract

Compares two compile-time constants and yields a `bool_` constant (`true_` or `false_`) that is `true` when the first is greater than the second.

Provides the lazy form `mpl::greater_than` — a continuation `C` (default `identity`) applied to the result through the nested alias `f` — and the eager form `mpl::eager::greater_than`.

Operands of mixed signedness undergo the usual arithmetic conversions before comparison, so a negative signed value can compare greater than a large unsigned one. Operands should share signedness.