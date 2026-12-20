# engine/shape_direct contract

Shaping driver, extracted verbatim from qor_textshaping.h (plan Step C). It owns
the direct-shaping path: running the op lists over the glyph storage for a run,
the per-cluster loop for complex shapers, and the scratchpad teardown and public
`ShapeDirect` entry points that sit on top of it.

- `kbts__ShapeDirect`: internal (declared in this header, defined in
  engine/shape_direct.cpp) — the shaping driver for one run. It stores
  the normalized variation vector on the scratchpad, ensures glyph-storage
  initialisation, resets the run state (Ip, FeatureStagesRead, OpKind,
  RunDirection, bucket indices) and frees the glyph buckets; for the Tibetan
  shaper it counts input glyphs and seeds the approximate glyph counts. It then
  drains the BEGIN_CLUSTER op loop, and — while the next op is still
  BEGIN_CLUSTER — runs the per-cluster loop: re-bucketing the cluster glyphs,
  `kbts__BeginCluster`, bucket/unbucket filing, the END_CLUSTER and END_SYLLABLE
  op loops, `kbts__EndCluster`, reattaching the cluster to the main glyph list,
  and tracking word breaks; finally it drains the post-clustering ops (Indic
  GPOS and post-passes). Errors on the scratchpad abort the run.
- `kbts_DestroyShapeScratchpad`: public — tears down a shape scratchpad. It
  collects the start-of-allocation bucketed-glyph blocks from the lookup
  buckets, the free-block list and the sentinel into one list, frees them all
  through the scratchpad's allocator, and frees the scratchpad itself when it
  was self-allocated.
- `kbts_ShapeDirect2`: public — run `kbts__ShapeDirect` with a normalized
  variation vector; on success return the active glyph iterator, on error zero
  the output iterator.
- `kbts_ShapeDirect`: public — the convenience entry point over
  `kbts_ShapeDirect2` with no variation vector.

The block depends on content above the extraction point: `kbts__ExecuteOp` from
engine/shaping_ops.h, `kbts__ReadOp` from engine/op_reader.h,
`kbts__BeginCluster`/`kbts__EndCluster` from engine/cluster.h,
`kbts__PushGlyphList`/`kbts__PopGlyphList`/`kbts__FreeGlyphBucket` from
engine/driver_support.h, `kbts__UnbucketGlyph` and `KBTS__FOR_GLYPH` from
engine/glyph_list.h, `kbts__BucketGlyph` from engine/bucketed_glyphs.h,
`kbts__SequentialLookupCount` from engine/glyph_storage.h,
`kbts__EnsureGlyphStorageInitialized` from engine/glyph_storage_lifecycle.h,
`kbts_ActiveGlyphIterator` public through api.h, the `KBTS__OP_KIND_*` kinds from
engine/pipeline.h and `kbts__AllocatorFree` from core/allocator.h; the
`KBTS_SHAPER_TIBETAN` shaper enum and `KBTS_UNICODE_FLAG_PART_OF_WORD` from
definitions.h; the `KBTS__DLLIST_SENTINEL_INIT`/`KBTS__DLLIST_REMOVE`/
`KBTS__DLLIST_INSERT_BEFORE` macros from font/ttf_byteswap_tables.h and the
`kbts__bucketed_glyph_block_header`/`kbts__bucketed_glyph_block` types from
core/types.h; the loop, zero and instrumentation macros from core/macros.h; and
`std::memset` from the standard includes. It is included at its extraction
point in qor_textshaping.h and must keep compiling.

## Step D: declarations-only

The 4 function bodies moved out of this header into `engine/shape_direct.cpp`
(plan Step D). The 3 public functions are declared in `api.h` (kbts_ShapeDirect2
and kbts_ShapeDirect at api.h:88-89, kbts_DestroyShapeScratchpad at api.h:147),
so per the declaration-ownership rule their declarations are not repeated here;
the header declares only the one internal helper `kbts__ShapeDirect`
(de-staticised: the `static` marker drops off) and keeps nothing else — no
typedefs, no macros, no data. The block carries no allocation sites: it frees the
start-of-allocation bucketed-glyph blocks and the scratchpad itself through the
scratchpad's allocator (`kbts__AllocatorFree`), whose allocator defaults to
`kbts__DefaultAllocator` — already marked at `kbts_PlaceShapeContext2` in
engine/shape_context.cpp — so no new D4 marker. The .cpp takes the aggregate
prerequisites in ../ form: definitions.h, api.h, core/macros.h,
engine/pipeline.h (kept for core/types.h's transitive feature-set symbols — the
utf.cpp case), segment/classification.h (pulled in transitively by engine/
cluster.h's `kbts__attach_state`, which carries a `kbts_indic_syllabic_class`
member), core/types.h, font/ttf_tables.h, font/ttf_unpack.h, font/ttf_byteswap.h
and font/ttf_byteswap_tables.h (the DLLIST macros the teardown uses; the
byteswap_tables declarations pull in the byteswap context and the unpacked value
record transitively — the ttf_classdef.cpp case), engine/lookup_filter.h
(`kbts__GlyphIsValid`; its declarations reference `kbts__unpacked_lookup` from
font/ttf_unpack.h and `kbts__feature_id` from engine/pipeline.h),
engine/glyph_list.h, engine/glyph_storage.h, core/allocator.h,
engine/bucketed_glyphs.h, engine/driver_support.h, engine/shaping_ops.h,
engine/cluster.h, engine/op_reader.h, engine/glyph_storage_lifecycle.h and
engine/shape_direct.h; ucd/tables.h, font/ttf_access.h, font/ttf_classdef.h,
font/ttf_byteswap_subtables.h, font/blob.h, engine/script_shaper.h,
font/glyph_lookup.h, engine/iteration.h, engine/shape_scratchpad.h,
engine/glyph_storage_ops.h, engine/sequence_lookup.h, engine/gpos_adjust.h,
engine/shaper_support.h, engine/gsub_substitution.h, core/hash.h,
engine/shape_config.h, engine/shape_context.h, engine/variation.h,
engine/context_font.h, engine/glyph_config.h, engine/shape_api.h,
engine/input_codepoints.h, engine/segmentation.h and engine/shape_input.h are
not needed (the declarations and bodies reference no UCD/accessor/classdef/
subtable/blob/script-shaper/glyph-lookup/iteration/scratchpad/storage-ops/
sequence-lookup/GPOS/shaper-support/gsub/hash/shape-config/shape-context/
variation/context-font/glyph-config/shape-api/input-codepoints/segmentation/
shape-input symbols — the script_shaper.cpp precedent).