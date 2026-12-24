# UTF16BECodePage contract

UTF-16BE (RFC 2781) over `char16_t`: the full Unicode scalar space, with
surrogate pairs for astral values. The page is stateless — encoding and
decoding carry no cross-call state.

`C` stays a code unit (never the octet), so endianness is handled inside the
page: every unit written is byte-swapped and every unit read is un-swapped,
unconditionally (host-independent at the code-unit level). On a
little-endian host the buffer's bytes are the RFC 2781 big-endian stream;
the code-point round-trip is exact on any host. The byte-level wire order of
a code-unit buffer is inherently host-ordered — the accepted consequence of
keeping `C` a code unit. Pair composition applies to the un-swapped units
before swapping.

`Encode` serialises a BMP code point as one swapped unit; an astral code
point as the RFC 2781 surrogate pair, each half swapped (U+12345 → units
`0x08D8`, `0x45DF`, the byte-swaps of D808/DF45; U+00A9 → `0xA900`).
Invalid scalar values — lone surrogate code points and values above
0x10FFFF — encode as the replacement character 0xFFFD, stored byte-swapped
(`0xFDFF`), not as a failure. `Encode` returns false when `space` is null
or fewer than the units required of space.

`Decode` un-swaps each unit before interpreting it: a high half followed by
a low half composes the pair and consumes two units; a lone half (or a high
half not followed by a low half) yields the sentinel 0xFFFD consuming one
unit. With no input (`chars` null or `available` zero) `Decode` returns
0xFFFD and leaves `available` unchanged.

Registered as Mib 1013 (IANA UTF-16BE, alias `csUTF16BE`); the name and
MIME name are both `UTF-16BE`. The LE sibling is UTF16LECodePage (Mib 1014,
native units); the BOM-less platform-default UTF-16 is UTF16CodePage
(Mib 1015). None of the five implemented Class U pages is modified by this
codec.