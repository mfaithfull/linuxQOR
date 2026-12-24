# VisciiCodePage contract

VISCII (viscii) over `char8_t`, following the shared single-byte code page pattern: a
byte-to-code-point table for `Decode` and a code-point-to-byte map built from
it for `Encode`, one unit per code point.

IANA name: VISCII
MIME name: VISCII
Mib enum: `Mib::VISCII`
Aliases: `csVISCII`

The mapping table is generated from the source (https://www.rfc-editor.org/rfc/rfc1456.txt) and carries its recorded licence check.

Licence: RFC 1456 (IETF informational, unlimited distribution). Table derived from VIQR mnemonics; verified against Viet-Std tabviscii[256] (verification only). Check recorded 23 Dec 2026 (CP-6 gate).

`Encode` returns false for a code point the page does not map and writes
nothing; with no space available it also returns false. `Decode` maps every
byte through the table; with no input available it returns the sentinel 0xFFFD.

Provenance: Byte-to-Unicode table derived from RFC 1456 Table 1 (VIQR mnemonics) and Table 2 (VIQR diacritics). Viet-Std GPLv2 table used for verification only.
