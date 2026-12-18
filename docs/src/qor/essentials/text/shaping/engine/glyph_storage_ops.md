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