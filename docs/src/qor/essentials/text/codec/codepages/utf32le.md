# UTF32LECodePage contract

UTF-32LE (Unicode TR #19) over `char32_t`: the full Unicode scalar space, one
32-bit unit per code point (UTF-32 carries scalar values directly, never
surrogate pairs). The page is stateless — encoding and decoding carry no
cross-call state.

`C` stays a code unit and the page stores native units: on a little-endian
host the buffer's bytes are the TR #19 little-endian stream, and the stored
unit is the scalar value itself (U+12345 → `0x00012345`, U+0000 →
`0x00000000`). The code-point round-trip is exact on any host.

`Encode` validates the Unicode scalar value (0x0000–0x10FFFF excluding the
surrogate range 0xD800–0xDFFF). Invalid scalar values — lone surrogate code
points and values above 0x10FFFF — encode as the replacement character
0xFFFD, not as a failure. `Encode` returns false when `space` is null or no
space remains.

`Decode` reads one native unit and validates it: a unit that is a surrogate
or above 0x10FFFF yields the sentinel 0xFFFD consuming one unit. With no
input (`chars` null or `available` zero) `Decode` returns 0xFFFD and leaves
`available` unchanged.

Registered as Mib 1019 (IANA UTF-32LE, alias `csUTF32LE`); the name and
MIME name are both `UTF-32LE`. Behaviourally identical to the platform-default
UTF32CodePage (Mib 1017) on a little-endian host; the byte-swapped sibling is
UTF32BECodePage (Mib 1018). The ISO 10646 name for the same 32-bit transform
is UCS4CodePage (Mib 1001).