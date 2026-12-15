# logical_not contract

Negates the truthiness of `A::value` and yields a `bool_` constant (`true_` or `false_`): any non-zero value counts as true and yields false.

Provides the lazy form `mpl::logical_not` — a continuation `C` (default `identity`) applied to the result through the nested alias `f` — and the eager form `mpl::eager::logical_not`.

The same computation is provided under the name `invert` in `arithmetic/invert.h`.