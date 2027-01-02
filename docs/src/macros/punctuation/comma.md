# comma contract

`qor_pp_comma()` expands to a single comma token. It lets callers inject a separating comma into a macro invocation at a computed position in the argument list, which is how the library's detail macros keep invocations well-formed while building them up from pieces.