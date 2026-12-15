# UTF16CodePage contract

UTF-16 over `char16_t`. One or two units per code point.

`Encode` writes a single unit for code points in the basic multilingual plane
and a surrogate pair for astral code points, splitting the 20-bit value above
0x10000 into a high and a low surrogate. Lone surrogate code points are not
valid scalar values and must not be written as-is.

`Decode` combines a high surrogate with a following low surrogate into the
astral code point. An unpaired high surrogate is tolerated rather than
rejected, for compatibility with Windows text that emits them, yielding the
shifted high value rather than the replacement character. Malformed or empty
input yields 0xFFFD.

The surrogate arithmetic is exact only when the input pairs are well-formed:
a high surrogate not followed by a low surrogate produces a value outside the
legal scalar range, and the page does not range-check the decoded result.
Consumers that need strict Unicode must validate after decode.