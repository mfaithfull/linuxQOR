# engine/run_driver contract

Context-level run shaping driver, extracted verbatim from qor_textshaping.h
(plan Step C). It owns the public `ShapeRun` entry points: walking the input
codepoints, grouping them into shaping runs (by font, script, direction and
paragraph direction, plus hard/manual line breaks), building each run's shape
config and glyph config, pushing its glyphs, and driving the per-run shaping
through `kbts__ShapeDirect`.

- `kbts__ShapeRun`: file-internal — the run driver. When the context has no
  error and runs are not done it clears the active glyphs, iterates the run's
  codepoints (resolving neutral directions), and detects run boundaries where
  the font, script, direction or paragraph direction changes or a hard/manual
  line break is seen — rewinding the codepoint at a boundary. At each boundary
  it finds or creates the shape config (`kbts__FindOrCreateShapeConfig`) and the
  glyph config (`kbts__FindOrCreateGlyphConfig`) and pushes the glyph
  (`kbts_PushGlyph`). At the end of a run it resolves the run direction (LTR by
  default, RTL for Arabic/Hebrew via the script-shaper table), sizes and places
  the shape scratchpad, normalises the font's variation vector if needed, and
  calls `kbts__ShapeDirect`, propagating any scratchpad error. When no codepoints
  remain it checks the terminating line break and marks the context done. On
  success it fills the run (font, script, paragraph direction, direction, glyphs
  via `kbts_ActiveGlyphIterator`, and the variation vector for version 2).
- `kbts_ShapeRun`: public — run shaping, version 1 (delegates to
  `kbts__ShapeRun` with Version 1).
- `kbts_ShapeRun2`: public — run shaping, version 2 (delegates to
  `kbts__ShapeRun` with Version 2, exposing `kbts_run2` with the variation
  vector).

The block depends on content above the extraction point: `kbts__BeginParagraph`
from engine/shape_run.h, `kbts__FindOrCreateShapeConfig`/`kbts__FindOrCreateGlyphConfig`
from engine/config_cache.h, `kbts__ShapeDirect` from engine/shape_direct.h,
`kbts_ClearActiveGlyphs`/`kbts_PushGlyph`/`kbts_ActiveGlyphIterator` from
engine/glyph_storage_lifecycle.h, the input-codepoint iterators
(`kbts__InputCodepointIterator`, `kbts__NextInputCodepoint`,
`kbts_ShapeCodepointIteratorIsValid`, `kbts__InputCodepoint`) from
engine/input_codepoints.h, `kbts_SizeOfShapeScratchpad`/`kbts_PlaceShapeScratchpad`
from engine/shape_scratchpad.h, `kbts_GetVariationInfo`/`kbts_NormalizeVariationVector`
from engine/variation.h, the script-to-shaper table (`kbts__ScriptProperties`,
`kbts__script_properties`) from engine/pipeline.h, the arena subsystem
(`kbts__PushSize`, `kbts__PushArray`, `kbts__ArenaAllocator`) from
core/allocator.h, and `kbts__interned_context_font_info` from
engine/context_font.h; the `kbts_run`/`kbts_run2` types, the direction/shaper/
break-flag enums and `KBTS_SHAPE_ERROR_OUT_OF_MEMORY` from the aggregate public
section. It is included at its extraction point in qor_textshaping.h and must
keep compiling.