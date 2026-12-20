# engine/shape_run contract

Run and paragraph-boundary management, extracted verbatim from qor_textshaping.h
(plan Step C). It owns the bookends of run-based shaping: beginning a paragraph
(picking the paragraph's font and resetting run state) and ending the shaped
input (finalising breaks and re-beginning the paragraph). The run driver itself
(`kbts__ShapeRun` / `kbts_ShapeRun` / `kbts_ShapeRun2`) lives in
engine/run_driver.h, not here.

- `kbts__BeginParagraph`: internal (declared in this header, defined in
  engine/shape_run.cpp) — selects the paragraph's font from the context font
  blocks (the last-pushed font by default, or the first when
  `KBTS_SHAPE_CONTEXT_FLAG_FONT_PRIORITY_BOTTOM_TO_TOP` is set), interns its
  info via `kbts__InternContextFontInfo`, and resets the run's font info,
  script, paragraph direction and direction state.
- `kbts_ShapeEnd`: public — ends shaping on the context. When the context has
  no error it clears the one-past-last codepoint (its break flags are inspected
  next), ends the break state, re-applies breaks via `kbts__UpdateBreaks`,
  detaches the run codepoint iterator and clears the done-shaping-runs flag,
  then re-begins the paragraph.

The block depends on content above the extraction point: `kbts__InternContextFontInfo`
from engine/context_font.h, `kbts__UpdateBreaks` from engine/segmentation.h and
`kbts__InputCodepoint` from engine/input_codepoints.h; the context-font types
(`kbts__context_font`, `kbts__context_font_block`, `kbts__context_font_info`)
and the internal `kbts__shape_codepoint` type and `KBTS__CONTEXT_FONTS_PER_BLOCK`
from core/types.h; `KBTS_SHAPE_CONTEXT_FLAG_FONT_PRIORITY_BOTTOM_TO_TOP` from
definitions.h; the declared-public `kbts_BreakEnd` (defined later in the
aggregate, in segment/break_engine.h) and `std::memset` from the standard
includes. It is included at its extraction point in qor_textshaping.h and must
keep compiling.

## Step D: declarations-only

The 2 function bodies moved out of this header into `engine/shape_run.cpp`
(plan Step D). `kbts_ShapeEnd` is public (declared in api.h:56), so per the
declaration-ownership rule its declaration is not repeated here; the header
declares only the one internal helper `kbts__BeginParagraph` (de-staticised:
the `static` marker drops off) and keeps nothing else — no typedefs, no macros,
no data. The block carries no static data tables and no allocation sites:
`kbts_ShapeEnd` routes through `kbts__InputCodepoint` with AllocateIfNeeded=1
(its allocation already marked at `kbts__InputCodepoint` in
engine/input_codepoints.cpp, the segmentation.cpp case), and
`kbts__BeginParagraph` only mutates context state and interns font info (whose
allocation is already marked at `kbts__InternContextFontInfo` in
engine/context_font.cpp). The in-body comment ("We check the break flags of the
one-past-last codepoint, so reset it here.") travels verbatim with
`kbts_ShapeEnd`'s definition. Both signatures are single-line, so no
continuation re-alignment is needed. The .cpp takes the aggregate prerequisites
in ../ form: definitions.h
(`KBTS_SHAPE_CONTEXT_FLAG_FONT_PRIORITY_BOTTOM_TO_TOP` and the kbts types),
api.h (the public `kbts_ShapeEnd` declaration the definition sees, plus
`kbts_BreakEnd`), core/macros.h (`KBTS__BUCKETED_GLYPHS_PER_BLOCK` — pulled in
transitively by core/types.h's `kbts__bucketed_glyph_block`, the
glyph_storage.cpp case), engine/pipeline.h (kept for core/types.h's transitive
feature-set / op-kind / op-list / feature-id symbols — the utf.cpp case),
core/types.h (the `kbts_shape_context` struct with its
FontCount/FontBlockSentinel/Flags/RunFontInfo/RunScript/RunParagraphDirection/
RunDirection/InputCodepointCount/BreakState/RunCodepointIterator/
DoneShapingRuns/Error members, the context-font types, the internal
`kbts__shape_codepoint` type and `KBTS__CONTEXT_FONTS_PER_BLOCK`),
engine/context_font.h (`kbts__InternContextFontInfo`),
engine/input_codepoints.h (`kbts__InputCodepoint`), engine/segmentation.h
(`kbts__UpdateBreaks`) and engine/shape_run.h; ucd/tables.h,
segment/classification.h, every font/ header and the engine/ headers between
pipeline.h and shape_run.h (lookup_filter, script_shaper, glyph_lookup,
iteration, glyph_list, glyph_storage, shape_scratchpad, bucketed_glyphs,
glyph_storage_ops, sequence_lookup, gpos_adjust, shaper_support,
gsub_substitution, driver_support, shaping_ops, cluster, op_reader,
shape_config, shape_context, variation, glyph_storage_lifecycle, glyph_config
and shape_api) and core/allocator.h and core/hash.h are not needed (the
declarations and bodies reference no UCD/classification/font/glyph-storage/
bucketed/sequence-lookup/GPOS/shaper-support/gsub/driver/shaping-ops/cluster/
op-reader/hash/shape-config/shape-context/variation/glyph-storage-lifecycle/
glyph-config/shape-api/allocator symbols — the script_shaper.cpp precedent).