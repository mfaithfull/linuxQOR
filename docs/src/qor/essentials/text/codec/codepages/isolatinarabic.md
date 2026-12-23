# ISOLatinArabicCodePage contract

ISO-8859-6 (isolatinarabic) over `char8_t`, following the shared single-byte code page pattern: a
byte-to-code-point table for `Decode` and a code-point-to-byte map built from
it for `Encode`, one unit per code point.

IANA name: ISO-8859-6
MIME name: ISO-8859-6
Mib enum: `Mib::ISOLatinArabic`
Aliases: `iso-ir-89`, `csISO88596`, `latin6`, `l6`

The mapping table is generated from the Unicode public MAPPINGS source
(https://www.unicode.org/Public/MAPPINGS/ISO8859/8859-6.TXT) and carries its recorded licence check.

`Encode` returns false for a code point the page does not map and writes
nothing; with no space available it also returns false. `Decode` maps every
byte through the table; with no input available it returns the sentinel 0xFFFD.
