# engine/bucketed_glyphs contract

The bucketed-glyph subsystem, extracted verbatim from qor_textshaping.h
(plan Step C). It files glyphs into per-sequential-lookup buckets during
shaping, re-buckets them after substitution, sorts buckets and frees
fully-deleted blocks. kbts__GsubMutate is non-static; the rest are
file-internal. The exported interface is decided in plan Step F.

- Block management: `kbts__NewBucketedGlyphBlock` (takes a block from the
  free list or allocates a new batch) and `kbts__FreeBucketedGlyphBlock`.
- Bucketing: `kbts__InsertGlyphIntoBucket`, `kbts__BucketGlyphBlocks` (the
  matrix form) and `kbts__BucketGlyph` (block-indexed, plain and
  per-glyph-config paths), plus `kbts__GsubMutate`, which re-buckets a glyph
  after a GSUB substitution changes its id.
- Bucket maintenance: `kbts__BucketedGlyphIsValid` and `kbts__SortGlyphBucket`
  (insertion sort by sort key, collapsing fully-deleted blocks).

The block depends on the glyph-list operations from engine/glyph_list.h, the
lookup counts and bump allocator from engine/glyph_storage.h, the matrix
indexing from engine/lookup_filter.h, the allocator layer from
core/allocator.h, the bucket and glyph types from earlier content, and the
macros from core/macros.h; it is included at its extraction point in
qor_textshaping.h and must keep compiling.