# engine/shape_context contract

Shape-context lifecycle API, extracted verbatim from qor_textshaping.h (plan
Step C). It owns the public sizing, placement, fixed-memory placement, creation
and destruction of `kbts_shape_context`, wiring the context's five arenas to an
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

The block depends on content above the extraction point: the shape-context
struct and the huge-shape-config/existing-shape-config types from core/types.h;
the default and arena allocators, `kbts__InitializeFixedMemoryArena` and
`kbts__FreeArena` from core/allocator.h; the loop and pointer-arithmetic macros
(`KBTS__FOR`, `KBTS__POINTER_OFFSET`, `KBTS__POINTER_AFTER`) from
core/macros.h; `KBTS__DLLIST_SENTINEL_INIT` from font/ttf_byteswap_tables.h; the
`kbts_shape_context_flags` type and `KBTS_SHAPE_CONTEXT_FLAG_NONE` constant from
the aggregate's public section above the extraction point; and
`kbts_DestroyShapeConfig` from engine/shape_config.h, extracted immediately
above. It is included at its extraction point in qor_textshaping.h and must keep
compiling.