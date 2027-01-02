# cat contract

`qor_pp_cat(a, b)` concatenates its two arguments into a single token. The arguments are macro-expanded before the paste, so callers can build identifiers from macro parameters; this is the token-splicing primitive the rest of the library is built on. Nothing validates that the pasted result forms a legal identifier — that is the caller's responsibility.

The public spelling is `qor_pp_cat`. The helper macros it expands through are an implementation detail and may change without notice.