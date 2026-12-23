# isolatin15.h contract

Generated ISO-8859-15 byte-to-code-point table for ISOLatin15CodePage.
Never hand-edited; regenerate with tools/codepage-tables from
`8859-15.TXT` (Unicode public MAPPINGS source).

The table is total over the 256-byte range and injective: every byte maps to
a distinct code point, so encode/decode round-trips exactly and no
first-match asymmetry arises. The seven Latin-9 replacements sit at 0xA4 (€),
0xA6/0xA8 (Š/š), 0xB4/0xB8 (Ž/ž), 0xBC/0xBD (Œ/œ).

Included by exactly one translation unit — isolatin15.cpp.