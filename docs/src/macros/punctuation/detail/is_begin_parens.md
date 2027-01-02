# is_begin_parens detail contract

Internal machinery behind `qor_pp_is_begin_parens`: it applies a variadic probe to the incoming arguments and pastes the result onto a marker name, then splits the pair to recover `1` when the arguments begin with a parenthesis and `0` when they do not.

Every name defined here is prefixed `qor_pp_detail_`: these are implementation details of punctuation/is_begin_parens.hpp and may change without notice. Callers use `qor_pp_is_begin_parens`; they never include this header directly.