# AdobeStandardEncodingCodePage contract

AdobeStandardEncoding over `char8_t`, following the shared single-byte code page
pattern: a byte-to-code-point table for `Decode` and a code-point-to-byte map
built from the inverted table for `Encode`, one unit per code point. The page is
stateless — no cross-call state, no framing.

IANA name: Adobe-Standard-Encoding
MIME name: Adobe-Standard-Encoding
Mib enum: `Mib::AdobeStandardEncoding`
Aliases: `csAdobeStandardEncoding`

The mapping comes from the Unicode public MAPPINGS source
(https://www.unicode.org/Public/MAPPINGS/VENDORS/ADOBE/stdenc.txt), which is
**reversed** relative to Format A: field 1 is the Unicode value and field 2 the
Adobe Standard Encoding code. The generator inverts it (see
`tables/adobestandardencoding.md`). The source is **non-injective**: bytes
`0x20`, `0x2D`, `0xA4`, `0xB4` and `0xC5` each carry two Unicode values, so the
page records a **first-match `Decode` policy** — `Decode` of such a byte returns
the first Unicode value seen in the source, while `Encode` accepts *either*
value and yields the same byte. A second value of a multi-valued byte therefore
does not round-trip through `Encode`→`Decode`; this asymmetry is asserted, not
required to round-trip. Byte `0x00` has no source entry and stays unmapped:
`Encode` of U+0000 returns false and `Decode` of 0x00 returns U+0000 with one
unit consumed. 149 of 256 bytes are mapped from 154 source rows, and no Unicode
value appears twice, so the `Encode` map is unambiguous.

`Encode` returns false for a code point the page does not map and writes
nothing; with no space available it also returns false. `Decode` maps every
byte through the table; with no input available it returns the sentinel 0xFFFD.