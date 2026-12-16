# ISOLatin2CodePage contract

ISO 8859-2 (Central European) over `char8_t`, following the shared
single-byte code page pattern: a code-point-to-byte map for `Encode` and a
byte-to-code-point table for `Decode`, one unit per code point.

`Encode` falls back to byte 0xFF for a code point the page does not map;
`Decode` maps every byte through the table, which covers the whole range.
With no input available, `Decode` returns the sentinel 255 and leaves
`available` unchanged.

The mapping tables are the authoritative character set for the page; the
ISO 8859-2 repertoire (Latin-2 accented letters plus the C0/C1 controls) is
what distinguishes this page from ISO 8859-1.