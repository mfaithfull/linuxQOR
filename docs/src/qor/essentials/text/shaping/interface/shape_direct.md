# ShapeDirect contract

ShapeDirect is the exported static-entry-points-plus-owned-scratchpad wrapper.
It holds `TS_shape_scratchpad* m_scratchpad`, created from a `ShapeConfig&` at
construction (this is the fold — decision Q1, keeping the category count at
seven). The scratchpad is only meaningful as the direct API's per-thread runtime
state, created from a config; the docs say "in practice, you are only ever
shaping text with a single active configuration" (`qor_textshaping.h` Ln 681-684).

Construction: takes a `ShapeConfig&` and creates the scratchpad via
`TS_CreateShapeScratchpad`. The destructor calls `TS_DestroyShapeScratchpad`.
Move operations transfer the scratchpad pointer.

Methods: `Shape(Glyphs, Direction)` and `Shape2(Glyphs, Direction,
VariationVectorNormalized)` call `TS_ShapeDirect`/`2`, passing the internal
scratchpad and `Glyphs.Storage()` to the underlying function. `SizeOfShapeScratchpad`
is a static.

Thread safety: ShapeDirect/scratchpad is per-thread mutable — the scratchpad
holds all transient runtime shaping data and cannot be shared across threads.

Interop: the class passes `Glyphs.Storage()` and the internal scratchpad to
`TS_ShapeDirect`, which takes the raw storage pointer.