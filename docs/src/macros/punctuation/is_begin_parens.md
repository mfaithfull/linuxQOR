# is_begin_parens contract

`qor_pp_is_begin_parens(param)` yields `1` when its argument begins with a parenthesis token and `0` when it does not; an empty argument yields `0`. It is the probe the variadic `qor_pp_is_empty` uses to tell an empty argument list from a parenthesised one.

The macro is defined only when the compiler is configured with variadic macro support (`qor_pp_variadics`), and the detection is built on the detail helpers in detail/is_begin_parens.hpp. The oldest MSVC versions whose variadic macros are not conforming take a single named parameter rather than `__VA_ARGS__`.