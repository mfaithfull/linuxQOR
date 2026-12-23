# Windows1255CodePage contract

windows-1255 (windows1255) over `char8_t`, following the shared single-byte code page pattern: a
byte-to-code-point table for `Decode` and a code-point-to-byte map built from
it for `Encode`, one unit per code point.

IANA name: windows-1255
MIME name: windows-1255
Mib enum: `Mib::Windows1255`
Aliases: `cp1255`, `MS_HEBREW`

The mapping table is generated from the source (https://encoding.spec.whatwg.org/index-windows-1255.txt) and carries its recorded licence check.

`Encode` returns false for a code point the page does not map and writes
nothing; with no space available it also returns false. `Decode` maps every
byte through the table; with no input available it returns the sentinel 0xFFFD.
