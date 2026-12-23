# ISOLatin13CodePage contract

ISO-8859-13 (isolatin13) over `char8_t`, following the shared single-byte code page pattern: a
byte-to-code-point table for `Decode` and a code-point-to-byte map built from
it for `Encode`, one unit per code point.

IANA name: ISO-8859-13
MIME name: ISO-8859-13
Mib enum: `Mib::ISOLatin13`
Aliases: `iso-ir-179`, `csISO885913`, `latin7`

The mapping table is generated from the Unicode public MAPPINGS source
(https://www.unicode.org/Public/MAPPINGS/ISO8859/8859-13.TXT) and carries its recorded licence check.

`Encode` returns false for a code point the page does not map and writes
nothing; with no space available it also returns false. `Decode` maps every
byte through the table; with no input available it returns the sentinel 0xFFFD.
