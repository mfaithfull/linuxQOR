# engine/glyph_storage contract

The glyph-storage and shaping-state declarations, extracted verbatim from
qor_textshaping.h (plan Step C). They are the support layer the scratchpad
placement and bucketed-glyph machinery build on. Its symbols are internal to
the module, not part of the exported interface (plan Step F).

- `kbts__ShaperOpLists`: the per-shaper operation-list table (default, Arabic
  rclt, Hangul, Indic, Khmer, Myanmar, Tibetan, USE), referenced when the
  shape config is baked.
- `kbts__gsub_frame`: the frame for nested GSUB lookups (input glyph, start
  index, lookup/subtable indices, sequence-lookup records).
- `kbts__pointer_bump_allocator` with `kbts__PointerBumpAllocator`,
  `kbts__PointerPush` and the `kbts__PointerPushType` / `kbts__PointerPushArray`
  macros: aligned bump allocation over a memory region, used to place the
  shape scratchpad.
- `kbts__GsubSequentialLookupCount` and `kbts__SequentialLookupCount`: the
  feature-stage sequential-lookup counts of the shape config.

Per plan Step D the header is declarations-only: the static table
`kbts__ShaperOpLists` became a sized `extern` declaration in the header and a
sized definition in engine/glyph_storage.cpp (the `/* SHAPER, */` initializer
comments travel with the definition), and the four helpers (two `static`, two
`qor_pp_forceinline`) left the header as external-linkage definitions in
engine/glyph_storage.cpp; the header keeps the two typedefs and the two push
macros verbatim. The block carries no allocation sites — the bump allocator
places over caller-supplied memory, it does not heap-allocate.

The block depends on the op-list tables and the kbts__op_list type from
engine/pipeline.h (the table initializer takes their addresses; shape config
holds an op list by value), the sequence-lookup record type from
font/ttf_tables.h (the kbts__gsub_frame member), kbts_shape_config and
`kbts__shape_config_FeatureStageFirstLookupIndices` from core/types.h, and
KBTS__BUCKETED_GLYPHS_PER_BLOCK from core/macros.h, which core/types.h's
kbts__bucketed_glyph_block pulls in transitively (the utf.cpp case); it is
included at its extraction point in qor_textshaping.h and must keep compiling.