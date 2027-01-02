# if contract

`qor_pp_if(cond, t, f)` selects `t` when `cond` is true and `f` otherwise, at preprocessing time. `cond` is normalised through `qor_pp_bool` first, so it must be a numeric token — or a macro expanding to one — within the range `qor_pp_bool` covers; zero takes the false branch, anything else takes the true branch.

The selection is built on `qor_pp_iif`; some compiler families need the condition passed through an extra layer before the selector token can be pasted. The caller-visible result is the same regardless of which spelling is selected.