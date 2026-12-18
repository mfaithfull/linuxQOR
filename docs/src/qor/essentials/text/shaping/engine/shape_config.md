# engine/shape_config contract

Shape-config identity, placement, public lifecycle API and compression,
extracted verbatim from qor_textshaping.h (plan Step C). It owns the public UID
getter, the large internal placement engine that builds a `kbts_shape_config` for
a font/script/language/variation vector, the public lifecycle wrappers that
delegate to it, and the public compression helpers that pack a config's lookup
matrix for the cache.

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

The block depends on content above the extraction point: the op kinds/lists,
feature stages, script-properties table and feature-tag-to-ID mapping from
engine/pipeline.h; the shape config, glyph, arena, `kbts__sequential_lookup` and
Indic script property types, plus `kbts__ContainsFeature`, the shape-config
accessors (`kbts__shape_config_SequentialLookups`,
`kbts__shape_config_IdSequentialLookupMatrix`), `kbts__MatrixWordsPerRow` and the
matrix-block log2 constant from core/types.h; the murmur hash and the FNV
`kbts__HashBytes`/`kbts__BytesEqual` from core/hash.h; the blob table access from
font/blob.h and font/ttf_access.h and the table-structure constants from
font/ttf_tables.h; the codepoint-to-glyph mapping from font/glyph_lookup.h; the
pointer bump allocator and `kbts__SequentialLookupCount` from
engine/glyph_storage.h; the lookup-matrix indexing from engine/lookup_filter.h;
and the pointer-diff/alignment macros from core/macros.h. The public lifecycle
wrappers additionally depend on the default allocator and allocate/free from
core/allocator.h. The block also calls `kbts_GetVariationInfo`, which is declared
in the aggregate's public section and defined below the extraction point. It is
included at its extraction point in qor_textshaping.h and must keep compiling.