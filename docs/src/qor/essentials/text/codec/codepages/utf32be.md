# UTF32BECodePage contract

UTF-32BE (Unicode TR #19) over `char32_t`: the full Unicode scalar space, one
32-bit unit per code point (UTF-32 carries scalar values directly, never
surrogate pairs). The page is stateless — encoding and decoding carry no
cross-call state.

`C` stays a code unit (never the octet), so endianness is handled inside the
page: every unit written is byte-swapped and every unit read is un-swapped,
unconditionally (host-independent at the code-unit level). On a
little-endian host the buffer's bytes are the TR #19 big-endian stream; the
code-point round-trip is exact on any host. The byte-level wire order of a
code-unit buffer is inherently host-ordered — the accepted consequence of
keeping `C` a code unit.

`Encode` validates the Unicode scalar value (0x0000–0x10FFFF excluding the
surrogate range 0xD800–0xDFFF) and stores the byte-swapped unit: U+12345 →
`0x45230100`, U+0000 → `0x00000000`. Invalid scalar values — lone surrogate
code points and values above 0x10FFFF — encode as the replacement character
0xFFFD, stored byte-swapped (`0xFDFF0000`), not as a failure. `Encode`
returns false when `space` is null or no space remains.

`Decode` un-swaps each unit before validating it: a unit whose un-swapped
value is a surrogate or above 0x10FFFF yields the sentinel 0xFFFD consuming
one unit. With no input (`chars` null or `available` zero) `Decode` returns
0xFFFD and leaves `available` unchanged.

Registered as Mib 1018 (IANA UTF-32BE, alias `csUTF32BE`); the name and
MIME name are both `UTF-32BE`. The LE sibling is UTF32LECodePage (Mib 1019,
native units); the platform-default UTF-32 is UTF32CodePage (Mib 1017). The
ISO 10646 name for the same 32-bit transform is UCS4CodePage (Mib 1001).