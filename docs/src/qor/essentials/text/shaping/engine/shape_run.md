# engine/shape_run contract

Run and paragraph-boundary management, extracted verbatim from qor_textshaping.h
(plan Step C). It owns the bookends of run-based shaping: beginning a paragraph
(picking the paragraph's font and resetting run state) and ending the shaped
input (finalising breaks and re-beginning the paragraph). The run driver itself
(`kbts__ShapeRun` / `kbts_ShapeRun` / `kbts_ShapeRun2`) is appended here as later
cuts land.

- `kbts__BeginParagraph`: file-internal — selects the paragraph's font from the
  context font blocks (the last-pushed font by default, or the first when
  `KBTS_SHAPE_CONTEXT_FLAG_FONT_PRIORITY_BOTTOM_TO_TOP` is set), interns its
  info via `kbts__InternContextFontInfo`, and resets the run's font info,
  script, paragraph direction and direction state.
- `kbts_ShapeEnd`: public — ends shaping on the context. When the context has
  no error it clears the one-past-last codepoint (its break flags are inspected
  next), ends the break state, re-applies breaks via `kbts__UpdateBreaks`,
  detaches the run codepoint iterator and clears the done-shaping-runs flag,
  then re-begins the paragraph.

The block depends on content above the extraction point: `kbts__InternContextFontInfo`
(still in the aggregate above the frontier), `kbts__UpdateBreaks` from
engine/segmentation.h and `kbts__InputCodepoint` from engine/input_codepoints.h;
the context-font types (`kbts__context_font`, `kbts__context_font_block`,
`kbts__context_font_info`) from engine/context_font.h; the internal
`kbts__shape_codepoint` type and `KBTS__CONTEXT_FONTS_PER_BLOCK` from
core/types.h; `KBTS_SHAPE_CONTEXT_FLAG_FONT_PRIORITY_BOTTOM_TO_TOP` from the
aggregate public section; the declared-public `kbts_BreakEnd` (defined later in
the aggregate) and `std::memset` from the standard includes. It is included at
its extraction point in qor_textshaping.h and must keep compiling.