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