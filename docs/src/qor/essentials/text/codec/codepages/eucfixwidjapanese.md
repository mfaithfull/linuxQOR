# EUCFixWidJapaneseCodePage contract

Extended_UNIX_Code_Fixed_Width_for_Japanese (MIB 19, IANA name
`Extended_UNIX_Code_Fixed_Width_for_Japanese`, no preferred MIME — the IANA name
is passed as both) over `char8_t`, class D (self-synchronising multi-byte). It
is a **derived (framed)** codec: the mapping is built from JIS coordinate tables
plus the IANA registry's fixed-width byte definition, not a direct byte→Unicode
table. `Decode` consumes the whole sequence from `available` via lead-byte
dispatch — stateless, no cross-call state; that is what makes class D fit the
unchanged `CodePage` interface.

IANA name: Extended_UNIX_Code_Fixed_Width_for_Japanese, passed as both name and
MIME. Aliases: `csEUCFixWidJapanese`.

## Fixed-width byte definition

Every character is exactly **two octets** (the IANA registry's own definition,
`character-sets-1.csv` rows 111–123). The lead bytes 0x00 and 0xA0–0xFF are
disjoint, and per lead the trails are disjoint, so the stream is
self-synchronising at a boundary.

| Code set | Bytes | Sequence |
|---|---|---|
| ASCII (US-ASCII) | 2 | 0x00 + plain byte 0x20–0x7E |
| Half-width katakana (JIS X 0201) | 2 | 0x00 + raw JIS X 0201 byte 0xA1–0xDF |
| JIS X 0208 | 2 | coordinate + 0x8080 → lead/trail 0xA1–0xFE (restricted to A0–FF) |
| JIS X 0212 | 2 | 1st byte coord_hi + 0x80 (A0–FF), 2nd byte coord_lo **raw** (21–7E) |

There is **no JIS X 0201 roman substitution**: byte 0x5C stays U+005C REVERSE
SOLIDUS (not U+00A5 YEN SIGN) and 0x7E stays U+007E TILDE (not U+203E OVERLINE).
Code points below 0x20 (including TAB) are outside the ASCII trail range and are
not encodable — unlike EUC-JP, where plain ASCII 0x00–0x7F is one byte. The
half-width katakana block U+FF61–U+FF9F is contiguous over bytes 0xA1–0xDF, so
it is decoded/encoded arithmetically (code point = byte + 0xFEC0) rather than
through a table.

**Katakana trail narrowing:** the registry's coarse katakana trail range is
A0–FF, but the mapping source (`JIS0201.TXT`) defines only the contiguous block
0xA1–0xDF. Bytes 0xA0 and 0xE0–0xFF are therefore outside the mapped block and
decode to the sentinel (resynchronising at the trail byte) rather than inventing
code points the source does not define.

**X0212 sub-framing (the plan §10 open item):** "1st byte A0–FF, 2nd byte 21–7E"
is pinned against the CSV definition at generation time. With JIS X 0212
coordinates 0x222F–0x6D63 (all coordinate bytes within 0x21–0x7E), 1st byte =
coord_hi + 0x80 lands in 0xA2–0xED (⊂ A0–FF ✓) and 2nd byte = coord_lo raw
(0x2F–0x63 ⊂ 21–7E ✓). Golden vectors assert this framing (e.g. U+4E02,
coordinate 0x3021 ⇒ `B0 21`).

## Mapping sources (CP-6)

The coordinate tables are generated (tools/codepage-tables; the generated header
`codepages/tables/eucfixwidjapanese.h` carries the source, byte-definition and
recorded licence checks) from three Unicode Terms-of-Use sources — the same JIS
tables the EUC-JP codec uses, reused here for a different fixed-width framing:

- `…/EASTASIA/JIS/JIS0208.TXT` — 6879 data lines, three hex columns (Shift-JIS
  code, JIS X 0208 coordinate, Unicode). The generator parses **column 2
  (coordinate) → column 3 (Unicode)**; column 1 is ignored. Coordinate range
  0x2121–0x7426.
- `…/EASTASIA/JIS/JIS0212.TXT` — 6067 data lines, two columns (coordinate →
  Unicode). Coordinate range 0x222F–0x6D63; all coordinate bytes lie within
  0x21–0x7E, which is what makes the A0–FF / 21–7E fixed-width framing work.
- `…/EASTASIA/JIS/JIS0201.TXT` — half-width katakana / JIS X 0201; the generator
  verifies the contiguous katakana block (bytes 0xA1–0xDF → U+FF61–U+FF9F) that
  the codec decodes arithmetically.

The byte definition itself is IANA registry data (`character-sets-1.csv` rows
111–123), CC0 per the IANA/IETF joint statement. The JIS X 0208 and JIS X 0212
code-point sets are disjoint (verified at generation time), so no first-match
asymmetry arises between them; each mapping is injective within its own table.
The sources carry the Unicode header caveat that these are *possible* mappings
only — recorded in the table provenance header and used as-is.

There is one cross-domain asymmetry, asserted in the tests rather than
round-tripped: the source maps JIS X 0208 coordinate 0x2140 to U+005C REVERSE
SOLIDUS and JIS X 0212 coordinate 0x2237 to U+007E TILDE. Both are ASCII code
points in the 0x20–0x7E range, so the ASCII domain shadows them on the encode
side — `Encode(U+005C)` emits `0x00 0x5C` and `Encode(U+007E)` emits `0x00 0x7E`,
never the 2-byte JIS sequence. The decoder still maps those coordinates to
U+005C / U+007E (faithful to the source), so `Decode` of the JIS sequence is
lossless but `Decode`→`Encode` of those two coordinates is not byte-exact. Every
other JIS X 0208 / JIS X 0212 code point is ≥ 0x80 and round-trips byte-exactly.

## Encode / Decode behaviour

`Encode` returns false for a code point the page does not map and writes nothing;
with too little space for the whole two-byte output it also returns false
(leaving `available` and `space` unchanged). Every output is exactly two units.
`Decode` dispatches on the lead byte (0x00 → two bytes, ASCII/katakana
disambiguated by trail 0x20–0x7E vs 0xA1–0xDF; 0xA0–0xFF → two bytes, X0212 vs
X0208 disambiguated by trail 0x21–0x7E vs 0xA0–0xFF) with `available` length
checks, returning the sentinel 0xFFFD for invalid leads (0x01–0x1F, 0x80–0x9F),
trails outside the per-lead ranges, truncated two-byte sequences, and unmapped
coordinate positions, consuming one unit to resynchronise; with no input
available it returns 0xFFFD and leaves `available` unchanged.