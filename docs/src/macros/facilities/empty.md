# empty contract

`qor_pp_empty()` expands to nothing. It gives callers an explicit empty argument where macro syntax requires an argument list to be well-formed: the library's own detail macros use it to pad invocations so the argument count stays valid.