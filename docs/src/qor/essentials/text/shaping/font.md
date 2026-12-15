# font contract

The font handle, in namespace `qor::qb`, vendored from HarfBuzz.
`font_t` pairs a `face_t` with scale, variation coordinates and
synthetic styling (embolden, slant), and exposes glyph metrics through a
callback table.

## Contract

- The callback table (`font_funcs_t`) is generated from a single list of
  glyph operations — extents, nominal and variation glyph lookup,
  advances, origins, kerning, contour points, names, draw and paint.
  Each getter dispatches through `klass->get.f` and passes the
  per-user-data fallback slot, so a face can override individual
  operations without replacing the whole table.
- Synthetic styling: unless `synthetic = false` is passed, getters apply
  embolden and slant corrections on top of the face's metrics.
  `changed()` recomputes the fixed-point and float scale multipliers
  from the face's upem, derives embolden strength from the embolden
  factors, recomputes `is_synthetic`, and finalises per-shaper data.
- Scaling: em values convert through fixed-point multipliers (`em_mult`)
  or float multipliers (`em_fmult`). Parent fonts (fallback chains)
  rescale distances via the `parent_scale_*` family so metrics from
  differently scaled fonts compose.
- Direction-aware helpers select horizontal or vertical advances,
  origins and kerning according to `direction_t`.
- Name handling: `glyph_to_string` emits a `gidDDD` form when a glyph
  has no name; `glyph_from_string` accepts a name, a bare index,
  `gidDDD` and `uniUUUU`.
- Fallback: the `get_*_with_fallback` family and the origins appliers
  degrade gracefully when the face lacks a callback, guessing from
  advances and ascender instead of failing.

Provenance: HarfBuzz-derived, namespace changed to `qor::qb`; embeds
`hb_shaper_object_dataset_t` for per-shaper caches. The rest is a
verbatim port depending on HarfBuzz helpers and types not vendored here
(`hb_codepoint_parse`, the paint/draw/outline interfaces, `PRIu32`).