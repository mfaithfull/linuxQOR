# Windows1252CodePage contract

windows-1252 (windows1252) over `char8_t`, following the shared single-byte code page pattern: a
byte-to-code-point table for `Decode` and a code-point-to-byte map built from
it for `Encode`, one unit per code point.

IANA name: windows-1252
MIME name: windows-1252
Mib enum: `Mib::Windows1252`
Aliases: `cp1252`, `MS_ANSI`

The mapping table is generated from the source (https://encoding.spec.whatwg.org/index-windows-1252.txt) and carries its recorded licence check.

`Encode` returns false for a code point the page does not map and writes
nothing; with no space available it also returns false. `Decode` maps every
byte through the table; with no input available it returns the sentinel 0xFFFD.
