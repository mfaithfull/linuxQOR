# logical_or contract

Combines two compile-time constants with logical OR and yields a `bool_` constant (`true_` or `false_`). Any non-zero operand value counts as true.

Provides the lazy form `mpl::logical_or` — a continuation `C` (default `identity`) applied to the result through the nested alias `f` — and the eager form `mpl::eager::logical_or`.