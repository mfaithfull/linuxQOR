# ebcdicfisea.h contract

Generated EBCDIC-FI-SE-A byte-to-code-point table for EBCDICFISEACodePage.
Never hand-edited; regenerate with
`tools/codepage-tables/gen_codepage_tables.py --family ebcdicfisea` from
`glibc-EBCDIC_FI_SE_A-2.1.2.xml` (icu-data UTR #22 characterMapping,
charset/data/xml — the glibc-derived source).

The table covers the 256-byte range; zero marks an unmapped byte. Byte 0x00
is left unmapped even though the source defines it as U+0000, because
U+0000 collides with the zero unmapped marker — NUL stays unmapped. 154
of the 256 bytes are mapped and injective (distinct code points, no
duplicates), so no first-match asymmetry arises and the round-trip is
byte-exact; the remaining 102 bytes carry no table entry — byte 0x00 (excluded
by policy) plus 101 bytes the source defines no assignment for.
Only the one-to-one `<a u="XXXX" b="XX"/>` assignments are used; the source
carries no fallback or substitution elements.

Included by exactly one translation unit — ebcdicfisea.cpp.