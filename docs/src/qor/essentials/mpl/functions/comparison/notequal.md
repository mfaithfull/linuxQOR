# not_equal contract

Compares two compile-time constants and yields a `bool_` constant (`true_` or `false_`) that is `true` when the two differ.

Provides the lazy form `mpl::not_equal` — a continuation `C` (default `identity`) applied to the result through the nested alias `f` — and the eager form `mpl::eager::not_equal`.

Operands of mixed signedness undergo the usual arithmetic conversions before comparison, so a negative signed value can compare unequal to the unsigned value it converts to. Operands should share signedness.