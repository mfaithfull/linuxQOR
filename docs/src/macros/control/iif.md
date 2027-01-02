# iif contract

`qor_pp_iif(bit, t, f)` selects `t` when `bit` is the token `1` and `f` when `bit` is the token `0`. The selector must be exactly `0` or `1`: it is pasted into the name of the selecting macro, so any other value fails to compile rather than selecting a branch.

The selection works by token pasting into `qor_pp_iif_0` / `qor_pp_iif_1`, with a deferred-expansion layer on compilers that need it. `qor_pp_if` is the caller-facing form; `qor_pp_iif` is what it rests on and is used directly where the caller already holds a boolean token.