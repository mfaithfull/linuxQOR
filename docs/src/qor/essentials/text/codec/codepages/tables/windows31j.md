# windows31j.h contract

Generated Windows-31J (CP932) mapping table for Windows31JCodePage. Never
hand-edited; regenerate with tools/codepage-tables from `CP932.TXT` (Unicode
public MAPPINGS, VENDORS/MICSFT/WINDOWS, table v2.01).

Two tables are emitted:

- `windows31jByteToCodePoint` — 256 entries for the single-byte domain:
  0x01–0x7F (ASCII and C0 controls, with 0x5C → U+005C and 0x7E → U+007E as
  plain ASCII) and 0xA1–0xDF half-width katakana (U+FF61–U+FF9F). Zero marks
  an unmapped byte. Byte 0x00 maps to U+0000 in the source but is excluded
  (U+0000 collides with the zero unmapped marker), so it is zero here.
- `windows31jTwoByteToCodePoint` — a dense grid of `windows31jLeadTotal` (60)
  × `windows31jTrailTotal` (188) = 11,280 slots, indexed `leadIndex *
  windows31jTrailTotal + trailIndex`. Lead indices run 0–30 for 0x81–0x9F and
  31–59 for 0xE0–0xFC; trail indices run 0–62 for 0x40–0x7E and 63–187 for
  0x80–0xFC (0x7F is never a trail). The range constants are emitted alongside
  the tables so the codec and the generator share one definition of the
  structure; the generator hard-errors on any source lead/trail outside the
  documented ranges. Zero marks an unmapped position. 7,724 grid positions are
  mapped.

The source is **not injective**: 396 code points are duplicated between the
base area and the NEC/IBM extension leads (0xED–0xEE vs 0xFA–0xFC), so the
zero entry is still an unambiguous unmapped marker (no source entry maps
U+0000 outside the excluded byte 0x00), but `Encode` resolves a first match
rather than a unique byte sequence. Decode resynchronises on unmapped or
ill-formed sequences rather than guessing.

Included by exactly one translation unit — windows31j.cpp.