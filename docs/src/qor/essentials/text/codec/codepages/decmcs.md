# DECMCSCodePage contract

DEC-MCS (decmcs) over `char8_t`, following the shared single-byte code page pattern: a
byte-to-code-point table for `Decode` and a code-point-to-byte map built from
it for `Encode`, one unit per code point.

IANA name: DEC-MCS
MIME name: DEC-MCS
Mib enum: `Mib::DECMCS`
Aliases: `dec`, `csDECMCS`

The mapping table is generated from the source (https://web.archive.org/web/20170218235457/https://www.math.nmsu.edu/~mleisher/Software/csets/DECMCS.TXT) and carries its recorded licence check.

Licence: Old Unicode terms (1991-1999): information grant for internal distribution and product creation. Re-distribution of the raw file is excluded. Check recorded 23 Dec 2026 (CP-6 gate).

`Encode` returns false for a code point the page does not map and writes
nothing; with no space available it also returns false. `Decode` maps every
byte through the table; with no input available it returns the sentinel 0xFFFD.

Provenance: Raw DECMCS.TXT deliberately not committed (redistribution excluded by licence). Only the derived table is committed. C0/DEL/C1 filled by standard convention.
