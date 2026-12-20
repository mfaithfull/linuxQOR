# engine/glyph_list contract

The glyph linked-list operations, extracted verbatim from qor_textshaping.h
(plan Step C). They sort, iterate, swap and unbucket the doubly-linked glyph
lists the shaping engine keeps, and index glyphs into lookup lists. Its helpers
are internal to the module, not part of the exported interface (plan Step F).

- `kbts__UnbucketGlyph`: detaches a glyph from its bucket and marks its sort
  key deleted (its scratchpad parameter is unused in the original — an
  advisory C4100, kept verbatim per plan D7).
- `kbts__IdLookupListIndex`: clamps a glyph id to a glyph count (no current
  caller; kept verbatim, plan D7).
- `KBTS__DLLIST_SORT`: insertion-sort macro over a `kbts_glyph` list ordered
  by a chosen member, swapping via `KBTS__DLLIST_SWAP`.
- `KBTS__FOR_GLYPH`: iteration macro over the glyphs of a storage sentinel.
- `KBTS__DLLIST_SWAP`: splices two nodes of a `kbts_glyph` doubly-linked list.

Per plan Step D the header is declarations-only: the three helpers left the
header as external-linkage definitions in engine/glyph_list.cpp (the `static`
dropped), and the header keeps the two macros verbatim and declares the three
helpers plainly. The block carries no static data tables and no allocation
sites. With `kbts__IdLookupListIndex` external, its unreferenced-static C4505
noise is gone; the unused-Scratchpad C4100 now attributes to the .cpp.

The block depends on the kbts_glyph and kbts_shape_scratchpad types from
definitions.h, the full kbts__bucketed_glyph struct (the `Glyph->Bucketed->
SortKey` dereference in `kbts__UnbucketGlyph`) from core/types.h, and
KBTS__DELETED_SORT_KEY / KBTS__MIN from core/macros.h; the .cpp takes
engine/pipeline.h for core/types.h's transitive feature-set symbols (the
utf.cpp case). It is included at its extraction point in qor_textshaping.h
and must keep compiling. The bucket machinery and later shaping code consume
these lists.