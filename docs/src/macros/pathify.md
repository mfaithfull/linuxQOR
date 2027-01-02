# pathify contract

`qor_pp_pathify` through `qor_pp_pathify7` join their arguments with `/` separators and yield the result as a string literal. The fragments are macro-expanded before stringizing, so callers can pass macro parameters and get their values embedded in the string — the typical use is building a path or qualified name from compile-time fragments.

The arity is fixed by the spelling: there is one macro per argument count, from two fragments up to seven, and the `/` separators are placed literally between the parameters.