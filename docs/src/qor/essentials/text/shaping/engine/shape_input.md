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
- `kbts__ShapeCodepoint`: file-internal — assigns the context's next UserId and
  delegates to `kbts_ShapeCodepointWithUserId`.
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