# ISOLatinGreekCodePage contract

ISO-8859-7 (isolatingreek) over `char8_t`, following the shared single-byte code page pattern: a
byte-to-code-point table for `Decode` and a code-point-to-byte map built from
it for `Encode`, one unit per code point.

IANA name: ISO-8859-7
MIME name: ISO-8859-7
Mib enum: `Mib::ISOLatinGreek`
Aliases: `iso-ir-126`, `csISO88597`, `latin7`, `l7`, `elot`

The mapping table is generated from the Unicode public MAPPINGS source
(https://www.unicode.org/Public/MAPPINGS/ISO8859/8859-7.TXT) and carries its recorded licence check.

`Encode` returns false for a code point the page does not map and writes
nothing; with no space available it also returns false. `Decode` maps every
byte through the table; with no input available it returns the sentinel 0xFFFD.
