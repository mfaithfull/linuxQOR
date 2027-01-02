# unref contract

`qor_pp_unref` through `qor_pp_unref11` parenthesise their arguments and separate them with semicolons. The purpose is to mark variables as referenced where conditional compilation may otherwise leave them unused, suppressing unused-variable warnings without changing program behaviour: each parenthesised name still counts as a use of the variable.

The arity is fixed by the spelling — one macro per argument count, up to eleven. The expansion is a sequence of parenthesised names, so it is used in statement position inside a function body.