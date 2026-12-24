# PTCP154CodePage contract

PTCP154 (ptcp154) over `char8_t`, following the shared single-byte code page pattern: a
byte-to-code-point table for `Decode` and a code-point-to-byte map built from
it for `Encode`, one unit per code point.

IANA name: PTCP154
MIME name: PTCP154
Mib enum: `Mib::PTCP154`
Aliases: `csPTCP154`, `PT154`, `CP154`, `Cyrillic-Asian`

The mapping table is generated from the source (https://www.iana.org/assignments/charset-reg/PTCP154) and carries its recorded licence check.

Licence: CC0 1.0 (IANA Protocol Registries dedication). Check recorded 23 Dec 2026 (CP-6 gate).

`Encode` returns false for a code point the page does not map and writes
nothing; with no space available it also returns false. `Decode` maps every
byte through the table; with no input available it returns the sentinel 0xFFFD.

Provenance: Attribution: Alexander Uskov (InternetDataCenter of KazakhTelecom). Based on CP1251 with added asian cyrillic symbols.
