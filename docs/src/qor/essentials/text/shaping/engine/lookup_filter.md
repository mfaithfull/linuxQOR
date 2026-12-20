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

Per plan Step D the header is declarations-only: the 9 filtering/matrix helpers
left the header as external-linkage definitions in engine/lookup_filter.cpp (the
`static` dropped), and the header keeps the `kbts__skip_flags` typedef/enum, the
four `KBTS__SKIP_FLAGS_*` macros (with the Harfbuzz-behaviour comment) and the
`kbts__matrix_index` typedef. The block carries no static data tables and no
allocation sites.

The block depends only on the glyph/shaping types and `kbts_glyph_storage` from
definitions.h and core/types.h, the feature IDs from engine/pipeline.h,
`kbts__unpacked_lookup` from font/ttf_unpack.h, `kbts__cover_glyph_result` and
`kbts__CoverGlyph` from font/ttf_byteswap_tables.h and font/ttf_classdef.h, and
the lookup flags and glyph-class constants from font/ttf_tables.h; it is included
at its extraction point in qor_textshaping.h and must keep compiling.