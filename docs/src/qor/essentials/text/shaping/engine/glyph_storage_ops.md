# engine/glyph_storage_ops contract

The glyph storage-management operations, extracted verbatim from
qor_textshaping.h (plan Step C). They manage the glyph lifecycle within the
shaping glyph storage: insertion around an anchor, freeing, and copying that
preserves links. Every symbol is file-internal, not part of the exported
interface (plan Step F).

- `kbts__InsertGlyph`: takes a glyph from the storage free list or pushes one
  from the arena, copies the base glyph if given (clearing its bucketing
  information), and splices it before or after the anchor.
- `kbts__InsertGlyphBefore` / `kbts__InsertGlyphAfter`: thin wrappers around
  `kbts__InsertGlyph`.
- `kbts__FreeGlyph`: unlinks a glyph, repairs the scratchpad's
  lookup-one-past-last and cluster sentinels if it was one of them, un-buckets
  it and returns it to the storage free list.
- `kbts__SetGlyphPreserveLinksAndUserId`: copies a source glyph over a
  destination while preserving its Prev/Next links and user id.

The block depends on the kbts_glyph_storage type from the public declarations,
the DLLIST macros from font/ttf_byteswap_tables.h, the arena push macros from
core/allocator.h and kbts__UnbucketGlyph from engine/glyph_list.h; it is
included at its extraction point in qor_textshaping.h and must keep compiling.

## Step D conversion (declarations-only)

All five functions are internal (`kbts__`, none declared in api.h), so the
header now declares them plainly and the bodies moved verbatim to
engine/glyph_storage_ops.cpp (added to QOR_TEXTSHAPING_CONVERTED_SOURCES, shared
by the library and the drift driver). The five `static` markers drop off — they
are external-linkage definitions now, so inlining is per-TU only (the accepted
Step D consequence). The block carries no static data tables; the
`// No matter what, clear bucketing information on new glyphs.` note travels
verbatim with kbts__InsertGlyph's definition. The D4 marker travels with
kbts__InsertGlyph's kbts__PushType call (the block's one allocation site, where
a glyph is pushed from Storage->Arena when the free list is empty and the arena's
allocator defaults to kbts__DefaultAllocator). The .cpp takes the aggregate
prerequisites in ../ form: definitions.h (kbts_glyph, kbts_glyph_storage), api.h,
core/macros.h, engine/pipeline.h (kept for core/types.h's transitive feature-set
symbols — the utf.cpp case), core/types.h (the full kbts_shape_scratchpad struct),
font/ttf_tables.h, font/ttf_unpack.h, font/ttf_byteswap.h,
font/ttf_byteswap_tables.h (the KBTS__DLLIST_REMOVE / KBTS__DLLIST_INSERT_BEFORE
macros the bodies use; the byteswap_tables declarations pull in ttf_tables,
ttf_unpack and ttf_byteswap transitively — the ttf_classdef.cpp case),
engine/glyph_list.h (kbts__UnbucketGlyph), core/allocator.h (kbts__PushType) and
engine/glyph_storage_ops.h; ucd/tables.h, segment/classification.h,
font/ttf_access.h, font/ttf_classdef.h, engine/lookup_filter.h,
font/ttf_byteswap_subtables.h, font/blob.h, engine/script_shaper.h,
font/glyph_lookup.h, engine/iteration.h, engine/glyph_storage.h,
engine/shape_scratchpad.h and engine/bucketed_glyphs.h are not needed (the
declarations and bodies reference no UCD/classification/accessor/classdef/
lookup-filter/subtable/blob/script-shaper/glyph-lookup/iteration/glyph-storage/
shape-scratchpad/bucketed-glyphs symbols — the script_shaper.cpp precedent).