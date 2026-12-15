# UTF32CodePage contract

UTF-32 over `char32_t`. Exactly one unit per code point — the reference page
for validation semantics in the family.

Both directions enforce Unicode scalar legality: a value above 0x10FFFF or
inside the surrogate range is replaced with 0xFFFD on encode and on decode.
With no input available, `Decode` returns 0xFFFD without consuming. This is
the strictest page; the UTF-8 and UTF-16 pages follow the same replacement
policy at their own boundaries.