# core/allocator contract

The allocator and arena subsystem, extracted verbatim from qor_textshaping.h
(plan Step C). It is the module's memory management layer; the functions are
file-static and internal to qor_textshaping, not part of the exported interface
(plan Step F).

- `kbts__NullAllocator` / `kbts__DefaultAllocator`: the `kbts_allocator_function`
  entry points. The default allocator routes every KBTS allocation through
  `KBTS_MALLOC` / `KBTS_FREE` (D4: non-QOR allocation, kept in the first pass and
  marked here; the consolidated list lives in `shaping/status.md`).
- `kbts__AllocatorAllocate` / `kbts__AllocatorFree`: allocator wrappers that fall
  back to the default allocator when the caller supplies none.
- Arena: `kbts__EnsureArenaInitialized`, `kbts__ArenaPushBlock`,
  `kbts__ArenaBlockIsValid`, `kbts__ClearArena`, `kbts__PushSize`,
  `kbts__BeginLifetime` / `kbts__EndLifetime`, `kbts__MoveArena`,
  `kbts__FreeArena`, `kbts__ArenaAllocator`, `kbts__InitializeFixedMemoryArena`.
  A bump arena over allocator blocks with lifetime scoping and fixed-memory
  initialization.

The block is a guarded transformation of the original (plan D7); it is included
at its extraction point in qor_textshaping.h and must keep compiling.