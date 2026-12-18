# engine/config_cache contract

Shape-config and glyph-config cache, extracted verbatim from qor_textshaping.h
(plan Step C). It owns the context's config caches: the FIFO-bin allocation
machinery, the UID comparison and wrap-around timestamp helpers, and the
find-or-create engines that hand a shaped run its shape config and its glyph
configs.

- `kbts__UidEquals`: file-internal — compare two `kbts_uid`s word by word.
- `kbts__fifo_bin_allocation`: the FIFO-bin allocation result (pointer + write
  cursor).
- `kbts__FifoBinPush`: file-internal — bump-allocate `Size` bytes (aligned to
  `Alignment`) from a power-of-two FIFO bin, wrapping to the bin base when the
  allocation would overrun it and advancing the bin's write cursor.
- `kbts__U32WrappingNewer`: file-internal — wrap-around-safe "A is newer than
  B" test for the cache timestamps.
- `kbts__FindOrCreateShapeConfig`: file-internal — the cache engine. On the
  32nd call it sweeps the existing-config blocks and clears entries whose bin
  has been overwritten; then it hashes the requested config identity via
  `kbts_PlaceShapeConfig2`, scans the existing blocks for a matching font hash
  + UID, and either reuses the cached config (copying it to the front of its bin
  when it is close to invalidation) or creates a new one — into a cache bin when
  it fits, or into the huge-config path (evicting the oldest huge config when
  the huge-config list is full) otherwise. Large configs (>2048 bytes) are built
  on the scratch arena and compressed via `kbts_CompressShapeConfig` before
  caching. Returns the config, or 0 with `KBTS_SHAPE_ERROR_OUT_OF_MEMORY`.
- `kbts__FindOrCreateGlyphConfig`: file-internal — the glyph-config cache
  engine (appended in a later cut). On the 32nd call it sweeps the existing
  glyph-config blocks and clears entries whose single cache bin has been
  overwritten; then it hashes the requested config via `kbts__GlyphConfigHash`,
  scans the existing blocks for a matching hash, and either reuses the cached
  glyph config (copying it to the front of the bin when it is close to
  invalidation) or allocates a new one from `Context->GlyphConfigCacheBin` via
  `kbts_PlaceGlyphConfig`. Returns the glyph config, or 0 with
  `KBTS_SHAPE_ERROR_OUT_OF_MEMORY`.

The block depends on content above the extraction point: the shape-config
lifecycle and compression API (`kbts_PlaceShapeConfig2`, `kbts_SizeOfShapeConfig2`,
`kbts_CreateShapeConfig2`, `kbts_CompressShapeConfig`,
`kbts_CompressShapeConfigBufferSizes`, `kbts_DestroyShapeConfig`) from
engine/shape_config.h and the glyph-config lifecycle API (`kbts__GlyphConfigHash`,
`kbts_SizeOfGlyphConfig`, `kbts_PlaceGlyphConfig`) from engine/glyph_config.h;
the arena subsystem (`kbts__PushType`, `kbts__PushSize`, `kbts__BeginLifetime`,
`kbts__EndLifetime`, `kbts__ArenaAllocator`, `kbts__AllocatorAllocate`) from
core/allocator.h; the cache types (`kbts__existing_shape_config`,
`kbts__existing_shape_config_block`, `kbts__huge_shape_config`,
`kbts__existing_glyph_config`, `kbts__existing_glyph_config_block`,
`kbts__fifo_bin`, `KBTS__SHAPE_CONFIG_CACHE_BIN_COUNT`,
`kbts__ShapeConfigCacheBinSizes`, `KBTS__GLYPH_CONFIG_CACHE_BIN_SIZE`,
`KBTS__HUGE_SHAPE_CONFIG_CAPACITY`), `kbts__ExistingShapeConfigBlockIsValid` and
`kbts__ExistingGlyphConfigBlockIsValid` from core/types.h; `kbts__LsbPositionOrBitWidth32`
and the DLLIST/loop/zero macros from core/macros.h; `KBTS_SHAPE_ERROR_OUT_OF_MEMORY`
from the aggregate public section; and `std::memcpy`/`std::memmove`/
`std::alignment_of` from the standard includes. It is included at its extraction
point in qor_textshaping.h and must keep compiling.