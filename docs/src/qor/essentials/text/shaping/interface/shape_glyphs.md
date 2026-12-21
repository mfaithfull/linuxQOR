# ShapeGlyphs contract

ShapeGlyphs is the exported hybrid wrapper that bundles glyph storage and glyph
config (decision Q2 — the maintainer's bundle). It holds `TS_glyph_storage
m_storage` by value (zero-init via `TS_InitializeGlyphStorage`) plus the
`TS_glyph_config*` created from a `ShapeConfig&` + feature overrides.

Construction: takes a `ShapeConfig&` and feature overrides; creates the glyph
config from the shape config. The class is non-copyable and non-movable: the
storage's list sentinels self-reference once initialized
(`QOR_PP_TS__DLLIST_SENTINEL_INIT`), so moving the struct would leave the
sentinels — and the heap glyph records pointing at them — dangling.

Methods: `PushGlyph` (internal config, returns `TS_glyph*`), `ClearActiveGlyphs`,
`FreeAllGlyphs`, `ActiveGlyphs` (returns `TS_glyph_iterator`), `Storage()` interop
accessor. Statics: `CodepointToGlyphId` and the `GlyphIterator` helpers
(`GlyphIteratorIsValid`, `GlyphIteratorNext`) per decision Q3.

`FreeAllGlyphs` frees the arena and then re-initializes the storage: `TSFreeArena`
leaves the arena's sentinels stale (`core/allocator.cpp`), so a second bare
`TS_FreeAllGlyphs` or a push after free would touch freed blocks — the
re-initialization keeps the method idempotent and the storage reusable, and makes
the destructor's `TS_FreeAllGlyphs` safe whether or not the caller already freed.

Thread safety: not documented as shareable; per-instance mutable state.

Interop: `Storage()` exposes the underlying `TS_glyph_storage*` because
`TS_ShapeDirect` takes the raw storage pointer — the interop seam of section 7.