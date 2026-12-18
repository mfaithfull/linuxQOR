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
KBTS__CONTEXT_FONTS_PER_BLOCK from core/types.h; the glyph-storage clear helper
(`kbts_ClearActiveGlyphs`) from engine/glyph_storage.h; the break-engine restart
(`kbts_BreakBegin`, KBTS_JAPANESE_LINE_BREAK_STYLE_NORMAL) from
segment/break_engine.h; the context flag
KBTS__CONTEXT_FLAG_FEATURE_OVERRIDES_DIRTY; and the KBTS__FOR loop macro. It is
included at its extraction point in qor_textshaping.h and must keep compiling.