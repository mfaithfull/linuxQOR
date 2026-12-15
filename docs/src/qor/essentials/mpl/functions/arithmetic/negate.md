# negate contract

Computes `-A::value` at compile time and yields a new `integral_constant`. Unsigned operands negate by wrapping, which is defined; signed operands must not overflow the negation — overflow is undefined behaviour and unchecked.

Provides the lazy form `mpl::negate` — a continuation `C` (default `identity`) applied to the result through the nested alias `f` — and the eager form `mpl::eager::negate`.