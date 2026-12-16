# UTF16CodePage contract

UTF-16 over `char16_t`. One or two units per code point.

`Encode` writes a single unit for code points in the basic multilingual plane
and a surrogate pair for astral code points, splitting the 20-bit value above
0x10000 into a high and a low surrogate. Lone surrogate code points are not
valid scalar values and must not be written as-is.

`Decode` combines a high surrogate with a following low surrogate into the
astral code point. A high surrogate that is not followed by a low surrogate is
not decoded to a value of its own: the page consumes the single unit and yields
the replacement character, because the shifted high value would be a surrogate
code point rather than a scalar value. An unpaired low surrogate, malformed or
empty input likewise yields 0xFFFD.

The surrogate arithmetic is exact only when the input pairs are well-formed;
the page does not range-check the decoded result. Consumers that need strict
Unicode must validate after decode.

`ToUtf16(const std::u32string&)` and `FromUtf16(const std::u16string&)` are the
std-string mirrors of the UTF-8 pair (`ToUtf8`/`FromUtf8`), declared with
`qor_pp_module_interface` and defined against a function-local
`UTF16CodePage`. `ToUtf16` encodes each code point, writing a surrogate pair for
astral values; `FromUtf16` decodes through the page, so a lone surrogate becomes
U+FFFD under the same substitution rule as `Decode`. UTF-32 needs no helper —
`std::u32string` is already the code-point form, so a helper would be identity.