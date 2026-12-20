# engine/run_driver contract

Context-level run shaping driver, extracted verbatim from qor_textshaping.h
(plan Step C). It owns the public `ShapeRun` entry points: walking the input
codepoints, grouping them into shaping runs (by font, script, direction and
paragraph direction, plus hard/manual line breaks), building each run's shape
config and glyph config, pushing its glyphs, and driving the per-run shaping
through `kbts__ShapeDirect`.

- `kbts__ShapeRun`: internal — the run driver (external-linkage, declared here).
  When the context has no error and runs are not done it clears the active
  glyphs, iterates the run's codepoints (resolving neutral directions), and
  detects run boundaries where the font, script, direction or paragraph
  direction changes or a hard/manual line break is seen — rewinding the
  codepoint at a boundary. At each boundary it finds or creates the shape
  config (`kbts__FindOrCreateShapeConfig`) and the glyph config
  (`kbts__FindOrCreateGlyphConfig`) and pushes the glyph (`kbts_PushGlyph`). At
  the end of a run it resolves the run direction (LTR by default, RTL for
  Arabic/Hebrew via the script-shaper table), sizes and places the shape
  scratchpad, normalises the font's variation vector if needed, and calls
  `kbts__ShapeDirect`, propagating any scratchpad error. When no codepoints
  remain it checks the terminating line break and marks the context done. On
  success it fills the run (font, script, paragraph direction, direction,
  glyphs via `kbts_ActiveGlyphIterator`, and the variation vector for version 2).
- `kbts_ShapeRun`: public — run shaping, version 1 (delegates to
  `kbts__ShapeRun` with Version 1). Declared in api.h (api.h:57).
- `kbts_ShapeRun2`: public — run shaping, version 2 (delegates to
  `kbts__ShapeRun` with Version 2, exposing `kbts_run2` with the variation
  vector). Declared in api.h (api.h:58).

The block depends on content above the extraction point: `kbts__BeginParagraph`
from engine/shape_run.h, `kbts__FindOrCreateShapeConfig`/`kbts__FindOrCreateGlyphConfig`
from engine/config_cache.h, `kbts__ShapeDirect` from engine/shape_direct.h, the
input-codepoint helpers (`kbts__InputCodepointIterator`, `kbts__NextInputCodepoint`,
`kbts__InputCodepoint`) from engine/input_codepoints.h, the script-to-shaper
table (`kbts__ScriptProperties`, `kbts__script_properties`) from
engine/pipeline.h, the arena subsystem (`kbts__PushSize`, `kbts__PushArray`,
`kbts__ArenaAllocator`) from core/allocator.h, and the context/config/scratchpad/
glyph-config/codepoint types (`kbts_shape_context`, `kbts_shape_config`,
`kbts_glyph_config`, `kbts_shape_scratchpad`, `kbts__interned_context_font_info`,
`kbts__shape_codepoint`, `KBTS__INPUT_CODEPOINT_FIRST_BLOCK_MSB`) from
core/types.h; `kbts_ClearActiveGlyphs`, `kbts_PushGlyph`, `kbts_ActiveGlyphIterator`,
`kbts_ShapeCodepointIteratorIsValid`, `kbts_SizeOfShapeScratchpad`,
`kbts_PlaceShapeScratchpad`, `kbts_GetVariationInfo` and
`kbts_NormalizeVariationVector` are public and declared in api.h (api.h:128, 127,
132, 73, 144, 145, 104 and 105); the `kbts_run`/`kbts_run2` types, the
script/direction/break-flag/shaper enums and `KBTS_SHAPE_ERROR_OUT_OF_MEMORY`
live in definitions.h. It is included at its extraction point in
qor_textshaping.h and must keep compiling.

## Step D conversion (declarations-only)

