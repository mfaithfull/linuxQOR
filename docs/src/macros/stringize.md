# stringize contract

`qor_pp_stringize(text)` turns its argument into a string literal: the argument is macro-expanded first, then the expanded text is quoted. This is what lets callers embed macro values — version numbers, identifiers — into generated string literals.

`qor_pp_quotify(text)` instead wraps its argument in single quotes by pasting quote tokens around it. `qor_pp_stringquote` is a chooser that aliases to `qor_pp_quotify` when the caller has defined `qor_pp_use_quotify` before inclusion, and to `qor_pp_stringize` otherwise.

The compiler-conditional spellings exist because MSVC and the Metrowerks compiler need the argument passed through an extra layer before it can be stringized; the caller-visible result is the same on every compiler.