# geometry contract

An axis-aligned floating-point box, in namespace `qor::qb`, vendored
from HarfBuzz: `extents_t<Float>` with `union_`, `intersect`,
`add_point`, and conversion to and from `glyph_extents_t`.

## Contract

- Emptiness is `xmin >= xmax` or `ymin >= ymax`; the default-constructed
  box is empty, so `union_` into an empty box adopts the other box
  outright.
- `intersect` with an empty box yields an empty box.
- Conversion from `glyph_extents_t` treats bearing and width/height as
  corner offsets and normalises them to min/max corners.
- `to_glyph_extents` rounds corners to integers, clamps them to the
  `position_t` range, and returns an all-zero (empty) extents when any
  corner is not finite. The `xneg`/`yneg` flags flip which corner maps
  to bearing and size, for callers that place the origin at the opposite
  corner.

Provenance: HarfBuzz-derived, namespace changed to `qor::qb`; depends on
the `hb_min`/`hb_max`/`hb_clamp` helpers, which are not vendored here.