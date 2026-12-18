# engine/glyph_config contract

Glyph-config placement, extracted verbatim from qor_textshaping.h (plan Step
C). It owns the `kbts_glyph_config` subsystem: hashing a shape config plus its
feature overrides into a cache identity, reserving and baking a glyph config
from a bump allocator, and the public SizeOf/Place/Create/Destroy lifecycle. It
mirrors the shape-config fragment (engine/shape_config.h) but operates on the
per-glyph config rather than the global shape config.

- `kbts__GlyphConfigHash`: file-internal — murmur-hashes the shape config's UID
  together with every feature override's tag and value (different override
  orders therefore yield different hashes), producing the config-cache identity.
- `kbts__PlaceGlyphConfig`: file-internal engine — reserves a `kbts_glyph_config`
  from the bump allocator over `Memory`, then bakes the per-glyph shaping filter
  state: enabled/disabled glyph filter flags (isol/fina/…/cfar) are accumulated
  from the overrides, and for each shaping table (GSUB/GPOS) the features and
  lookups are iterated, matched against the overrides' sequential lookups, and
  the matching enabled/disabled lookup bits are set in the matrix; non-binary
  (value > 1) enabled lookups are collected into an array. With `Memory` null it
  runs in size-only mode and reports the aligned size through `Size_`; with
  `Memory` present it writes the baked bits/flags/lookups into the config.
- `kbts_SizeOfGlyphConfig`: public — the glyph config's size (places with
  `Memory = 0`).
- `kbts_PlaceGlyphConfig`: public — places a glyph config into caller memory.
- `kbts_CreateGlyphConfig`: public — allocates the config through the supplied
  allocator (falling back to `kbts__DefaultAllocator`) and wires its
  Allocator/AllocatorData.
- `kbts_DestroyGlyphConfig`: public — frees the config through its allocator.

The block depends on content above the extraction point: the murmur hash state
and helpers from core/hash.h; the loop and zero macros from core/macros.h; the
pointer bump allocator (`kbts__PointerBumpAllocator`, `kbts__PointerPush`,
`kbts__PointerPushType`, `kbts__PointerPushArray`) and the sequential-lookup
counts (`kbts__SequentialLookupCount`, `kbts__GsubSequentialLookupCount`) from
engine/glyph_storage.h; the enabled-lookup type, `KBTS_MAX_SIMULTANEOUS_FEATURES`,
`kbts__AddFeature` and `kbts__shape_config_SequentialLookups` from core/types.h;
the sequential-lookup matrix index (`kbts__IdSequentialLookupMatrixIndex`,
`kbts__matrix_index`) from engine/lookup_filter.h; the feature set and
`kbts__FeatureTagToId` from engine/pipeline.h; `kbts__BlobTableDataType` from
font/blob.h; the `kbts__gsub_gpos` and `kbts__lookup_list` types from
font/ttf_tables.h; `kbts__GetLookupList` from font/ttf_access.h; the feature and
lookup iteration (`kbts__IterateFeatures`, `kbts__NextFeature`,
`kbts__IterateLookups`, `kbts__NextLookup`) from engine/iteration.h; the default
allocator and allocate/free from core/allocator.h; the feature-tag, glyph-flag,
blob-table-id and shaping-table constants from the aggregate public section; and
`std::memset`/`std::memcpy`/`std::alignment_of` from the standard includes. It
is included at its extraction point in qor_textshaping.h and must keep
compiling.