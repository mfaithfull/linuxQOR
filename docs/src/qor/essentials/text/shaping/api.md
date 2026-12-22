# api contract

api.h is the module's single source for public declarations (plan Step D). Subsystem
headers declare only internal helpers; a public declaration that was duplicated into a
subsystem header is dropped there and kept here. Every function defined in a `.cpp` must
see its declaration — public ones through this header. It carries declarations only, with
no bodies, so it needs no `.cpp`. The module boundary is decided at Step F: the category classes under `shaping/interface/`
(ShapeContext, ShapeDirect, ShapeFont, ShapeConfig, ShapeGlyphs, ShapeOther) are exported
with `qor_pp_module_interface(QOR_TEXTSHAPING)`; ShapeBreaking moved to qor_textsegment
(qor_text_plan_3 D-1). api.h itself remains the module-internal entry-point surface used
by the wrappers, the drift driver and the golden tools, and is not directly exported — it
includes `segment/api.h` and re-exports the moved segment names with using-declarations,
so existing shaping call sites resolve them unchanged.

The public surface is grouped by responsibility:

- **Context API** — the convenient interface over `kbts_shape_context`, which does the
  whole job in one place: sizing, placing and creating the context (optional allocator,
  fixed memory and flags) and destroying it; pushing and popping fonts (from file or
  memory, with optional variations and a returned context-font handle); `ShapeBegin`,
  `ShapeEnd` and `ShapeRun` to drive shaping; adding input as codepoints, UTF-32 or UTF-8
  (with optional user ids and user-id generation modes); feature-override push/pop;
  manual-run control; codepoint iteration and lookup by index; per-context-font
  variations (`ShapeSetFontVariations`, `ShapeSetFontVariationVector` and
  `ShapeSetFontVariation`) and global variations; and `ShapeError`.
- **Direct API** — `ShapeDirect` / `ShapeDirect2`, which shape a run straight from a
  shape scratchpad and glyph storage, with no context.
- **Font API** — loading a font from file or memory (`FontFromFile` / `FontFromMemory`,
  with allocator and file-data out-parameters), counting the fonts in a collection
  (`FontCount`), freeing (`FreeFont`) and validity (`FontIsValid`), plus the low-level
  `LoadFont` / `PlaceBlob` that populate a font from raw data.
- **Font information** — `GetFontInfo` / `GetFontInfo2` metrics and name strings,
  variation axis/instance info, vector normalisation and the `FontMetric` MVAR-backed
  metric query, `WindowsIdsForLanguage`, and `LookupFontString` for a font's name-table
  strings.
- **Shape config** — the immutable, shareable pre-computed shaping setup: sizing, placing
  and creating it (optional variation vector, allocator and UID), the
  compress/deduplicate-for-cache pair, reading its UID, and destroying it.
- **Glyph storage** — the glyph holder and recycler: initialise (allocator or fixed
  memory), push glyphs, clear active glyphs, free all, `CodepointToGlyph` /
  `CodepointToGlyphId`, and the active-glyph iterator.
- **Glyph config** — per-glyph shaping parameters that a single config can be shared
  across glyphs: sizing, placing, creating and destroying, keyed by a shape config and a
  set of feature overrides.
- **Shape scratchpad** — the mutable, per-thread transient state: sizing, placing (fixed
  memory or allocator), creating and destroying.
- **Glyph iterator** — `GlyphIteratorNext` / `GlyphIteratorIsValid` to walk a run's glyphs.
- **Segmentation** — moved to `qor_textsegment` (qor_text_plan_3 D-1):
  `GuessTextProperties{,Utf32,Utf8}`, the break-engine surface (`BreakBegin`,
  `BreakAddCodepoint`, `BreakEnd`, `Break`) and the one-shot `BreakEntireString{,Utf32,
  Utf8}` are declared in `segment/api.h` and exported from qor_textsegment. api.h
  includes that header and re-exports the names, so shaping call sites still resolve
  them unqualified.
- **Utilities** — the font-coverage test (`FontCoverageTestBegin` / `Codepoint` / `End`),
  the text codecs (`DecodeUtf16`, `EncodeUtf8`), and the script helper `ScriptIsComplex`.
  `DecodeUtf8` moved to qor_textsegment (the §4.2 codec bridge, until the deferred codec
  consolidation rejoins the family in qor_codec), and `ScriptDirection` moved to
  qor_textsegment as `TS_ScriptDirection` (a pure vocabulary check, Q-7); both are
  re-exported here, so shaping call sites still resolve them. `ScriptTagToScript` is no
  longer declared here:
  it moved to `qor_unicode` as `TS_ScriptTagToScript` (`unicode/scripts_ts.h`); shaping
  re-exports it from `definitions.h`, so the `ShapeOther::ScriptTagToScript` wrapper still
  resolves to it unqualified.

Dependencies: api.h relies on the type vocabulary declared in definitions.h (the `kbts_*`
typedefs, enums and struct declarations) and on the internal helpers declared by the
subsystem headers. The aggregate includes it before the subsystem headers so those types
are visible. It records intent and the public contract, not behaviour: the bodies live in
the subsystem `.cpp` files, and this header is what makes each of them see the declaration
it defines.