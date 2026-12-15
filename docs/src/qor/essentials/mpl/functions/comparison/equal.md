# equal contract

Compares two compile-time constants for equality and yields a `bool_` constant (`true_` or `false_`).

Provides the lazy form `mpl::equal` — a continuation `C` (default `identity`) applied to the result through the nested alias `f` — and the eager form `mpl::eager::equal`.

Operands of mixed signedness undergo the usual arithmetic conversions before comparison, so a negative signed value can compare equal to a large unsigned one. Operands should share signedness.