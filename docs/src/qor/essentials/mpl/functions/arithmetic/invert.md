# invert contract

Inverts the truthiness of `A::value`: it yields a `true` constant when the operand value is zero and a `false` constant otherwise. The result is always a `bool`-typed constant, whatever the operand type.

This is logical inversion, not bitwise complement; bitwise complement is provided by `bitwise/bitwisecomplement.h`. The computation is the same as `logical/logicalnot.h`, which spells it for `bool_` constants.

Provides the lazy form `mpl::invert` — a continuation `C` (default `identity`) applied to the result through the nested alias `f` — and the eager form `mpl::eager::invert`.