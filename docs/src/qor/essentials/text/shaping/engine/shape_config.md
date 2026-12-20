# engine/shape_config contract

Shape-config identity, placement, public lifecycle API and compression, extracted
verbatim from qor_textshaping.h (plan Step C) and decomposed into a
declarations-only header plus its TU (plan Step D). It bakes a `kbts_shape_config`
for a font/script/language/variation vector and packs that config's lookup matrix
for the cache.

- `kbts_ShapeConfigUid`: public — copies the config's UID into the caller's
  buffer, or zeroes the buffer when `Config` is null.
- `kbts__PlaceShapeConfig`: the shape-config placement engine (file-internal). It
  reserves the config and its side tables from a pointer bump allocator, reads
  the GSUB/GPOS tables and the name table off the font blob, fetches the
  variation axis/instance count, and resolves the script's shaper (Indic3
  collapses to Use) and op list. It walks the config's feature stages, mapping
  feature tags to feature IDs and baking each stage's sequential lookups (glyph
  filter, skip flags, lowest lookup index) into a `kbts__sequential_lookup` array
  and an id-to-sequential-lookup matrix, recording per-stage first-lookup
  indices. Along the way it absorbs the blob words, name words, script, shaper,
  filters and lookup counts into a murmur hash to form the config's identity UID.
  It finalises the offsets (`OffsetToSequentialLookups`,
  `OffsetToIdSequentialLookupMatrix`), the glyph/lookup counts and the UID, and —
  when called with `Memory == 0` — computes the required size (adding the
  config's alignment) instead of placing.
- Public lifecycle wrappers — `kbts_SizeOfShapeConfig2`/`kbts_SizeOfShapeConfig`
  compute the required size, `kbts_PlaceShapeConfig2`/`kbts_PlaceShapeConfig`
  place a config into caller memory, `kbts_CreateShapeConfig2`/
  `kbts_CreateShapeConfig` allocate via the caller's allocator (or
  `kbts__DefaultAllocator`) and then place, and `kbts_DestroyShapeConfig` frees a
  created config through its allocator. All delegate to `kbts__PlaceShapeConfig`.
- `kbts_CompressShapeConfig`: public — deduplicates the config's
  id-sequential-lookup matrix into a compact output buffer (with scratch memory)
  for the config cache. It splits the matrix into fixed-size blocks, hashes each
  block (FNV) and compares to find equivalent blocks, then repacks the config
  around the distinct blocks plus per-block equivalence-class indices (packed at
  1/2/4 bytes by distinct count). Returns the packed config and sets
  `*OutputSize`, or returns null (zeroing the output size) if the config is
  already compressed, the arguments are invalid, or it does not fit in
  `OutputCapacity`.
- `kbts_CompressShapeConfigBufferSizes`: public — computes the maximum output
  size and scratch size that `kbts_CompressShapeConfig` needs for a config, so
  the cache can size its buffers before compressing.

Per plan Step D the header is declarations-only: it declares the one internal
symbol, `kbts__PlaceShapeConfig`, plainly and keeps nothing else (no typedefs, no
macros, no data); the ten public functions are declared in api.h (the single
source for public declarations) and are not repeated here. The eleven bodies left
the header as external-linkage definitions in engine/shape_config.cpp;
`kbts__PlaceShapeConfig`'s `static` marker drops off per the Step D
de-staticising convention. The block carries no static data tables; the D4 marker
travels with kbts_CreateShapeConfig2's `kbts__DefaultAllocator` fallback (the
block's one allocation site, where a config created without a caller-supplied
allocator routes through the default allocator).

The TU takes only the prerequisites its declarations and body reach, in aggregate
order: definitions.h, api.h (the public declarations the definitions see, plus
`kbts_FontIsValid`, `kbts_GetVariationInfo`, `kbts_NormalizeVariationVector` and
`kbts_CodepointToGlyph`), core/macros.h, engine/pipeline.h (the script-properties
table, feature-set/op-list/feature-stage types, op kinds and
`kbts__FeatureTagToId`), segment/classification.h (pulled transitively by
engine/cluster.h's `kbts__attach_state`, which carries a `kbts_indic_syllabic_class`
member — the ttf_classdef.cpp case), core/types.h (the shape config and scratchpad
structs, `kbts__sequential_lookup`, `kbts__baked_feature`, the unaligned read
wrappers, `kbts__ContainsFeature`, the Indic script properties and the
shape-config accessors), font/ttf_tables.h (the record structs), font/ttf_unpack.h
(`kbts__feature_pointer`, pulled in transitively by font/ttf_access.h's
`kbts__GetFeature`), font/ttf_access.h (`kbts__GetScript`,
`kbts__GetDefaultLangsys`, `kbts__GetLangsys`, `kbts__GetFeature`,
`kbts__GetLookupList`), font/ttf_byteswap.h and font/ttf_byteswap_tables.h
(`KBTS__DLLIST_SENTINEL_INIT`; the byteswap_tables declarations pull in the
byteswap context and the unpacked value record transitively — the ttf_classdef.cpp
case), engine/lookup_filter.h (`kbts__SkipFlags`, the skip-flag macros and the
lookup-matrix indexing), font/blob.h (`kbts__BlobTableDataType`), engine/iteration.h
(`kbts__IterateFeatures`, `kbts__NextFeature`), engine/glyph_storage.h
(`kbts__ShaperOpLists`, the bump allocator and `kbts__SequentialLookupCount`),
core/allocator.h (`kbts__DefaultAllocator`, allocate/free), engine/cluster.h
(`kbts__Substitute1`) and core/hash.h (the murmur and FNV helpers), plus
engine/shape_config.h itself. ucd/tables.h, font/ttf_classdef.h,
font/ttf_byteswap_subtables.h, engine/script_shaper.h, font/glyph_lookup.h,
engine/glyph_list.h, engine/shape_scratchpad.h, engine/bucketed_glyphs.h,
engine/glyph_storage_ops.h, engine/sequence_lookup.h, engine/gpos_adjust.h,
engine/shaper_support.h, engine/gsub_substitution.h, engine/driver_support.h,
engine/shaping_ops.h and engine/op_reader.h are not needed (the declarations and
bodies reference no UCD/classdef/subtable/script-shaper/glyph-lookup/glyph-list/
scratchpad/bucketed/storage-ops/sequence-lookup/GPOS/shaper-support/gsub/driver/
shaping-ops/op-reader symbols — the script_shaper.cpp precedent; kbts_CodepointToGlyph
is public and reached through api.h). It is included at its extraction point in
qor_textshaping.h and must keep compiling.