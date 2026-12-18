# engine/shape_direct contract

Shaping driver, extracted verbatim from qor_textshaping.h (plan Step C). It owns
the direct-shaping path: running the op lists over the glyph storage for a run,
the per-cluster loop for complex shapers, and the scratchpad teardown and public
`ShapeDirect` entry points that sit on top of it.

- `kbts__ShapeDirect`: file-internal — the shaping driver for one run. It stores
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
`kbts__PushGlyphList`/`kbts__PopGlyphList`/`kbts__UnbucketGlyph` from
engine/glyph_list.h, `kbts__BucketGlyph` from engine/bucketed_glyphs.h,
`kbts__SequentialLookupCount` from engine/glyph_storage.h,
`kbts__EnsureGlyphStorageInitialized`/`kbts_ActiveGlyphIterator` from
engine/glyph_storage_lifecycle.h, `kbts__FreeGlyphBucket` still in the
aggregate, the `KBTS__OP_KIND_*` kinds from engine/pipeline.h and
`kbts__AllocatorFree` from core/allocator.h; the `KBTS_SHAPER_TIBETAN` shaper
enum and `KBTS_UNICODE_FLAG_PART_OF_WORD` from the aggregate public section;
the loop, DLLIST, zero and instrumentation macros from core/macros.h; and
`std::memset` from the standard includes. It is included at its extraction
point in qor_textshaping.h and must keep compiling.