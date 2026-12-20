# engine/shape_context contract

Shape-context lifecycle API, extracted verbatim from qor_textshaping.h (plan
Step C) and decomposed into a declarations-only header plus its TU (plan Step D).
It owns the public sizing, placement, fixed-memory placement, creation and
destruction of `kbts_shape_context`, wiring the context's five arenas to an
allocator and initialising its list sentinels.

- `kbts_SizeOfShapeContext`: public — returns `sizeof(kbts_shape_context)`.
- `kbts_PlaceShapeContext2`: places a context into caller memory. Falls back to
  `kbts__DefaultAllocator` when no allocator is given, zeroes the context, wires
  the Permanent, Font, Config and Scratch arenas and `GlyphStorage.Arena` to the
  allocator, records `PublicFlags`, and initialises the three DLLIST sentinels
  (existing shape-config block, existing glyph-config block, font block).
- `kbts_PlaceShapeContext`: public — placement with
  `KBTS_SHAPE_CONTEXT_FLAG_NONE`.
- `kbts_PlaceShapeContextFixedMemory2`: places a context carved out of a fixed
  memory block. Requires the block to be at least `sizeof(kbts_arena) +
  sizeof(kbts_shape_context)`; carves the arena from the tail of the block with
  `KBTS__POINTER_OFFSET`, initialises it with `kbts__InitializeFixedMemoryArena`
  over the remaining bytes, then places the context using
  `kbts__ArenaAllocator` as its allocator. Returns null when the block is too
  small.
- `kbts_PlaceShapeContextFixedMemory`: public — fixed-memory placement with
  `KBTS_SHAPE_CONTEXT_FLAG_NONE`.
- `kbts_CreateShapeContext2`: allocates a context through the caller's allocator
  (or `kbts__DefaultAllocator`), places it, and records the allocator in
  `SelfAllocator`/`SelfAllocatorData` so destruction can free it.
- `kbts_CreateShapeContext`: public — creation with
  `KBTS_SHAPE_CONTEXT_FLAG_NONE`.
- `kbts_DestroyShapeContext`: destroys every huge shape config still held in the
  context (walking `HugeShapeConfigs` and destroying each entry's existing
  config via `kbts_DestroyShapeConfig`), frees all five arenas through
  `kbts__FreeArena`, and frees the context itself when it was created with a
  `SelfAllocator`.

Per plan Step D the header is declarations-only: all eight functions are public
(declared in api.h:40-47, the single source for public declarations) and are not
repeated here, so the header declares nothing and keeps an empty namespace block —
the third subsystem header to end up with no declarations (font/glyph_lookup.h and
engine/shape_scratchpad.h were the first two). The eight bodies left the header as
external-linkage definitions in engine/shape_context.cpp; none carried a `static` or
inline marker, so there is nothing to de-staticise. The block carries no static data
tables; the two D4 markers travel with the block's two `kbts__DefaultAllocator`
fallbacks — `kbts_PlaceShapeContext2` (the five arenas and `GlyphStorage.Arena` are
wired to the default allocator when no allocator is given) and
`kbts_CreateShapeContext2` (a context created without a caller-supplied allocator is
allocated through the default allocator).

The TU takes only the prerequisites its declarations and body reach, in aggregate
order: definitions.h, api.h (the public declarations the definitions see, plus
`kbts_DestroyShapeConfig`), core/macros.h (`KBTS__FOR`, `KBTS__POINTER_OFFSET`,
`KBTS__POINTER_AFTER`), engine/pipeline.h (kept for core/types.h's transitive
feature-set/op-list symbols — the utf.cpp case), core/types.h (the
`kbts_shape_context` struct and the huge/existing shape-config types),
font/ttf_tables.h, font/ttf_unpack.h, font/ttf_byteswap.h and
font/ttf_byteswap_tables.h (`KBTS__DLLIST_SENTINEL_INIT`; the byteswap_tables
declarations pull in the byteswap context and the unpacked value record
transitively — the ttf_classdef.cpp case), core/allocator.h
(`kbts__DefaultAllocator`, `kbts__InitializeFixedMemoryArena`,
`kbts__ArenaAllocator`, `kbts__AllocatorAllocate`, `kbts__FreeArena`,
`kbts__AllocatorFree`) and engine/shape_context.h itself. ucd/tables.h,
segment/classification.h, font/ttf_access.h, font/ttf_classdef.h,
engine/lookup_filter.h, font/ttf_byteswap_subtables.h, font/blob.h,
engine/script_shaper.h, font/glyph_lookup.h, engine/iteration.h, engine/glyph_list.h,
engine/glyph_storage.h, engine/shape_scratchpad.h, engine/bucketed_glyphs.h,
engine/glyph_storage_ops.h, engine/sequence_lookup.h, engine/gpos_adjust.h,
engine/shaper_support.h, engine/gsub_substitution.h, engine/driver_support.h,
engine/shaping_ops.h, engine/cluster.h, engine/op_reader.h, core/hash.h and
engine/shape_config.h are not needed (the declarations and bodies reference no
UCD/classification/accessor/classdef/lookup-filter/subtable/blob/script-shaper/
glyph-lookup/iteration/glyph-list/glyph-storage/scratchpad/bucketed/storage-ops/
sequence-lookup/GPOS/shaper-support/gsub/driver/shaping-ops/cluster/op-reader/hash/
shape-config symbols — the script_shaper.cpp precedent; `kbts_DestroyShapeConfig` is
public and reached through api.h). It is included at its extraction point in
qor_textshaping.h and must keep compiling.