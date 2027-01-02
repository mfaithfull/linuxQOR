# is_empty_variadic contract

The variadic implementation of `qor_pp_is_empty`, selected when `qor_pp_variadics` is set. It tests whether the incoming arguments begin with a parenthesis — via `qor_pp_is_begin_parens` — and treats a list that does not begin with one as empty; the boolean is produced through the detail helpers in facilities/detail/is_empty.hpp.

This header defines `qor_pp_is_empty` only under variadic support; compilers without it get the inherited implementation from facilities/is_empty.hpp instead, so the two spellings are mutually exclusive and the public result is identical. The oldest MSVC versions whose variadic macros are not conforming take a single named parameter rather than `__VA_ARGS__`.