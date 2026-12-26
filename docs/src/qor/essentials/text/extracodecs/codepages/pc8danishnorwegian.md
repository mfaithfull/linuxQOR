# PC8DanishNorwegianCodePage contract

PC8-Danish-Norwegian (PCL Symbol Set id 11U) over `char8_t`, following the
shared single-byte code page pattern: a byte-to-code-point table for
`Decode` and a code-point-to-byte map built from it for `Encode`, one unit
per code point. The page is stateless — no cross-call state, no framing.

IANA name: PC8-Danish-Norwegian
MIME name: PC8-Danish-Norwegian
Mib enum: `Mib::PC8DanishNorwegian`
Aliases: `csPC8DanishNorwegian`

Shared table: this page has no table of its own. It includes the SAME
generated `tables/ibm865.h` as IBM865CodePage — MIB 2012 and MIB 2052 are
registry twins over one CP865.TXT-derived table, each registration with its
own Mib, name and aliases. There is deliberately no second CP865 family in
the generator; see `tables/ibm865.md` for the table contract.

The table is generated from the Unicode public MAPPINGS source
(https://www.unicode.org/Public/MAPPINGS/VENDORS/MICSFT/PC/CP865.TXT) and
carries its recorded licence check. Byte 0x00 stays unmapped (U+0000
collides with the zero unmapped marker); the remaining 255 entries are
injective, so the round-trip is byte-exact.

`Encode` returns false for a code point the page does not map and writes
nothing; with no space available it also returns false. `Decode` maps every
byte through the table; with no input available it returns the sentinel
0xFFFD.