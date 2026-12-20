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

## Step D conversion (declarations-only)

All eight functions are internal (`kbts__`, none declared in api.h), so the
header now declares them plainly and the bodies moved verbatim to
engine/bucketed_glyphs.cpp (added to QOR_TEXTSHAPING_CONVERTED_SOURCES, shared
by the library and the drift driver). The six `static` helpers and the
`qor_pp_noinline` / `qor_pp_forceinline` markers (kbts__BucketGlyphBlocks,
kbts__GsubMutate) drop off — they are external-linkage definitions now, so
inlining is per-TU only (the accepted Step D consequence). The block carries no
static data tables; the `// @Speed: Use merge sort?` and
`// Out-of-bounds glyphs traverse every lookup, I guess.` notes travel verbatim
with their definitions. The D4 marker travels with kbts__NewBucketedGlyphBlock's
kbts__AllocatorAllocate call (the block's one allocation site, where new
bucketed-glyph blocks are allocated through the scratchpad's allocator, which
defaults to kbts__DefaultAllocator). The .cpp takes the aggregate prerequisites
in ../ form: definitions.h, api.h, core/macros.h, engine/pipeline.h (kept for
core/types.h's transitive feature-set symbols — the utf.cpp case), core/types.h,
font/ttf_tables.h, font/ttf_unpack.h, font/ttf_byteswap.h,
font/ttf_byteswap_tables.h (the KBTS__DLLIST_INSERT_BEFORE / KBTS__DLLIST_REMOVE
macros the bodies use to splice the block sentinels; the byteswap_tables
declarations pull in ttf_tables, ttf_unpack and ttf_byteswap transitively — the
allocator.cpp case), engine/lookup_filter.h (kbts__IdSequentialLookupMatrixIndex
and kbts__matrix_index; its declarations also reference kbts__unpacked_lookup
from ttf_unpack.h), font/blob.h (kbts__GlyphClasses), engine/glyph_list.h
(kbts__UnbucketGlyph), engine/glyph_storage.h (kbts__SequentialLookupCount),
core/allocator.h (kbts__AllocatorAllocate) and engine/bucketed_glyphs.h;
ucd/tables.h, segment/classification.h, font/ttf_access.h,
font/ttf_classdef.h, font/ttf_byteswap_subtables.h, engine/script_shaper.h,
font/glyph_lookup.h and engine/iteration.h are not needed (the bodies reference
no UCD/classification/accessor/classdef/subtable/script-shaper/glyph-lookup/
iteration symbols — the script_shaper.cpp precedent).