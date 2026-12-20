# engine/shape_variation contract

Public variation API for shaping contexts, extracted verbatim from qor_textshaping.h
(plan Step C). It owns applying font variations to pushed context fonts and
managing the context's global (run-wide) variation scratch stack.

- `kbts_ShapeSetFontVariationVector`: public — resolve the context font by
  handle, ask its font for the axis count, and copy the caller's variation
  vector into the font's stored vector when the font has axes, marking the
  font's variations dirty. Returns 1 on success, 0 when the handle is invalid
  or the font has no axes.
- `kbts_ShapeSetFontVariation`: public — build a single `kbts_variation` from
  tag and value and delegate to `kbts_ShapeSetFontVariations`.
- `kbts_ShapePushGlobalVariation`: public — push a tag/value pair onto the
  context's scratch global-variations array when it is not full and the context
  has no error, marking global variations dirty. Returns 1 on success.
- `kbts_ShapePopGlobalVariation`: public — remove the most recent global
  variation with the given tag by compacting the scratch array downwards,
  marking global variations dirty. Returns 1 on success.

The block depends on content above the extraction point: `kbts__GetContextFont`
from engine/context_font.h (internal); `kbts_ShapeSetFontVariations` and
`kbts_GetVariationInfo` are public and reached through api.h (api.h:78 and
api.h:103, defined in engine/context_font.cpp and engine/variation.cpp);
the `kbts_variation` type from definitions.h; `KBTS__CONTEXT_FONT_FLAG_VARIATIONS_DIRTY`,
`KBTS__CONTEXT_FLAG_GLOBAL_VARIATIONS_DIRTY` and the context's scratch-variation
fields from core/types.h; the array-length and loop macros from core/macros.h;
and `std::memcpy` from the standard includes. It is included at its extraction
point in qor_textshaping.h and must keep compiling.

## Step D: declarations-only

The 4 function bodies moved out of this header into `engine/shape_variation.cpp`
(plan Step D). All four are public (declared in api.h:77, 79, 80 and 81), so per
the declaration-ownership rule their declarations live in api.h and are not
repeated here; the header therefore declares nothing and keeps an empty
namespace block — the fifth subsystem header to end up with no declarations
(font/glyph_lookup.h, engine/shape_scratchpad.h, engine/shape_context.h and
engine/shape_api.h were the first four). The block carries no static data tables
and no allocation sites: the four functions only mutate context state (the font's
variation vector and dirty flags, the scratch global-variations array), and the
global-variation push/pop write into the pre-sized `ScratchGlobalVariations`
array bounded by `KBTS__ARRAY_LENGTH`. The in-body notes ("@Duplication with
PushFeature." and "@Duplication with PopFeature.") travel verbatim with their
definitions. All four signatures are single-line, so no continuation
re-alignment is needed. The .cpp takes the aggregate prerequisites in ../ form:
definitions.h (the `kbts_variation` type and the kbts types), api.h (the four
public declarations the definitions see, plus `kbts_ShapeSetFontVariations` and
`kbts_GetVariationInfo`), core/macros.h (`KBTS__ARRAY_LENGTH`, `KBTS__FOR`, and
`KBTS__BUCKETED_GLYPHS_PER_BLOCK` — pulled in transitively by core/types.h's
`kbts__bucketed_glyph_block`, the glyph_storage.cpp case), engine/pipeline.h
(kept for core/types.h's transitive feature-set / op-kind / op-list / feature-id
symbols — the utf.cpp case), core/types.h (the `kbts_shape_context` struct with
its ScratchGlobalVariations/ScratchGlobalVariationCount/Flags/Error members, the
`kbts__context_font` type and the two context-font/context dirty flags) and
engine/context_font.h (`kbts__GetContextFont`), plus engine/shape_variation.h;
ucd/tables.h, segment/classification.h, every font/ header and the engine/
headers between pipeline.h and shape_variation.h (lookup_filter, script_shaper,
glyph_lookup, iteration, glyph_list, glyph_storage, shape_scratchpad,
bucketed_glyphs, glyph_storage_ops, sequence_lookup, gpos_adjust, shaper_support,
gsub_substitution, driver_support, shaping_ops, cluster, op_reader, shape_config,
shape_context, variation, glyph_storage_lifecycle, glyph_config, shape_api,
input_codepoints, segmentation, shape_run and shape_direct) and core/allocator.h
and core/hash.h are not needed (the declarations and bodies reference no
UCD/classification/font/glyph-storage/bucketed/sequence-lookup/GPOS/shaper-support/
gsub/driver/shaping-ops/cluster/op-reader/hash/shape-config/shape-context/
glyph-storage-lifecycle/glyph-config/shape-api/input-codepoints/segmentation/
shape-run/shape-direct/allocator symbols — the script_shaper.cpp precedent;
`kbts_ShapeSetFontVariations` and `kbts_GetVariationInfo` are public and reached
through api.h, so neither engine/context_font.h nor engine/variation.h is pulled
in for them).