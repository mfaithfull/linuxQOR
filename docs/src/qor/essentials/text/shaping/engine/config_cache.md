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
`kbts_CompressShapeConfigBufferSizes`, `kbts_DestroyShapeConfig`) are public and
declared in api.h (api.h:112-121) — engine/shape_config.h now declares only the
internal `kbts__PlaceShapeConfig`; and of the glyph-config API `kbts_SizeOfGlyphConfig`
and `kbts_PlaceGlyphConfig` are public (api.h:135-136) while `kbts__GlyphConfigHash`
is internal (engine/glyph_config.h); the arena subsystem (`kbts__PushType`,
`kbts__PushSize`, `kbts__BeginLifetime`, `kbts__EndLifetime`, `kbts__ArenaAllocator`,
`kbts__AllocatorAllocate`) from core/allocator.h; the cache types
(`kbts__existing_shape_config`, `kbts__existing_shape_config_block`,
`kbts__huge_shape_config`, `kbts__existing_glyph_config`,
`kbts__existing_glyph_config_block`, `kbts__fifo_bin`,
`KBTS__SHAPE_CONFIG_CACHE_BIN_COUNT`, `kbts__ShapeConfigCacheBinSizes`,
`KBTS__GLYPH_CONFIG_CACHE_BIN_SIZE`, `KBTS__HUGE_SHAPE_CONFIG_CAPACITY`),
`kbts__ExistingShapeConfigBlockIsValid` and `kbts__ExistingGlyphConfigBlockIsValid`
from core/types.h; `kbts__LsbPositionOrBitWidth32` and the DLLIST/loop/zero macros
from core/macros.h (the `KBTS__DLLIST_INSERT_BEFORE` macro the block splices the
new blocks into the sentinels with lives in font/ttf_byteswap_tables.h);
`KBTS_SHAPE_ERROR_OUT_OF_MEMORY` from definitions.h; and `std::memcpy`/
`std::memmove`/`std::alignment_of` from the standard includes. It is included at
its extraction point in qor_textshaping.h and must keep compiling.

## Step D conversion (declarations-only)

