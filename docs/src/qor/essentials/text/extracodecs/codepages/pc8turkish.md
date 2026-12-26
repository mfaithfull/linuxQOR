# PC8TurkishCodePage contract

PC8-Turkish (PCL Symbol Set id 9T) over `char8_t`, following the shared
single-byte code page pattern: a byte-to-code-point table for `Decode` and a
code-point-to-byte map built from it for `Encode`, one unit per code point.
The page is stateless — no cross-call state, no framing.

IANA name: PC8-Turkish
MIME name: PC8-Turkish
Mib enum: `Mib::PC8Turkish`
Aliases: `csPC8Turkish`

Shared table: this page has no table of its own. It includes the SAME
generated `tables/ibm857.h` as IBM857CodePage — MIB 2014 and MIB 2047 are
registry twins over one CP857.TXT-derived table, each registration with its
own Mib, name and aliases. There is deliberately no second CP857 family in
the generator; see `tables/ibm857.md` for the table contract.

The table is generated from the Unicode public MAPPINGS source
(https://www.unicode.org/Public/MAPPINGS/VENDORS/MICSFT/PC/CP857.TXT) and
carries its recorded licence check. Byte 0x00 stays unmapped (U+0000
collides with the zero unmapped marker); bytes 0xD5, 0xE7 and 0xF2 are
UNDEFINED in the source and stay unmapped; the remaining 252 entries are
injective, so the round-trip is byte-exact.

`Encode` returns false for a code point the page does not map and writes
nothing; with no space available it also returns false. `Decode` maps every
byte through the table; with no input available it returns the sentinel
0xFFFD.