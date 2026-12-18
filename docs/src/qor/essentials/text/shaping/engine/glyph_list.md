# engine/glyph_list contract

The glyph linked-list operations, extracted verbatim from qor_textshaping.h
(plan Step C). They sort, iterate, swap and unbucket the doubly-linked glyph
lists the shaping engine keeps, and index glyphs into lookup lists. Every
symbol is file-internal, not part of the exported interface (plan Step F).

- `kbts__UnbucketGlyph`: detaches a glyph from its bucket and marks its sort
  key deleted (its scratchpad parameter is unused in the original — an
  advisory C4100, kept verbatim per plan D7).
- `kbts__IdLookupListIndex`: clamps a glyph id to a glyph count (no current
  caller; kept verbatim, plan D7).
- `KBTS__DLLIST_SORT`: insertion-sort macro over a `kbts_glyph` list ordered
  by a chosen member, swapping via `KBTS__DLLIST_SWAP`.
- `KBTS__FOR_GLYPH`: iteration macro over the glyphs of a storage sentinel.
- `KBTS__DLLIST_SWAP`: splices two nodes of a `kbts_glyph` doubly-linked list.

The block depends on the kbts_glyph type from the public declarations, the
kbts_shape_scratchpad type from earlier content in qor_textshaping.h, and
KBTS__DELETED_SORT_KEY / KBTS__MIN from core/macros.h; it is included at its
extraction point in qor_textshaping.h and must keep compiling. The bucket
machinery and later shaping code consume these lists.