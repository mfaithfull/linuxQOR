# AdobeSymbolEncodingCodePage contract

AdobeSymbolEncoding over `char8_t`, following the shared single-byte code page
pattern: a byte-to-code-point table for `Decode` and a code-point-to-byte map
built from the inverted table for `Encode`, one unit per code point. The page is
stateless — no cross-call state, no framing.

IANA name: Adobe-Symbol-Encoding
MIME name: Adobe-Symbol-Encoding
Mib enum: `Mib::AdobeSymbolEncoding`
Aliases: `csHPPSMath`

The mapping comes from the Unicode public MAPPINGS source
(https://www.unicode.org/Public/MAPPINGS/VENDORS/ADOBE/symbol.txt), which is
**reversed** relative to Format A: field 1 is the Unicode value and field 2 the
Adobe Symbol Encoding code. The generator inverts it (see
`tables/adobesymbolencoding.md`). The source is **non-injective**: bytes
`0x20`, `0x44`, `0x57`, `0x6D` and `0xA4` each carry two Unicode values, so the
page records a **first-match `Decode` policy** — `Decode` of such a byte returns
the first Unicode value seen in the source, while `Encode` accepts *either*
value and yields the same byte. A second value of a multi-valued byte therefore
does not round-trip through `Encode`→`Decode`; this asymmetry is asserted, not
required to round-trip. Byte `0x00` has no source entry and stays unmapped:
`Encode` of U+0000 returns false and `Decode` of 0x00 returns U+0000 with one
unit consumed. 189 of 256 bytes are mapped from 194 source rows, and no Unicode
value appears twice, so the `Encode` map is unambiguous. The Symbol set is a
glyph set (Greek letters, math and Corporate Use Subarea characters), so its
golden vectors are glyph strings rather than Latin text.

`Encode` returns false for a code point the page does not map and writes
nothing; with no space available it also returns false. `Decode` maps every
byte through the table; with no input available it returns the sentinel 0xFFFD.