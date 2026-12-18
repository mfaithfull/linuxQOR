# engine/context_font contract

Context-font management, extracted verbatim from qor_textshaping.h (plan Step
C). It owns the shaping context's font stack: minting and resolving
context-font handles, applying variation settings to a pushed font, and the
public push/pop/font-from-file/font-from-memory API. The internal
`kbts__ShapePushFont` helper was moved here from above the variation include so
the whole subsystem lives in one fragment.

- `kbts__ShapePushFont`: file-internal — pushes a font slot onto the context's
  font arena. When the current block is full it allocates a new
  `kbts__context_font_block`, links it before the FontBlockSentinel and zeroes
  the generations; then claims the next slot, stamps its arena lifetime, bumps
  its generation, zeroes its info and mints the caller's handle as
  `(Generation << 16) | FontIndex`. Returns null (setting
  KBTS_SHAPE_ERROR_OUT_OF_MEMORY) if the arena cannot supply a block.
- `kbts__GetContextFont`: file-internal — resolves a context-font handle (index
  = handle & 0xFFFF, generation = handle >> 16) by walking the font-block list,
  returning the slot only when its generation matches.
- `kbts__shape_set_font_variations_flags`: NONE and
  SET_TO_DEFAULT_IF_NOT_EXPLICITLY_SET.
- `kbts__ShapeSetFontVariations`: file-internal — for each axis of the context
  font, looks up the caller's variation by tag (falling back to the axis default
  when not found and the set-to-default flag is set) and writes it into the
  font's variation vector, marking the info VARIATIONS_DIRTY.
- `kbts_ShapeSetFontVariations`: public — the above with no flags.
- `kbts__InitializeContextFont`: file-internal — asserts the font has a blob,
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
- `kbts__InternContextFontInfo`: file-internal — intern a context-font's variation
  info into the scratch arena: with no font info it returns the context's dummy
  font info; otherwise it reuses the existing interned record when present and
  clean, else allocates a new `kbts__interned_context_font_info` (reusing or
  copying the variation vector), hashes the font pointer and the variation axis
  values with Murmur, caches the record on the font info, clears
  KBTS__CONTEXT_FONT_FLAG_VARIATIONS_DIRTY and returns it; returns null (setting
  KBTS_SHAPE_ERROR_OUT_OF_MEMORY) if the arena cannot supply the record or the
  variation vector.

The block depends on content above the extraction point: the variation queries
(`kbts_GetVariationInfo`, `kbts_GetVariationAxisInfo`) from engine/variation.h;
the shape-context, context-font/block/header, font and interned-context-font-info
(`kbts__interned_context_font_info`) types plus KBTS__CONTEXT_FONTS_PER_BLOCK and
KBTS__CONTEXT_FONT_FLAG_VARIATIONS_DIRTY from core/types.h; the arena
lifetime/push/allocator helpers (`kbts__BeginLifetime`, `kbts__EndLifetime`,
`kbts__PushType`, `kbts__PushArray`, `kbts__PushSize`, `kbts__ArenaAllocator`) from
core/allocator.h; the Murmur hash helpers (`kbts__MurmurBegin`,
`kbts__MurmurAbsorb`, `kbts__MurmurFinalize`) from core/hash.h; the loop, zero,
assert and pointer macros from core/macros.h; the DLLIST insert/remove macros from
font/ttf_byteswap_tables.h; and the public-section declarations of the
ShapePushFont*/ShapeSetFontVariations family, `kbts_variation`, the font-load API
(`kbts_FontFromFile`, `kbts_LoadFont`, `kbts_PlaceBlob`) with its load-state/error
types and KBTS_SHAPE_ERROR_OUT_OF_MEMORY. It is included at its extraction point
in qor_textshaping.h and must keep compiling.