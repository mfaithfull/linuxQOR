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
`kbts__AddFeature` and `kbts__shape_config_SequentialLookups` from core/types.h,
which also carries the full `kbts_glyph_config` and `kbts_shape_config` structs
the bodies memset, write and read (Uid/Font members); the sequential-lookup
matrix index (`kbts__IdSequentialLookupMatrixIndex`, `kbts__matrix_index`) from
engine/lookup_filter.h; the feature set and `kbts__FeatureTagToId` from
engine/pipeline.h; `kbts__BlobTableDataType` from font/blob.h; the
`kbts__gsub_gpos` and `kbts__lookup_list` types from font/ttf_tables.h;
`kbts__GetLookupList` from font/ttf_access.h; the feature and lookup iteration
(`kbts__IterateFeatures`, `kbts__NextFeature`, `kbts__IterateLookups`,
`kbts__NextLookup`) from engine/iteration.h; the default allocator and
allocate/free from core/allocator.h; the feature-tag, glyph-flag, blob-table-id
and shaping-table constants and the `kbts_feature_override`/`kbts_uid` types
from definitions.h; and `std::memset`/`std::memcpy`/`std::alignment_of` from the
standard includes. It is included at its extraction point in qor_textshaping.h
and must keep compiling.

## Step D conversion (declarations-only)

The four public functions (`kbts_SizeOfGlyphConfig`, `kbts_PlaceGlyphConfig`,
`kbts_CreateGlyphConfig`, `kbts_DestroyGlyphConfig`) are declared in api.h (the
single source for public declarations, api.h:135-138) and are not repeated here;
the header declares the two internal helpers plainly — `kbts__GlyphConfigHash`
and `kbts__PlaceGlyphConfig`, de-staticised (`static` drops off) — as
external-linkage definitions in engine/glyph_config.cpp (added to
QOR_TEXTSHAPING_CONVERTED_SOURCES, shared by the library and the drift driver).
The header declares nothing else — no typedefs, no macros, no data. The block
carries no static data tables; the D4 marker travels with kbts_CreateGlyphConfig's
kbts__DefaultAllocator fallback (the block's one allocation site, where a glyph
config created without a caller-supplied allocator is allocated through the
default allocator). The in-body notes (the "Note that different override orders
will result in different hashes." comment, the "@Duplication" marker, the
commented-out "@Robustness: Why did we check for unregistered features here?"
block and the "Pad to alignment to accept any memory address." comment) travel
verbatim with their definitions. The .cpp takes the aggregate prerequisites in
../ form: definitions.h (the feature-tag/glyph-flag/blob-table-id/shaping-table
constants, kbts_feature_override, kbts_uid, the glyph/glyph-config/glyph-storage/
font/allocator types and the kbts_shape_scratchpad forward typedef), api.h (the
four public declarations the definitions see), core/macros.h (KBTS__FOR,
KBTS__ZERO), engine/pipeline.h (the kbts__feature_set type and
kbts__FeatureTagToId; kept for core/types.h's transitive feature-set symbols —
the utf.cpp case), core/types.h (the full kbts_glyph_config and kbts_shape_config
structs, kbts__enabled_lookup, KBTS_MAX_SIMULTANEOUS_FEATURES, kbts__AddFeature,
kbts__shape_config_SequentialLookups and kbts__sequential_lookup, and
kbts__arena_block/kbts__arena_lifetime which core/allocator.h's declarations
reference), font/ttf_tables.h (kbts__gsub_gpos, kbts__lookup_list and the record
types the font/ttf_access.h declarations reference), font/ttf_unpack.h (the
pointer typedefs font/ttf_access.h's declarations reference —
kbts__feature_pointer/kbts__script_pointer/kbts__langsys_pointer/
kbts__cmap_subtable_pointer — the ttf_classdef.cpp case), font/ttf_access.h
(kbts__GetLookupList), engine/lookup_filter.h (kbts__IdSequentialLookupMatrixIndex,
kbts__matrix_index; its declarations reference kbts__unpacked_lookup from
font/ttf_unpack.h and kbts__feature_id from engine/pipeline.h), font/blob.h
(kbts__BlobTableDataType), engine/iteration.h (kbts__IterateFeatures,
kbts__NextFeature, kbts__IterateLookups, kbts__NextLookup and the iterate
typedefs; its declarations reference kbts__feature_set from engine/pipeline.h
and the font/ttf_tables.h record types), engine/glyph_storage.h (the bump
allocator and the sequential-lookup counts), core/allocator.h
(kbts__DefaultAllocator, kbts__AllocatorAllocate, kbts__AllocatorFree),
core/hash.h (kbts__murmur_state and the murmur helpers) and
engine/glyph_config.h; ucd/tables.h, segment/classification.h,
font/ttf_byteswap.h, font/ttf_byteswap_tables.h (the block uses no DLLIST
macros), font/ttf_classdef.h, font/ttf_byteswap_subtables.h,
engine/script_shaper.h, font/glyph_lookup.h, engine/glyph_list.h,
engine/shape_scratchpad.h, engine/bucketed_glyphs.h, engine/glyph_storage_ops.h,
engine/sequence_lookup.h, engine/gpos_adjust.h, engine/shaper_support.h,
engine/gsub_substitution.h, engine/driver_support.h, engine/shaping_ops.h,
engine/cluster.h, engine/op_reader.h, engine/shape_config.h,
engine/shape_context.h, engine/variation.h, engine/context_font.h and
engine/glyph_storage_lifecycle.h are not needed (the declarations and bodies
reference no UCD/classification/byteswap/classdef/subtable/script-shaper/
glyph-lookup/glyph-list/scratchpad/bucketed/storage-ops/sequence-lookup/GPOS/
shaper-support/gsub/driver/shaping-ops/cluster/op-reader/shape-config/
shape-context/variation/context-font/glyph-storage-lifecycle symbols — the
script_shaper.cpp precedent).