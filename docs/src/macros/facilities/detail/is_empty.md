# is_empty detail contract

Internal machinery behind the variadic `qor_pp_is_empty`. It probes whether an argument list begins with a parenthesis, through `qor_pp_is_begin_parens`, and turns that probe into a boolean with `qor_pp_detail_is_empty_iif`, which also carries the spelling for the oldest MSVC versions whose variadic macros are not conforming.

Every name defined here is prefixed `qor_pp_detail_`: these are implementation details of facilities/is_empty.hpp and may change without notice. Callers use `qor_pp_is_empty`; they never include this header directly.