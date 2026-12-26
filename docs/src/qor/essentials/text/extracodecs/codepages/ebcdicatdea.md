# EBCDICATDEACodePage contract

EBCDIC-AT-DE-A over `char8_t`, following the shared single-byte code page
pattern: a byte-to-code-point table for `Decode` and a code-point-to-byte map
built from it for `Encode`, one unit per code point. The page is stateless —
no cross-call state, no framing. The IANA name carries hyphens; the class and
file stem stay enum-derived ASCII (EBCDICATDEA / ebcdicatdea), with the hyphen
living only in the registered name string.

IANA name: EBCDIC-AT-DE-A
MIME name: EBCDIC-AT-DE-A
Mib enum: `Mib::EBCDICATDEA`
Aliases: `csEBCDICATDEA`

The mapping table is generated from the icu-data UTR #22 characterMapping
source (charset/data/xml/glibc-EBCDIC_AT_DE_A-2.1.2.xml, retrieved 25 Dec 2026)
under the recorded Unicode-3.0 licence check
(docs/src/qor/essentials/text/extracodecs/icu-data-licence-gate.md). The
source defines byte 0x00 as U+0000, but U+0000 collides with the zero
unmapped marker, so byte 0x00 stays unmapped: `Encode` of U+0000 returns
false and `Decode` of 0x00 returns U+0000 with one unit consumed. 154
of the 256 bytes are mapped and the mapped entries are injective
(distinct code points, no duplicates), so the round-trip is byte-exact; the
remaining 102 bytes carry no table entry and stay unmapped — byte 0x00 (excluded
by policy) plus 101 bytes the source defines no assignment for. The source
carries no fallback or substitution elements.

`Encode` returns false for a code point the page does not map and writes
nothing; with no space available it also returns false. `Decode` maps every
byte through the table; with no input available it returns the sentinel
0xFFFD.