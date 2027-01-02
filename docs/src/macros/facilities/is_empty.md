# is_empty contract

`qor_pp_is_empty(x)` yields the token `1` when its argument list is empty and `0` when it is not. It is the compile-time test for "did the caller pass anything", which the module-interface macros in src/configuration rest on.

When the compiler is configured with variadic macro support the variadic implementation is used; otherwise the inherited non-variadic implementation is selected from the configuration flags. The result is `1`/`0` either way, so callers need not care which path is active. The non-variadic fallback is inherited from the Boost original and assumes the tuple, identity and split facilities are available; it is only expected to work where they are.