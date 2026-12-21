# CodePoint contract

`CodePoint` is a bare holder for a Unicode scalar value: a uint32 with value
accessors and the usual comparisons. It deliberately does not validate — a
`CodePoint` may hold a surrogate or a value above 0x10FFFF, and `UChar()`
hands back whatever uint32 it holds. Legality is enforced at the codec
boundary: every code page's `Encode` and `Decode` substitute the replacement
character for illegal values, so a `CodePoint` that reaches an encoder from
well-behaved sources is already legal.

The default constructor is deleted; a `CodePoint` always holds a value. The
header carries a note that it ought to live under unicode/ — the unicode
folder has its own codepoint header, and the duplication is unresolved.