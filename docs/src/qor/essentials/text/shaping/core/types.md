# core/types contract

The foundational type system, extracted verbatim from qor_textshaping.h (plan
Step C). It defines the core data structures and public API functions that the
rest of the shaping engine depends on: the font coverage test API, glyph
configuration, arena and allocator types, glyph list and bucketed glyph
types, Indic script properties, the shape scratchpad, shape context, shape
config, and the accessors and unaligned read/write helpers. Per plan Step D
the header is declarations-only: the three data tables
(`kbts__IndicScriptProperties`, `kbts__CmapFormatPrecedence`,
`kbts__ShapeConfigCacheBinSizes`) are extern declarations, and every body —
coverage test, Indic-script accessors, config-block validity helpers,
shape_config offset accessors, matrix helpers, unaligned read/write helpers,
byteswap helpers and feature-set helpers — is defined in core/types.cpp. Every
symbol is file-internal, not part of the exported interface (plan Step F).

- `kbts_FontCoverageTestBegin` / `kbts_FontCoverageTestCodepoint` /
  `kbts_FontCoverageTestEnd`: the public font coverage test API, which checks
  whether a font can shape a given codepoint by testing decomposition and
  recomposition paths. These depend on the UCD lookup tables (combining class,
  parent info, decomposition) and the public `kbts_CodepointToGlyphId`
  declaration.
- `kbts__enabled_lookup`, `kbts_glyph_config`: glyph filter configuration
  (enabled/disabled lookups, filter flags, non-binary enabled lookups).
- `kbts__arena_block`, `kbts__arena_lifetime`: arena allocation blocks and
  lifetime tracking, consumed by the allocator subsystem.
- `kbts__glyph_list`, `kbts__baked_feature`, `kbts__bucketed_glyph`: glyph
  linked-list spines, baked feature records, and bucketed glyph entries for
  the lookup-bucketing subsystem.
- `kbts__indic_script` enum and `kbts__IndicScriptProperties` table: Indic
  script classification (Bengali, Devanagari, Gujarati, etc.) and their
  shaping properties (virama codepoint, reph position/encoding, matra
  positions), packed into 64-bit words; the table is an extern declaration
  here and defined in types.cpp, and its accessors are declared here and
  defined in types.cpp.
- `kbts__bucketed_glyph_block_header`, `kbts__bucketed_glyph_block`: the
  bucketed-glyph block structure for filing glyphs into per-lookup buckets.
- `kbts_shape_scratchpad`: the per-shape scratchpad struct, sized and placed
  by engine/shape_scratchpad.h, holding the shaping state (config, glyph
  counts, lookup matrices, variation vectors, bucketed glyph buckets, cluster
  state, operation kind, and error).
- Context types: `kbts__context_font_flags`, `kbts__interned_context_font_info`,
  `kbts__context_font_info`, `kbts__existing_shape_config`, `kbts__context_flags`,
  `kbts__context_font`, `kbts__existing_glyph_config`, and the existing-config
  block types (`kbts__existing_shape_config_block`, `kbts__huge_shape_config`,
  `kbts__existing_glyph_config_block`). These track interned fonts, cached
  shape/glyph configs, and the context's FIFO bins.
- `kbts__shape_codepoint`: the internal codepoint record, holding the font
  info, feature overrides, codepoint, user ID, break flags, script, and
  direction.
- `kbts__context_font_block`, `kbts__fifo_bin`, `kbts_shape_context`: the
  context font block structure, FIFO bin for cache eviction, and the main
  shaping context struct, which holds the arenas, font blocks, input
  codepoints, glyph storage, break state, and config caches.
- `kbts__indic_script_properties`, `kbts__sequential_lookup`,
  `kbts_shape_config_flags`, `kbts_shape_config`: the unpacked Indic script
  properties, sequential lookup record, shape config flags, and the main shape
  config struct, which holds the font, script, op list, shaper properties,
  feature pointers, glyph counts, lookup offsets, matrix block info, and
  Indic/Thai glyph records. Accessors resolve the packed offsets (defined in
  types.cpp).
- `kbts__ReadPackedUnsigned`, `kbts__MatrixWordsPerRow`,
  `kbts__BlockMatrixWord`: matrix-block indexing helpers for the deduped
  glyph-lookup matrix.
- `kbts__CmapFormatPrecedence`, `kbts__ShaperClearsMarkAdvancesInPostGposFixup`:
  cmap format precedence table and shaper-specific post-GPOS fixup behavior.
- Unaligned read/write helpers (`kbts__ReadU32Unaligned_`,
  `kbts__ReadU16Unaligned_`, `kbts__ReadS16Unaligned_`,
  `kbts__WriteU32Unaligned_`, `kbts__WriteU16Unaligned_`) and their wrapper
  macros, plus the bounds-checked variants (`kbts__ReadU32UnalignedEndOfBuffer`)
  and byteswap helpers (`kbts__ByteSwapArray16Unchecked`,
  `kbts__ByteSwapArray32Unchecked`, `kbts__ReadU16Be`,
  `kbts__ByteSwap16InPlaceUnchecked`, `kbts__ByteSwap32InPlaceUnchecked`).
  The header keeps the declarations and wrapper macros; the bodies are defined
  in types.cpp.
- Feature-set helpers: `kbts__ContainsFeature`, `kbts__AddFeature`, which test
  and set bits in the `kbts__feature_set` bitmap.

The block depends on content above the extraction point: the public enums and
type declarations (`kbts_font`, `kbts_glyph`, `kbts_shape_config`,
`kbts_shape_context`, `kbts_shape_scratchpad`, `kbts_glyph_config`,
`kbts_arena`, `kbts_arena_block_header`, `kbts_glyph_storage`,
`kbts_feature_override`, `kbts_variation`, `kbts_break_state`,
`kbts_shape_codepoint_iterator`, `kbts_break_flags`, `kbts_script`,
`kbts_direction`, `kbts_shaper`, `kbts_language`, `kbts_shape_error`,
`kbts_glyph_flags`, `kbts_shape_config_flags`, `kbts__reph_position`,
`kbts__reph_encoding`, `kbts__syllabic_position`, `KBTS_SHAPER_*`,
`KBTS_SCRIPT_*`, `KBTS_SHAPING_TABLE_COUNT`, `KBTS_LOOKUP_STACK_SIZE`,
`KBTS__MAXIMUM_DECOMPOSITION_CODEPOINTS`, `KBTS__BUCKETED_GLYPHS_PER_BLOCK`,
`KBTS_FOURCC`, `KBTS__ZERO`, `KBTS__FOR`, `KBTS__MAX`, `KBTS__POINTER_OFFSET`),
the UCD lookup tables (combining class, parent info, decomposition) from
ucd/tables.h, the public `kbts_CodepointToGlyphId` declaration, the
`kbts__ByteSwap16` / `kbts__ByteSwap32` helpers from core/macros.h. Its .cpp
additionally depends on the `KBTS__INDIC_SCRIPT_PROPERTY_WORD` macro kept in
this header and the reph/syllabic position enums from engine/pipeline.h, which
its table definitions use. It is consumed by the engine subsystems below
(the font byteswap, glyph list, bucketed glyphs, shape scratchpad, shape
config placement, and shaping context) and by the main shaping entry points.
It is included at its extraction point in qor_textshaping.h and must keep
compiling.