# bool contract

`qor_pp_bool(x)` normalises a numeric token to a boolean: zero yields the token `0`, any other value the table covers yields the token `1`. The argument must be a numeric literal token, or a macro expanding to one, within the range of decimal values the table defines; anything else does not compile.

This normalisation is what allows `qor_pp_if` to accept "anything nonzero" as true while still selecting a branch through token pasting, which needs an exact `0` or `1`.