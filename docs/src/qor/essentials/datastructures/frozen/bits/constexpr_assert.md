# frozen bits constexpr_assert contract

Derived from the Frozen library by QuarksLab (Apache-2.0, attribution
kept after the QOR header). `constexpr_assert(cond, msg)` evaluates
`cond` and, on failure, calls the no-op `constexpr_assert_failed()`;
the message argument is discarded.

In constant evaluation a failed condition makes the enclosing
expression ill-formed, so the macro turns a runtime-style assertion
into a compile-time one wherever it is used in a constexpr context —
which is how the frozen containers reject malformed input (for example
a wrong-sized initializer list or duplicate perfect-hash keys). In a
runtime context the failure is silent.