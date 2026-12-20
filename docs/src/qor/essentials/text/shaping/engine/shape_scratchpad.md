# engine/shape_scratchpad contract

The shape-scratchpad placement subsystem, extracted verbatim from
qor_textshaping.h (plan Step C). It sizes, places and creates the per-shape
scratchpad holding the glyph decomposition buffer, the GSUB frame stack and
the glyph-lookup buckets. These are public (non-static) functions of the
ported header; the exported interface is decided in plan Step F.

- `kbts_SizeOfShapeScratchpad`: the byte size of a scratchpad for a config.
- `kbts_PlaceShapeScratchpad`: bump-places a scratchpad over caller memory,
  wires the allocator (defaulting to kbts__DefaultAllocator), fills the blob
  counts and matrices and initialises the bucket sentinels.
- `kbts_PlaceShapeScratchpadFixedMemory`: places a scratchpad plus a fixed
  arena over one fixed memory block.
- `kbts_CreateShapeScratchpad`: allocates and places a self-allocated
  scratchpad through the caller's allocator.

The block depends on the bump allocator and lookup counts from
engine/glyph_storage.h, the allocator and arena layer from core/allocator.h,
the bucket-header and blob/gdef types from earlier content, the DLLIST
sentinel macros from font/ttf_byteswap_tables.h, and the macros from
core/macros.h; it is included at its extraction point in qor_textshaping.h
and must keep compiling.

## Step D conversion (declarations-only)

All four functions are public (`KBTS_EXPORT` in the original, declared in
api.h), and the block carries no internal helpers, typedefs or macros, so the
header now declares nothing and keeps an empty namespace block — the
font/glyph_lookup.h outcome. The four bodies moved verbatim to
engine/shape_scratchpad.cpp (added to QOR_TEXTSHAPING_CONVERTED_SOURCES, shared
by the library and the drift driver) and see their declarations through api.h.
The D4 marker travels with kbts_PlaceShapeScratchpad's
kbts__DefaultAllocator fallback (the block's one allocation site, where a
scratchpad placed without a caller-supplied allocator routes through the
default allocator). The .cpp takes the aggregate prerequisites in ../ form:
definitions.h, api.h, core/macros.h, engine/pipeline.h (kept for core/types.h's
transitive feature-set symbols — the utf.cpp case), core/types.h,
font/ttf_tables.h, font/ttf_unpack.h, font/ttf_byteswap.h,
font/ttf_byteswap_tables.h (the DLLIST sentinel macros, whose declarations pull
in ttf_tables, ttf_unpack and ttf_byteswap transitively — the allocator.cpp
case), font/blob.h, engine/glyph_storage.h, core/allocator.h and
engine/shape_scratchpad.h; ucd/tables.h, segment/classification.h,
font/ttf_access.h, font/ttf_classdef.h, engine/lookup_filter.h,
font/ttf_byteswap_subtables.h, engine/script_shaper.h, font/glyph_lookup.h,
engine/iteration.h and engine/glyph_list.h are not needed (the bodies reference
no UCD/classification/accessor/classdef/lookup-filter/subtable/script-shaper/
glyph-lookup/iteration/glyph-list symbols — the script_shaper.cpp precedent).