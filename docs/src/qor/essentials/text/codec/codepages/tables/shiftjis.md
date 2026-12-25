# shiftjis.h contract

Generated Shift-JIS mapping table for ShiftJISCodePage. Never hand-edited;
regenerate with tools/codepage-tables from `SHIFTJIS.TXT` (Unicode public
MAPPINGS source, table v2.0).

Two tables are emitted:

- `shiftjisByteToCodePoint` — 256 entries for the single-byte domain:
  0x20–0x7E (ASCII, with 0x5C → U+00A5 YEN SIGN and 0x7E → U+203E OVERLINE)
  and 0xA1–0xDF half-width katakana (U+FF61–U+FF9F). Zero marks an unmapped
  byte.
- `shiftjisTwoByteToCodePoint` — a dense grid of `shiftjisLeadTotal` (60) ×
  `shiftjisTrailTotal` (188) = 11,280 slots, indexed `leadIndex *
  shiftjisTrailTotal + trailIndex`. Lead indices run 0–30 for 0x81–0x9F and
  31–59 for 0xE0–0xFC; trail indices run 0–62 for 0x40–0x7E and 63–187 for
  0x80–0xFC (0x7F is never a trail). The range constants are emitted alongside
  the tables so the codec and the generator share one definition of the
  structure; the generator hard-errors on any source lead/trail outside the
  documented ranges. Zero marks an unmapped position.

The mapping is injective — every Unicode value appears at most once — so the
zero entry is an unambiguous unmapped marker (no source entry maps U+0000).
Decode resynchronises on unmapped or ill-formed sequences rather than guessing
a first match.

Included by exactly one translation unit — shiftjis.cpp.