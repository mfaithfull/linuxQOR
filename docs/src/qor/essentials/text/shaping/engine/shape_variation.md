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
and `kbts_ShapeSetFontVariations` from engine/context_font.h and
`kbts_GetVariationInfo` from engine/variation.h; the `kbts_variation` type,
`KBTS__CONTEXT_FONT_FLAG_VARIATIONS_DIRTY`, `KBTS__CONTEXT_FLAG_GLOBAL_VARIATIONS_DIRTY`
and the context's scratch-variation fields from core/types.h and the aggregate
public section; the array-length and loop macros from core/macros.h; and
`std::memcpy` from the standard includes. It is included at its extraction
point in qor_textshaping.h and must keep compiling.