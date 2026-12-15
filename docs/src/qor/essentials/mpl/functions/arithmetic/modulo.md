# modulo contract

Computes the remainder `A::value % B::value` at compile time and yields a new `integral_constant`. The result takes the sign of the dividend, as C++ integer remainder does. `B::value` must be non-zero: remainder by zero in a constant expression is ill-formed.

Provides the lazy form `mpl::modulo` — a continuation `C` (default `identity`) applied to the result through the nested alias `f` — and the eager form `mpl::eager::modulo`.