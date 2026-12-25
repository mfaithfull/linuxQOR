# EUCJPCodePage contract

EUC-JP (MIB 18, IANA name `Extended_UNIX_Code_Packed_Format_for_Japanese`,
preferred MIME `EUC-JP`) over `char8_t`, class D (self-synchronising
multi-byte). It is a **derived (framed)** codec: the mapping is built from JIS
coordinate tables plus EUC framing arithmetic, not a direct byte→Unicode table.
`Decode` consumes the whole sequence from `available` via lead-byte dispatch —
stateless, no cross-call state; that is what makes class D fit the unchanged
`CodePage` interface.

IANA name: Extended_UNIX_Code_Packed_Format_for_Japanese. Preferred MIME:
EUC-JP, passed as both name and MIME. Aliases: `csEUCPkdFmtJapanese`.

## Framing table

EUC-JP is self-synchronising: the lead bytes 0x00–0x7F / 0x8E / 0x8F /
0xA1–0xFE are disjoint, and each multi-byte form is locally delimited. 0x8E and
0x8F are **local single-shift prefixes** (SS2 / SS3), not persistent
designations — that is exactly why EUC-JP is class D while ISO-2022-JP (MIB 39)
is class X.

| Code set | Bytes | Sequence |
|---|---|---|
| ASCII (JIS X 0201 roman) | 1 | 0x00–0x7F, plain ASCII |
| JIS X 0208 | 2 | coordinate + 0x8080 → lead/trail 0xA1–0xFE |
| Half-width katakana (JIS X 0201) | 2 | 0x8E (SS2) + raw JIS X 0201 katakana byte 0xA1–0xDF |
| JIS X 0212 | 3 | 0x8F (SS3) + coordinate + 0x8080 for both bytes |

There is **no JIS X 0201 roman substitution**: byte 0x5C stays U+005C REVERSE
SOLIDUS (not U+00A5 YEN SIGN) and 0x7E stays U+007E TILDE (not U+203E
OVERLINE). The half-width katakana block U+FF61–U+FF9F is contiguous over bytes
0xA1–0xDF, so it is decoded/encoded arithmetically (code point = byte + 0xFEC0)
rather than through a table.

## Mapping sources (CP-6)

The coordinate tables are generated (tools/codepage-tables; the generated header
`codepages/tables/eucjp.h` carries the Unicode public MAPPINGS source and its
recorded licence check) from three Unicode Terms-of-Use sources:

- `…/EASTASIA/JIS/JIS0208.TXT` — 6879 data lines, three hex columns (Shift-JIS
  code, JIS X 0208 coordinate, Unicode). The generator parses **column 2
  (coordinate) → column 3 (Unicode)**; column 1 is ignored. Coordinate range
  0x2121–0x7426.
- `…/EASTASIA/JIS/JIS0212.TXT` — 6067 data lines, two columns (coordinate →
  Unicode). Coordinate range 0x222F–0x6D63; all coordinate bytes lie within
  0x21–0x7E, which is what makes the A0–FF EUC framing work.
- `…/EASTASIA/JIS/JIS0201.TXT` — half-width katakana / JIS X 0201; the
  generator verifies the contiguous katakana block (bytes 0xA1–0xDF →
  U+FF61–U+FF9F) that the codec decodes arithmetically.

The JIS X 0208 and JIS X 0212 code-point sets are disjoint (verified at
generation time), so no first-match asymmetry arises between them; each mapping
is injective within its own table. The sources carry the Unicode header caveat
that these are *possible* mappings only — recorded in the table provenance
header and used as-is.

There is one cross-domain asymmetry, asserted in the tests rather than
round-tripped: the source maps JIS X 0208 coordinate 0x2140 to U+005C REVERSE
SOLIDUS and JIS X 0212 coordinate 0x2237 to U+007E TILDE. Both are ASCII code
points, so the ASCII domain (0x00–0x7F) shadows them on the encode side —
`Encode(U+005C)` emits the single byte 0x5C and `Encode(U+007E)` the single byte
0x7E, never the 2-/3-byte JIS sequence. The decoder still maps those coordinates
to U+005C / U+007E (faithful to the source), so `Decode` of the JIS sequence is
lossless but `Decode`→`Encode` of those two coordinates is not byte-exact. Every
other JIS X 0208 / JIS X 0212 code point is >= 0x80 and round-trips byte-exactly.

## Encode / Decode behaviour

`Encode` returns false for a code point the page does not map and writes
nothing; with too little space for the whole output it also returns false
(leaving `available` and `space` unchanged). ASCII code points write one unit,
JIS X 0208 and half-width katakana two, JIS X 0212 three. `Decode` dispatches on
the lead byte (0x00–0x7F → 1 byte; 0x8E → 2 bytes; 0x8F → 3 bytes; 0xA1–0xFE →
2 bytes) with `available` length checks, returning the sentinel 0xFFFD for
invalid leads (0x80–0x8D, 0x90–0xA0), trails outside the katakana/trail ranges,
truncated 2/3-byte sequences, and unmapped coordinate positions, consuming one
unit to resynchronise; with no input available it returns 0xFFFD and leaves
`available` unchanged.