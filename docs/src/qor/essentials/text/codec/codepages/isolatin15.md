# ISOLatin15CodePage contract

ISO/IEC 8859-15:1999 (Latin-9) over `char8_t`, following the shared
single-byte code page pattern: a byte-to-code-point table for `Decode` and a
code-point-to-byte map built from it for `Encode`, one unit per code point.

The mapping table is generated (tools/codepage-tables; the generated header
carries the Unicode public MAPPINGS source and its recorded licence check).
It is total over the byte range and injective, so every mapped byte
re-encodes to itself and no first-match asymmetry arises.

`Encode` returns false for a code point the page does not map (CP-5) and
writes nothing; with no space available it also returns false. `Decode` maps
every byte through the table, which covers the whole range; with no input
available it returns the sentinel 0xFFFD and leaves `available` unchanged.

ISO 8859-15 differs from ISO 8859-1 in 28 positions, most visibly the seven
replacements — euro sign, Š/š, Ž/ž, Œ/œ — that identify the page.