# HPRoman8CodePage contract

hp-roman8 over `char8_t`, following the shared single-byte code page
pattern: a byte-to-code-point table for `Decode` and a code-point-to-byte map
built from it for `Encode`, one unit per code point. The page is stateless —
no cross-call state, no framing. The class and file stem stay enum-derived
ASCII (HPRoman8 / hproroman8); the registered name carries the IANA hyphen.

IANA name: hp-roman8
MIME name: hp-roman8
Mib enum: `Mib::HPRoman8`
Aliases: `roman8`, `r8`, `csHPRoman8`

The mapping table is generated from the icu-data UTR #22 characterMapping
XML source (charset/data/xml/glibc-HP_ROMAN8-2.1.2.xml, retrieved 25 Dec 2026)
under the recorded Unicode-3.0 licence check
(docs/src/qor/essentials/text/extracodecs/icu-data-licence-gate.md). The
source is glibc-derived (family F6, MIB 2004 — hp-roman8); icu-data also
carries an hpux-roma8 (HP-UX-derived) alternative for this character set,
recorded, not used. The source declares a single validity state starting at
0x00 and ending at 0xFF (single-byte). The source carries 255 one-to-one
assignments with no fallback or substitution elements; byte 0xFF has no source
entry and stays unmapped. The source defines byte 0x00 as U+0000, but
U+0000 collides with the zero unmapped marker, so byte 0x00 stays unmapped:
`Encode` of U+0000 returns false and `Decode` of 0x00 returns U+0000 with one
unit consumed. 254 of the 256 bytes are mapped and the mapped entries are
injective (distinct code points, no duplicates), so the round-trip is
byte-exact; the remaining 2 bytes (0x00, excluded by policy; 0xFF, no source
entry) stay unmapped. Sanity note (informational): the euro sign U+20AC is NOT
present — the source does not define it, and byte 0x80 maps to U+0080, not the
euro sign. The fetched file carries no licence or redistribution terms of its
own beyond the repository Unicode-3.0 licence; the glibc derivation and the
hpux-roma8 alternative are recorded as courtesy provenance notes on the
generated table.

`Encode` returns false for a code point the page does not map and writes
nothing; with no space available it also returns false (verified unmapped:
U+0000 and U+05D0). `Decode` maps every byte through the table; with no input
available it returns the sentinel 0xFFFD.