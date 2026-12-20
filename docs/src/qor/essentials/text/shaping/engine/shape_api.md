# engine/shape_api contract

The public shaping entry points, extracted verbatim from qor_textshaping.h (plan
Step C). They expose the shaping context's error state and begin a shaping frame.

- `kbts_ShapeError`: public — return the context's current `kbts_shape_error`.
- `kbts_ShapeBegin`: public — begin a shaping frame when the context has no error:
  clear the scratch arena, clear the Interned flag on every font slot of every
  context-font block, clear the active glyphs, reset the break start index and the
  feature overrides (keeping the scratch features), stamp the paragraph direction
  and language, reset the input codepoint count / next user id / last grapheme and
  line-break indices and the run font/script/direction state, and restart the
  break engine with the normal Japanese line-break style.

The block depends on content above the extraction point: the shape-context type
and its error/direction/language enums (`kbts_shape_context`,
`kbts_shape_error`, `kbts_direction`, `kbts_language`); the arena clear helper
(`kbts__ClearArena`) from core/allocator.h; the context-font block header/type and
KBTS__CONTEXT_FONTS_PER_BLOCK from core/types.h; the context flag
KBTS__CONTEXT_FLAG_FEATURE_OVERRIDES_DIRTY from core/types.h; and the KBTS__FOR
loop macro from core/macros.h. The two helpers it calls that are not defined in
this block are both public and reached through api.h: `kbts_ClearActiveGlyphs`
(api.h:127, defined in engine/glyph_storage_lifecycle.cpp) and `kbts_BreakBegin`
(api.h:166, defined in segment/break_entry.h, with
KBTS_JAPANESE_LINE_BREAK_STYLE_NORMAL from definitions.h). It is included at its
extraction point in qor_textshaping.h and must keep compiling.

## Step D conversion (declarations-only)

Both functions are public and already declared in api.h (the single source for
public declarations — `kbts_ShapeBegin` at api.h:55, `kbts_ShapeError` at
api.h:66), so per the declaration-ownership rule their declarations are not
repeated here; the header declares nothing and keeps an empty namespace block —
the fourth subsystem header to end up with no declarations (font/glyph_lookup.h,
engine/shape_scratchpad.h and engine/shape_context.h were the first three). The
two bodies left the header as external-linkage definitions in
engine/shape_api.cpp (added to QOR_TEXTSHAPING_CONVERTED_SOURCES, shared by the
library and the drift driver); the definitions see the public declarations
through api.h. The header keeps nothing else — no typedefs, no macros, no data.

The block carries no static data tables and no allocation sites: `kbts_ShapeBegin`
clears the scratch arena and resets context state in place, and the glyph clearing
routes through `kbts_ClearActiveGlyphs` (whose allocation is already marked in
engine/glyph_storage_lifecycle.cpp). The in-body note ("Scratch features persist
across frames. Don't reset ScratchFeatureOverrideCount.") travels verbatim with
kbts_ShapeBegin's definition. The .cpp takes the aggregate prerequisites in ../
form: definitions.h (the kbts types, kbts_shape_error and
KBTS_JAPANESE_LINE_BREAK_STYLE_NORMAL), api.h (the two public declarations the
definitions see, plus kbts_ClearActiveGlyphs and kbts_BreakBegin), core/macros.h
(KBTS__FOR), engine/pipeline.h (kept for core/types.h's transitive feature-set /
op-list / op-kind symbols — the utf.cpp case), core/types.h (the full
kbts_shape_context, the context-font block header/type,
KBTS__CONTEXT_FONTS_PER_BLOCK and KBTS__CONTEXT_FLAG_FEATURE_OVERRIDES_DIRTY) and
core/allocator.h (kbts__ClearArena), plus engine/shape_api.h; ucd/tables.h,
segment/classification.h, every font/ header and the engine/ headers between
pipeline.h and shape_api.h (shape_scratchpad, bucketed_glyphs, glyph_storage_ops,
sequence_lookup, gpos_adjust, shaper_support, gsub_substitution, driver_support,
shaping_ops, cluster, op_reader, shape_config, shape_context, variation,
context_font, glyph_storage_lifecycle, glyph_config) are not needed (the
declarations and bodies reference no UCD/classification/font/glyph-storage/
bucketed/sequence-lookup/GPOS/shaper-support/gsub/driver/shaping-ops/cluster/
op-reader/shape-config/shape-context/variation/context-font/glyph-storage-
lifecycle/glyph-config symbols — the script_shaper.cpp precedent; segment/break_entry.h
and engine/glyph_storage_lifecycle.h sit after shape_api.h in the aggregate order
and are reached through api.h, not included here). Verified: both targets compile
(shape_api.cpp is clean in both; no new warnings), the aggregate still compiles,
the bodies were diffed verbatim against the unmodified reference (region Ln
27785-27831; the only difference is the two KBTS_EXPORT removals, pre-existing
from Step B), and all 20 goldens match (reference and ported, read-only).