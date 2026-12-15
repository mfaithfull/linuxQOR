# decrement contract

Computes `A::value - 1` at compile time and yields a new `integral_constant`. Operands must be constant-like types exposing `static constexpr value` (`integral_constant`, `uint_`, `int_`, `bool_`).

Provides the lazy form `mpl::decrement` — a continuation `C` (default `identity`) applied to the result through the nested alias `f` — and the eager form `mpl::eager::decrement`.

The result type follows the operand type through the usual arithmetic conversions, so a `bool` operand yields an `int` constant. Unsigned operands wrap, which is defined; signed operands must not underflow — overflow is undefined behaviour and unchecked.