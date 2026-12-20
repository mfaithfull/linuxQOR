# engine/context_font contract

Context-font management, extracted verbatim from qor_textshaping.h (plan
Step C) and decomposed into a declarations-only header plus its TU (plan Step
D). It owns the shaping context's font stack: minting and resolving
context-font handles, applying variation settings to a pushed font, and the
public push/pop/font-from-file/font-from-memory API. The internal
`kbts__ShapePushFont` helper was moved here from above the variation include so
the whole subsystem lives in one fragment.

- `kbts__ShapePushFont`: internal — pushes a font slot onto the context's
  font arena. When the current block is full it allocates a new
  `kbts__context_font_block`, links it before the FontBlockSentinel and zeroes
  the generations; then claims the next slot, stamps its arena lifetime, bumps
  its generation, zeroes its info and mints the caller's handle as
  `(Generation << 16) | FontIndex`. Returns null (setting
  KBTS_SHAPE_ERROR_OUT_OF_MEMORY) if the arena cannot supply a block.
- `kbts__GetContextFont`: internal — resolves a context-font handle (index
  = handle & 0xFFFF, generation = handle >> 16) by walking the font-block list,
  returning the slot only when its generation matches.
- `kbts__shape_set_font_variations_flags`: NONE and
  SET_TO_DEFAULT_IF_NOT_EXPLICITLY_SET.
- `kbts__ShapeSetFontVariations`: internal — for each axis of the context
  font, looks up the caller's variation by tag (falling back to the axis default
  when not found and the set-to-default flag is set) and writes it into the
  font's variation vector, marking the info VARIATIONS_DIRTY.
- `kbts_ShapeSetFontVariations`: public — the above with no flags.
- `kbts__InitializeContextFont`: internal — asserts the font has a blob,
  binds it to the context font, reads its axis count and allocates the variation
  vector in the FontArena.
- `kbts_ShapePushFont2` / `kbts_ShapePushFont`: public — push an existing font
  onto the context (ShapePushFont → InitializeContextFont →
  ShapeSetFontVariations with the set-to-default flag) and optionally output the
  context-font handle.
