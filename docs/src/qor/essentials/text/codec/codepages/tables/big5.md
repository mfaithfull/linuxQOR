# big5.h contract

Generated Big5 mapping table for Big5CodePage. Never hand-edited; regenerate
with tools/codepage-tables from `BIG5.TXT` (Unicode public MAPPINGS source,
table v2.0, the standard Big5 set — the CP950 Windows variant with the
user-defined area is a documented alternative, not a source for this table).

Three things are emitted:

- `big5ByteToCodePoint` — 256 entries for the single-byte domain. The source
  lists **no** single-byte entries, so the generator emits Big5's structural
  ASCII compatibility: bytes 0x01–0x7F are the identity mapping. Byte 0x00 is
  left unmapped (U+0000 collides with the zero unmapped marker). Zero marks
  an unmapped byte.
- `big5TwoByteToCodePoint` — a dense grid of `big5LeadCount` (89) ×
  `big5TrailTotal` (157) = 13,973 slots, indexed `leadIndex *
  big5TrailTotal + trailIndex`. Lead indices run 0–88 for the single lead
  range 0xA1–0xF9; trail indices run 0–62 for 0x40–0x7E and 63–156 for
  0xA1–0xFE (0x7F is never a trail). The range constants are emitted
  alongside the tables so the codec and the generator share one definition of
  the structure; the generator hard-errors on any source lead/trail outside
  the documented ranges. Zero marks an unmapped position.
- The range constants (`big5LeadFirst`, `big5LeadCount`, `big5TrailLowFirst`,
  `big5TrailLowCount`, `big5TrailHighFirst`, `big5TrailHighCount`,
  `big5TrailTotal`).

The source is **not injective**: 7 codes (0xA15A, 0xA1C3, 0xA1C5, 0xA1FE,
0xA240, 0xA2CC, 0xA2CE) map to U+FFFD REPLACEMENT CHARACTER (the source's own
conflict list). The codec resolves U+FFFD to the first match (0xA15A) and the
other 6 are never re-emitted — a documented first-match asymmetry, not a
silent acceptance. No source entry maps U+0000, so the zero entry is an
unambiguous unmapped marker. Lead 0xC8 carries no entries at all (the source
header notes the C6A1–C8FE range is organised differently by ETEN).

Included by exactly one translation unit — big5.cpp.