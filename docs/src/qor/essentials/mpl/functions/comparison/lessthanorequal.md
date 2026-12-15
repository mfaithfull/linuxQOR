# less_than_or_equal contract

Compares two compile-time constants and yields a `bool_` constant (`true_` or `false_`) that is `true` when the first is less than or equal to the second.

Provides the lazy form `mpl::less_than_or_equal` — a continuation `C` (default `identity`) applied to the result through the nested alias `f` — and the eager form `mpl::eager::less_than_or_equal`.

Operands of mixed signedness undergo the usual arithmetic conversions before comparison, so a negative signed value is converted to a large unsigned value and loses the comparison. Operands should share signedness.