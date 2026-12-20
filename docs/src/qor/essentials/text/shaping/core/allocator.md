# core/allocator contract

The allocator and arena subsystem, extracted verbatim from qor_textshaping.h
(plan Step C). It is the module's memory management layer; its symbols are
internal to qor_textshaping, not part of the exported interface (plan Step F).

- `kbts__NullAllocator` / `kbts__DefaultAllocator`: the `kbts_allocator_function`
  entry points. The default allocator routes every KBTS allocation through
  `KBTS_MALLOC` / `KBTS_FREE` (D4: non-QOR allocation, kept in the first pass;
  the consolidated list lives in `shaping/status.md`).
- `kbts__AllocatorAllocate` / `kbts__AllocatorFree`: allocator wrappers that fall
  back to the default allocator when the caller supplies none.
- Arena: `kbts__EnsureArenaInitialized`, `kbts__ArenaPushBlock`,
  `kbts__ArenaBlockIsValid`, `kbts__ClearArena`, `kbts__PushSize`,
  `kbts__BeginLifetime` / `kbts__EndLifetime`, `kbts__MoveArena`,
  `kbts__FreeArena`, `kbts__ArenaAllocator`, `kbts__InitializeFixedMemoryArena`.
  A bump arena over allocator blocks with lifetime scoping and fixed-memory
  initialization.

Per plan Step D the header is declarations-only: the fifteen `static` helpers
left the header as external-linkage definitions in core/allocator.cpp
(de-staticised); the header keeps the five macros verbatim
(`kbts__AllocatorAllocateType`, `kbts__AllocatorAllocateArray`,
`KBTS_ARENA_MIN_BLOCK_SIZE`, `kbts__PushType`, `kbts__PushArray`) and declares
the helpers plainly. The D4 marker travels with `kbts__DefaultAllocator`'s
definition into core/allocator.cpp — the block's one allocation site, where the
default allocator routes KBTS allocations through `KBTS_MALLOC` / `KBTS_FREE`.

The block depends on the `KBTS__DLLIST_SENTINEL_INIT` / `KBTS__DLLIST_REMOVE` /
`KBTS__DLLIST_INSERT_BEFORE` macros from font/ttf_byteswap_tables.h (the arena
bodies splice the block/free-list sentinels), whose declarations pull in
font/ttf_tables.h, font/ttf_unpack.h and font/ttf_byteswap.h transitively;
`kbts__arena_block` / `kbts__arena_lifetime` from core/types.h, which pulls in
engine/pipeline.h transitively (the utf.cpp case); and the `KBTS__*` macros,
`KBTS_MALLOC` / `KBTS_FREE` and `KBTS_ASSERT` from core/macros.h. It is included
at its extraction point in qor_textshaping.h and must keep compiling.