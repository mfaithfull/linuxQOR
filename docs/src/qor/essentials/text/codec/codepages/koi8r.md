# KOI8RCodePage contract

KOI8-R (koi8r) over `char8_t`, following the shared single-byte code page pattern: a
byte-to-code-point table for `Decode` and a code-point-to-byte map built from
it for `Encode`, one unit per code point.

IANA name: KOI8-R
MIME name: KOI8-R
Mib enum: `Mib::KOI8R`
Aliases: `csKOI8R`, `koi8-r`

The mapping table is generated from the source (https://encoding.spec.whatwg.org/index-koi8-r.txt) and carries its recorded licence check.

`Encode` returns false for a code point the page does not map and writes
nothing; with no space available it also returns false. `Decode` maps every
byte through the table; with no input available it returns the sentinel 0xFFFD.