The 3 function bodies moved out of this header into `engine/run_driver.cpp`
(added to QOR_TEXTSHAPING_CONVERTED_SOURCES, shared by the library and the drift
driver). `kbts__ShapeRun` is internal (`kbts__`, not in api.h), so per the
declaration-ownership rule it is declared plainly here — de-staticised (the
`static` marker drops off) — as an external-linkage definition in the .cpp. The
two public wrappers (`kbts_ShapeRun`, `kbts_ShapeRun2`) are declared in api.h and
are not repeated here; `kbts_ShapeRun2` was `KBTS_EXPORT` in the original with no
declaration anywhere in the port, so it is added to api.h (api.h:58) — the
definition in run_driver.cpp sees it through api.h, the variation.cpp case. The
header therefore declares only `kbts__ShapeRun` and keeps nothing else — no
typedefs, no macros, no data. The block carries no static data tables; the two D4
markers travel with the block's scratch-arena allocations: the scratchpad memory
pushed via `kbts__PushSize` and the normalized variation vector pushed via
`kbts__PushArray`, both from `Context->ScratchArena` — one of the five arenas
wired at `kbts_PlaceShapeContext2`, so its allocator defaults to
`kbts__DefaultAllocator`, already marked in engine/shape_context.cpp. The in-body
notes ("Resolve neutral directions.", the whitespace-merge comment, the
rewind/peek comment, "Initialize and keep matching.", "Initialize the shape_config
now, before pushing glyphs.", the no-script exceptional-case comment, the
"@Memory: Store this alongside the shape_config!" marker and the
"Signal the terminating line break with a 0-sized run." comment) travel verbatim
with their definitions. The .cpp takes the aggregate prerequisites in ../ form:
definitions.h (the `kbts_run`/`kbts_run2` types, the script/direction/break-flag/
shaper enums and `KBTS_SHAPE_ERROR_OUT_OF_MEMORY`), api.h (the public declarations
the definitions see), core/macros.h (`KBTS__BUCKETED_GLYPHS_PER_BLOCK` — pulled in
transitively by core/types.h's `kbts__bucketed_glyph_block`, the glyph_storage.cpp
case), engine/pipeline.h (kept for core/types.h's transitive feature-set symbols —
the utf.cpp case; also `kbts__ScriptProperties`/`kbts__script_properties`),
core/types.h (the context/config/scratchpad/glyph-config/codepoint types and
`KBTS__INPUT_CODEPOINT_FIRST_BLOCK_MSB`), core/allocator.h (`kbts__PushSize`,
`kbts__PushArray`, `kbts__ArenaAllocator`; its declarations reference
`kbts__arena_block`/`kbts__arena_lifetime` from core/types.h),
engine/input_codepoints.h (`kbts__InputCodepointIterator`, `kbts__NextInputCodepoint`,
`kbts__InputCodepoint`), engine/shape_direct.h (`kbts__ShapeDirect`),
engine/shape_run.h (`kbts__BeginParagraph`), engine/config_cache.h
(`kbts__FindOrCreateShapeConfig`, `kbts__FindOrCreateGlyphConfig`) and
engine/run_driver.h; ucd/tables.h, segment/classification.h, every font/ header
and the engine/ headers between pipeline.h and run_driver.h (lookup_filter,
script_shaper, glyph_lookup, iteration, glyph_list, glyph_storage, shape_scratchpad,
bucketed_glyphs, glyph_storage_ops, sequence_lookup, gpos_adjust, shaper_support,
gsub_substitution, driver_support, shaping_ops, cluster, op_reader, shape_config,
shape_context, variation, context_font, glyph_storage_lifecycle, glyph_config,
shape_api, segmentation, shape_input, shape_direct, shape_run, shape_variation,
config_cache) and core/hash.h are not needed (the declarations and bodies reference
no UCD/classification/font/accessor/byteswap/classdef/lookup-filter/subtable/
blob/script-shaper/glyph-lookup/iteration/glyph-list/glyph-storage/scratchpad/
bucketed/storage-ops/sequence-lookup/GPOS/shaper-support/gsub/driver/shaping-ops/
cluster/op-reader/hash/shape-config/shape-context/variation/context-font/
glyph-storage-lifecycle/glyph-config/shape-api/segmentation/shape-input/shape-
variation symbols — the script_shaper.cpp precedent; the public functions are
reached through api.h). Verified: both targets compile (run_driver.cpp is clean in
both; no new warnings), the aggregate still compiles, the bodies were diffed
verbatim against the unmodified reference (region Ln 29474-29706; the only
differences are the de-staticising of `kbts__ShapeRun`, the two `KBTS_EXPORT`
removals on `kbts_ShapeRun`/`kbts_ShapeRun2` — pre-existing from Step B — the two
added D4 markers and one pre-existing trailing-whitespace normalisation carried
from the ported header), and all 20 goldens match (reference and ported,
read-only).