- `kbts_ShapePopFont`: public — pops the most recent font slot, ending its
  lifetime (and removing the block when it was that block's first slot) and
  decrementing FontCount; returns the popped font.
- `kbts_ShapePushFontFromFile2` / `kbts_ShapePushFontFromFile`: public — push a
  context-font slot, allocate a `kbts_font` in the FontArena and load it from a
  file via `kbts_FontFromFile`, then initialize and set variations; on load error
  it pops the slot and returns null.
- `kbts_ShapePushFontFromMemory2` / `kbts_ShapePushFontFromMemory`: public — push
  a context-font slot, allocate a `kbts_font`, load it from memory via
  `kbts_LoadFont` (placing the blob with `kbts_PlaceBlob` when the loader asks
  for one), then initialize and set variations; on error it pops the slot. Note
  this pair does not write back its `ContextFontHandle_` out-parameter (the
  original leaves it unreferenced).
- `kbts__InternContextFontInfo`: internal — intern a context-font's variation
  info into the scratch arena: with no font info it returns the context's dummy
  font info; otherwise it reuses the existing interned record when present and
  clean, else allocates a new `kbts__interned_context_font_info` (reusing or
  copying the variation vector), hashes the font pointer and the variation axis
  values with Murmur, caches the record on the font info, clears
  KBTS__CONTEXT_FONT_FLAG_VARIATIONS_DIRTY and returns it; returns null (setting
  KBTS_SHAPE_ERROR_OUT_OF_MEMORY) if the arena cannot supply the record or the
  variation vector.

Per plan Step D the header is declarations-only: it declares the five internal
helpers plainly (de-staticised: the `static` markers drop off) and keeps the
`kbts__shape_set_font_variations_flags` typedef/enum. The eight public functions
carry no marker in the port (KBTS_EXPORT gone in Step B); per the
declaration-ownership rule their declarations live in api.h — seven were already
there (the ShapePushFont*/ShapePopFont family, api.h:48-54), and
`kbts_ShapeSetFontVariations` was KBTS_EXPORT in the original with no
declaration anywhere in the port, so it is added to api.h between
`kbts_ShapeSetFontVariationVector` and `kbts_ShapeSetFontVariation` (its
CONTEXT:VARIATIONS position in the original): the definitions in
context_font.cpp see it through api.h. The thirteen bodies left the header as
external-linkage definitions in engine/context_font.cpp. The block carries no
static data tables; the five D4 markers travel with the block's arena
allocations — `kbts__ShapePushFont` (new context-font blocks via the FontArena),
`kbts__InitializeContextFont` (the variation vector via the FontArena),
`kbts_ShapePushFontFromFile2` (the `kbts_font` via the FontArena),
`kbts_ShapePushFontFromMemory2` (the `kbts_font` via the FontArena and the
scratch/output blob buffers via the Scratch/Font arenas) and
`kbts__InternContextFontInfo` (the interned record and the variation vector via
the ScratchArena); every arena's allocator defaults to kbts__DefaultAllocator,
already marked at kbts_PlaceShapeContext2 in engine/shape_context.cpp.

The TU takes only the prerequisites its declarations and body reach, in
aggregate order: definitions.h (KBTS_SHAPE_ERROR_OUT_OF_MEMORY, the
`kbts_load_font_state`/`kbts_load_font_error` types and
KBTS_LOAD_FONT_ERROR_NEED_TO_CREATE_BLOB, `kbts_font`, `kbts_variation`, the
`kbts_u*` type macros), api.h (the public declarations the definitions see, plus
`kbts_GetVariationInfo`, `kbts_GetVariationAxisInfo`, `kbts_FontFromFile`,
`kbts_LoadFont`, `kbts_PlaceBlob`), core/macros.h (`KBTS__FOR`, `KBTS__ZERO_TYPE`,
`KBTS_ASSERT`), engine/pipeline.h (kept for core/types.h's transitive
feature-set/op-list symbols — the utf.cpp case), core/types.h (the
context-font/block/header, context-font-info and interned-context-font-info
types, KBTS__CONTEXT_FONTS_PER_BLOCK, KBTS__CONTEXT_FONT_FLAG_VARIATIONS_DIRTY
and the `kbts_shape_context` struct), font/ttf_tables.h, font/ttf_unpack.h and
font/ttf_byteswap.h (pulled in for font/ttf_byteswap_tables.h's declarations —
`kbts__ByteSwapValueRecord` references `kbts__unpacked_value_record` and the
rest reference the byteswap context and the GSUB/GPOS records — the
ttf_classdef.cpp case), font/ttf_byteswap_tables.h (`KBTS__DLLIST_INSERT_BEFORE`
/ `KBTS__DLLIST_REMOVE`), core/allocator.h (`kbts__BeginLifetime`,
`kbts__EndLifetime`, `kbts__PushType`, `kbts__PushArray`, `kbts__PushSize`,
`kbts__ArenaAllocator`), core/hash.h (`kbts__murmur_state`, `kbts__MurmurBegin`,
`kbts__MurmurAbsorb`, `kbts__MurmurFinalize`) and engine/context_font.h itself.
ucd/tables.h, segment/classification.h, font/ttf_access.h, font/ttf_classdef.h,
engine/lookup_filter.h, font/ttf_byteswap_subtables.h, font/blob.h,
engine/script_shaper.h, font/glyph_lookup.h, engine/iteration.h,
engine/glyph_list.h, engine/glyph_storage.h, engine/shape_scratchpad.h,
engine/bucketed_glyphs.h, engine/glyph_storage_ops.h, engine/sequence_lookup.h,
engine/gpos_adjust.h, engine/shaper_support.h, engine/gsub_substitution.h,
engine/driver_support.h, engine/shaping_ops.h, engine/cluster.h,
engine/op_reader.h, engine/shape_config.h, engine/shape_context.h and
engine/variation.h are not needed (the declarations and bodies reference no
UCD/classification/accessor/classdef/lookup-filter/subtable/blob/script-shaper/
glyph-lookup/iteration/glyph-list/glyph-storage/scratchpad/bucketed/
storage-ops/sequence-lookup/GPOS/shaper-support/gsub/driver/shaping-ops/cluster/
op-reader/shape-config/shape-context/variation symbols — the script_shaper.cpp
precedent; `kbts_GetVariationInfo`/`kbts_GetVariationAxisInfo` are public and
reached through api.h). It is included at its extraction point in
qor_textshaping.h and must keep compiling.