The 5 function bodies moved out of this header into `engine/config_cache.cpp`
(added to QOR_TEXTSHAPING_CONVERTED_SOURCES, shared by the library and the drift
driver). All five are internal (`kbts__`, none in api.h), so per the
declaration-ownership rule they are declared plainly here — de-staticised (the
four `static` markers on `kbts__UidEquals`, `kbts__FifoBinPush`,
`kbts__FindOrCreateShapeConfig` and `kbts__FindOrCreateGlyphConfig` drop off) and
de-inlined (the `qor_pp_forceinline` marker on `kbts__U32WrappingNewer` drops
off) — as external-linkage definitions in the .cpp. The header keeps the
`kbts__fifo_bin_allocation` typedef (the FIFO-bin allocation result the two
find-or-create engines and `kbts__FifoBinPush` carry by value) and declares
nothing else — no macros, no data. The block carries no static data tables; the
eight D4 markers travel with the block's arena allocations: the
existing-shape-config and existing-glyph-config blocks pushed via ConfigArena
(`kbts__PushType`), the large scratch configs and their compressed-config/scratch
buffers via ScratchArena (`kbts_CreateShapeConfig2`/`kbts__PushSize`), the
config-cache and glyph-config cache bin bases via PermanentArena
(`kbts__PushSize`), and the huge-config creation and its compressed-config memory
via PermanentArena's allocator (`kbts_CreateShapeConfig2`/`kbts__AllocatorAllocate`)
— every arena's allocator defaults to `kbts__DefaultAllocator`, already marked at
`kbts_PlaceShapeContext2` in engine/shape_context.cpp. The in-body notes (the
"This assumes the bin is aligned at least to Alignment." comment, the two "We got
overwritten. Invalidate." comments and the two "We are close to being invalidated.
Copy ourselves to the front." comments) travel verbatim with their definitions.
The .cpp takes the aggregate prerequisites in ../ form: definitions.h (the kbts
types, `KBTS_SHAPE_ERROR_OUT_OF_MEMORY`), api.h (the eight public declarations the
definitions see), core/macros.h (`KBTS__FOR`, `KBTS__ZERO`,
`KBTS__ROUND_UP_POW2`, `kbts__LsbPositionOrBitWidth32`), engine/pipeline.h (kept
for core/types.h's transitive feature-set symbols — the utf.cpp case), core/types.h
(the `kbts_shape_context` struct with its cache members, the existing-config/
existing-glyph-config block/item and huge-config types, `kbts__fifo_bin`, the
cache-size enum/macros and the two block-validity helpers), font/ttf_tables.h,
font/ttf_unpack.h and font/ttf_byteswap.h (pulled in for font/ttf_byteswap_tables.h's
declarations — the `KBTS__DLLIST_INSERT_BEFORE` macro and the byteswap context /
unpacked value record the rest reference, the ttf_classdef.cpp case),
font/ttf_byteswap_tables.h (`KBTS__DLLIST_INSERT_BEFORE`), core/allocator.h
(`kbts__PushType`, `kbts__PushSize`, `kbts__BeginLifetime`, `kbts__EndLifetime`,
`kbts__ArenaAllocator`, `kbts__AllocatorAllocate`; its declarations reference
`kbts__arena_block`/`kbts__arena_lifetime` from core/types.h) and
engine/glyph_config.h (`kbts__GlyphConfigHash`), plus engine/config_cache.h;
ucd/tables.h, segment/classification.h, font/ttf_access.h, font/ttf_classdef.h,
engine/lookup_filter.h, font/ttf_byteswap_subtables.h, font/blob.h,
engine/script_shaper.h, font/glyph_lookup.h, engine/iteration.h, engine/glyph_list.h,
engine/glyph_storage.h, engine/shape_scratchpad.h, engine/bucketed_glyphs.h,
engine/glyph_storage_ops.h, engine/sequence_lookup.h, engine/gpos_adjust.h,
engine/shaper_support.h, engine/gsub_substitution.h, engine/driver_support.h,
engine/shaping_ops.h, engine/cluster.h, engine/op_reader.h, core/hash.h,
engine/shape_config.h, engine/shape_context.h, engine/variation.h,
engine/context_font.h, engine/glyph_storage_lifecycle.h, engine/shape_api.h,
engine/input_codepoints.h, engine/segmentation.h, engine/shape_input.h,
engine/shape_direct.h, engine/shape_run.h and engine/shape_variation.h are not
needed (the declarations and bodies reference no UCD/classification/accessor/
classdef/subtable/blob/script-shaper/glyph-lookup/iteration/glyph-list/glyph-storage/
scratchpad/bucketed/storage-ops/sequence-lookup/GPOS/shaper-support/gsub/driver/
shaping-ops/cluster/op-reader/hash/shape-config/shape-context/variation/context-font/
glyph-storage-lifecycle/shape-api/input-codepoints/segmentation/shape-input/shape-direct/
shape-run/shape-variation symbols — the script_shaper.cpp precedent; the eight
public functions are reached through api.h). Verified: both targets compile
(config_cache.cpp is clean in both; no new warnings), the aggregate still compiles,
the bodies were diffed verbatim against the unmodified reference (region Ln
28988-29472; 396 content lines, zero differences, modulo the four de-staticisings,
the de-inlining, the seven `KBTS_ALIGNOF`->`std::alignment_of`, two
`KBTS_MEMMOVE`->`std::memmove` and two `KBTS_MEMCPY`->`std::memcpy` Step B
substitutions already in the port, the eight added D4 markers and the two
pre-existing trailing-whitespace normalisations at reference Ln 29109 and Ln
29150), and all 20 goldens match (reference and ported, read-only).