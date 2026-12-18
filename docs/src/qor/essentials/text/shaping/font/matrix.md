# font/matrix contract

Glyph-lookup matrix marking, extracted verbatim from qor_textshaping.h (plan
Step C). The two helpers record which glyphs a coverage table or class
definition covers into the font's glyph-lookup matrices; both are consumed only
by `kbts_PlaceBlob` (font/blob_place.h) while it walks the GSUB/GPOS tables.

- `kbts__MarkMatrixCoverage`: file-internal — mark every glyph id in a coverage
  table (format 1 glyph array or format 2 range records) into the lookup matrix
  or the lookup-subtable matrix, chosen by the `SubtableMatrix` flag, via
  `kbts__GlyphLookupMatrixIndex` / `kbts__GlyphLookupSubtableMatrixIndex`. Glyph
  ids beyond the font's glyph count are skipped.
- `kbts__MarkMatrixClassDef`: file-internal — mark every glyph id in a
  class-definition table (format 1 or format 2) whose class is flagged in the
  `ClassesIncluded` bitmap (or whose class index lies outside the bitmap) into
  the lookup-subtable matrix, clamped to the glyph count.

The block depends on content above the extraction point: the glyph-lookup matrix
indexing helpers from engine/lookup_filter.h; the unaligned reader from
core/types.h; the coverage and class-definition record types from
font/ttf_tables.h; and the pointer/loop macros and fixed-width type macros from
core/macros.h. It is included at its extraction point in qor_textshaping.h and
must keep compiling.