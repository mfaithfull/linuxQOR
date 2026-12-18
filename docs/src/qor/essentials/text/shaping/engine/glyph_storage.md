# engine/glyph_storage contract

The glyph-storage and shaping-state declarations, extracted verbatim from
qor_textshaping.h (plan Step C). They are the support layer the scratchpad
placement and bucketed-glyph machinery build on. Every symbol is file-internal,
not part of the exported interface (plan Step F).

- `kbts__ShaperOpLists`: the per-shaper operation-list table (default, Arabic
  rclt, Hangul, Indic, Khmer, Myanmar, Tibetan, USE), referenced when the
  shape config is baked.
- `kbts__gsub_frame`: the frame for nested GSUB lookups (input glyph, start
  index, lookup/subtable indices, sequence-lookup records).
- `kbts__pointer_bump_allocator` with `kbts__PointerBumpAllocator`,
  `kbts__PointerPush` and the `kbts__PointerPushType` / `kbts__PointerPushArray`
  macros: aligned bump allocation over a memory region, used to place the
  shape scratchpad.
- `kbts__GsubSequentialLookupCount` and `kbts__SequentialLookupCount`: the
  feature-stage sequential-lookup counts of the shape config.

The block depends on the op-list tables and kbts__op_list type from earlier
content in qor_textshaping.h, the sequence-lookup record types from
font/ttf_tables.h, and the kbts_* type macros from core/macros.h; it is
included at its extraction point in qor_textshaping.h and must keep compiling.