# UTF8CodePage contract

UTF-8 over `char8_t`, Mib::UTF8 — the encoding `UTF8String` stores and the
one `AbstractString` resolves for char8_t text. Sequence lengths come from
the lead-byte table in utf8table.h; this page and the UTF-8 iterators share
that table as the authority on how long a sequence is.

## Encode

Writes one to four bytes according to the code point's range, advancing
`space` and decrementing `available` by the length written. Surrogate code
points and values above 0x10FFFF are replaced with U+FFFD before writing.
`Encode` returns false only when there is no space at all; it does not check
that `available` covers the whole sequence, so the caller must supply space
for the full encoded form — the string layer always does, with scratch of
`kMaxCodeUnitsPerCodePoint` units.

## Decode

Consumes one code point per call: reads the lead byte, takes its sequence
length from the table, and consumes the continuation bytes that follow.
Malformed input is replaced with U+FFFD, never thrown: continuation bytes in
lead position, 0xFE/0xFF leads, overlong forms (checked against a per-length
minimum), surrogate encodings, and values above 0x10FFFF all become the
replacement. Legacy five- and six-byte leads are consumed and rejected.

The sequence is read by its table-declared length, not bounded by
`available`: a truncated sequence near the end of input reads past the
available count. Callers must either guarantee the full sequence is present
or pre-check the lead byte against the remaining length, as `FromUtf8` does.
`available` is decremented by one per call — one code point — regardless of
how many bytes the sequence occupied.

## Free converters

`ToUtf8` encodes a u32string into a std::string of UTF-8 bytes; `FromUtf8`
decodes UTF-8 bytes into a u32string, pre-checking each lead byte against the
remaining length and substituting per skipped byte on truncation. Both hold a
function-local page instance. `charset_of<Mib::UTF8>` resolves to this page.