# engine/lookup_filter contract

The glyph-filtering and lookup-matrix subsystem, extracted verbatim from
qor_textshaping.h (plan Step C). It decides which glyphs and lookups apply during
shaping. Every symbol is file-internal, not part of the exported interface
(plan Step F).

- Skip flags: `kbts__skip_flags` (and its enum) and `kbts__SkipFlags`, which
  follows HarfBuzz's behaviour — GPOS lookups always skip ZWNJ, sequence lookups
  always skip ZWJ, GSUB sequence lookups skip ZWNJ when requested, and regular
  lookups skip ZWJ when requested.
- Glyph filtering: `kbts__GlyphPassesLookupFilter` (mark-filtering test against an
  unpacked lookup), `kbts__SkipGlyph` (default-ignorable codepoints, combining
  grapheme joiner, variation selectors and tags are not skipped) and
  `kbts__GlyphIsValid`.
- Lookup matrix indexing: `kbts__matrix_index` with `kbts__GlyphLookupMatrixIndex`,
  `kbts__IdSequentialLookupMatrixIndex` and `kbts__GlyphLookupSubtableMatrixIndex`,
  plus `kbts__FlatLookupIndex` and `kbts__GlyphIncludedInLookupSubtable`, which
  locate a glyph's position in the packed lookup/subtable matrices.

The block depends only on the glyph/shaping types from the public declarations,
`kbts__unpacked_lookup` and `kbts__CoverGlyph` from the font fragments, and
`kbts_shape_scratchpad`; it is included at its extraction point in
qor_textshaping.h and must keep compiling.