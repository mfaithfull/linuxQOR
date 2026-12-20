# engine/shape_input contract

Shape-input API, extracted verbatim from qor_textshaping.h (plan Step C). It owns
feeding text into a shaping context: adding codepoints (single, UTF-32 arrays and
UTF-8 strings), managing the context's feature overrides, and the bookkeeping
that happens as input arrives. The shaping driver itself (`kbts__ShapeDirect` and
the public `ShapeDirect*`) lives elsewhere; this fragment is the input surface on
top of the segmentation and input-codepoint subsystems.

- `kbts_ShapeCodepointWithUserId`: public — the core input routine. When feature
  overrides are dirty it hoists the scratch overrides (de-duplicated by tag) onto
  the ScratchArena; when global variations are dirty it hoists the de-duplicated
  variations; then appends the codepoint — building an internal codepoint that
  carries the current feature overrides and any line-break / manual-run break
  flags — stores it via `kbts__InputCodepoint`, updates the last grapheme break
  and the input count, and (unless in manual segmentation) feeds the codepoint to
  the break engine and applies breaks via `kbts__UpdateBreaks`.
- `kbts__ShapeCodepoint`: internal (declared in this header, defined in
  engine/shape_input.cpp) — assigns the context's next UserId and delegates to
  `kbts_ShapeCodepointWithUserId`.
- `kbts_ShapeCodepoint`: public — add a single codepoint.
- `kbts_ShapeUtf32WithUserId` / `kbts_ShapeUtf32`: public — add a UTF-32 array,
  codepoint by codepoint (with an explicit or auto-incrementing UserId).
- `kbts_ShapeUtf8WithUserId` / `kbts_ShapeUtf8`: public — decode a UTF-8 string
  (`kbts_DecodeUtf8`) and add each valid codepoint, with the UserId generation
  mode choosing codepoint-index or source-index increments.
- `kbts_ShapePushFeature`: public — push a feature override onto the context's
  scratch overrides, marking them dirty.
- `kbts_ShapePopFeature`: public — remove the most recent override with the given
  tag, compacting the scratch array and marking them dirty.

The block depends on content above the extraction point: `kbts__UpdateBreaks` from
engine/segmentation.h and `kbts__InputCodepoint` from engine/input_codepoints.h;
the break engine (`kbts_BreakAddCodepoint`, the `KBTS_BREAK_FLAG_LINE`/`MANUAL`
flags), the UTF-8 decoder (`kbts_DecodeUtf8`, `kbts_decode`), the
`KBTS_USER_ID_GENERATION_MODE_*` modes, the `kbts_variation` and
`kbts_feature_override` types and KBTS_SHAPE_ERROR_OUT_OF_MEMORY from the
aggregate public section; `KBTS__MAX_VARIATION_AXIS_COUNT`,
KBTS_MAX_SIMULTANEOUS_FEATURES, the `KBTS__CONTEXT_FLAG_*` flags and the internal
`kbts__shape_codepoint` type from core/types.h; the array-length, loop and zero
macros from core/macros.h; `kbts__PushArray` from core/allocator.h; and
`std::memcpy` from the standard includes. It is included at its extraction point
in qor_textshaping.h and must keep compiling.

## Step D: declarations-only

The 9 function bodies moved out of this header into `engine/shape_input.cpp`
(plan Step D). The 8 public functions are declared in `api.h` (api.h:58-65), so
per the declaration-ownership rule their declarations are not repeated here; the
header declares only the one internal helper `kbts__ShapeCodepoint` (de-staticised:
the `static` marker drops off) and keeps nothing else — no typedefs, no macros, no
data. The two D4 markers travel with the block's two `kbts__PushArray` calls in
`kbts_ShapeCodepointWithUserId` — the hoisted feature overrides and the hoisted
global variations, both pushed via the context's ScratchArena, one of the five
arenas wired at `kbts_PlaceShapeContext2` in engine/shape_context.cpp, so their
allocator defaults to `kbts__DefaultAllocator`. The .cpp takes the aggregate
prerequisites in ../ form: definitions.h, api.h, core/macros.h,
engine/pipeline.h (kept for core/types.h's transitive feature-set symbols — the
utf.cpp case), core/types.h, core/allocator.h, engine/input_codepoints.h,
engine/segmentation.h and engine/shape_input.h; ucd/tables.h,
segment/classification.h, every font/ header and the engine/ headers between
pipeline.h and shape_input.h are not needed (the declarations and bodies reference
no UCD/classification/font/glyph-storage/bucketed/sequence-lookup/GPOS/
shaper-support/gsub/driver/shaping-ops/cluster/op-reader/hash/shape-config/
shape-context/variation/context-font/glyph-storage-lifecycle/glyph-config/shape-api
symbols — the script_shaper.cpp precedent).