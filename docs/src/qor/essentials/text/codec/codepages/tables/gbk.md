# gbk.h contract

Generated GBK mapping table for GBKCodePage. Never hand-edited; regenerate
with `tools/codepage-tables/gen_codepage_tables.py --family gbk` from
`CP936.TXT` (Unicode public MAPPINGS, VENDORS/MICSFT/WINDOWS, table v2.01 —
the same source the IANA GBK page points to as Microsoft `936.txt`).

GBK is the **FULL CP936 table** — the superset of the GB2312 subset. It has its
**own** table (`tables/gbk.h`); the GB2312 region (lead 0xA1–0xF7, trail
0xA1–0xFE, 7,478 codes) committed in `tables/gb2312.h` is a subset of this one,
but the two tables are generated separately and not shared (plan §3.7, §9 step
8). Three things are emitted:

- `gbkByteToCodePoint` — 256 entries for the single-byte domain. GBK is
  ASCII-compatible: bytes 0x01–0x7F are the identity mapping. Byte 0x80 maps to
  U+20AC EURO SIGN — a single-byte GBK extension absent from GB2312-80 (the
  GB2312 table leaves it unmapped). Byte 0x00 is left unmapped (U+0000 collides
  with the zero unmapped marker). Bytes 0x81–0xFF are DBCS-lead placeholders
  and are left unmapped. Zero marks an unmapped byte.
- `gbkTwoByteToCodePoint` — a dense grid of `gbkLeadCount` (126) ×
  `gbkTrailTotal` (190) = 23,940 slots, indexed `leadIndex * gbkTrailTotal +
  trailIndex`. Lead indices run 0–125 for the single contiguous lead range
  0x81–0xFE; trail indices run 0–62 for 0x40–0x7E and 63–189 for 0x80–0xFE
  (0x7F is never a trail). The range constants are emitted alongside the tables
  so the codec and the generator share one definition of the structure; the
  generator hard-errors on any source lead/trail outside the documented ranges.
  Zero marks an unmapped position (2,149 holes the full CP936 table leaves).
- The range constants (`gbkLeadFirst`, `gbkLeadCount`, `gbkTrailLowFirst`,
  `gbkTrailLowCount`, `gbkTrailHighFirst`, `gbkTrailHighCount`,
  `gbkTrailTotal`).

The two-byte table is **injective** — 21,791 distinct code points, no
duplicates, no code maps U+FFFD — and no single-byte code point (0x01–0x7F
identity, 0x80 euro) overlaps a two-byte code point, so no first-match asymmetry
arises and the round-trip is byte-exact. No source entry maps U+0000, so the
zero entry is an unambiguous unmapped marker. The generator verifies the
two-byte count (21,791) at generation time and hard-errors on divergence, so
the provenance header stays truthful. The source header's *possible* mappings
caveat applies (recorded in the table provenance header).

Included by exactly one translation unit — gbk.cpp.