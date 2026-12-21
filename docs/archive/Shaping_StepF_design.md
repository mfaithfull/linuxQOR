# Shaping Step F design: exporting the qor_textshaping API

Proposed and accepted 21 Dec 2026, against the tree state after Step E (complete).
All file:line references below were read from the working tree on that date.

The maintainer's preference is to leave the existing qor_textshaping code
unchanged and wrap the `api.h` functions in classes by their api.h comment
categories — ShapeContext, ShapeDirect, ShapeFont, ShapeConfig, ShapeGlyphs,
ShapeBreaking, ShapeOther — each an exported `qor_pp_module_interface(QOR_TEXTSHAPING)`
class, with ShapeContext as a pimpl over the internal `TS_shape_context*`.
This design accepts that core and refines it: section 2 decides which categories
can actually take the pimpl treatment, section 4 resolves the pieces the seven
categories leave homeless, and sections 5-7 settle the D2 deferred decisions
against the three named consumers. The decisions in section 10 were accepted on
21 Dec 2026 as recommended (Q1-Q7). This is now the agreed Step F design; code
moves follow section 9.

## 1. The question

Plan Step F (`shaping/plan.md` Ln 259-266): decide what to export with
`qor_pp_module_interface(QOR_TEXTSHAPING)`, possibly refactoring or wrapping
functionality into a clean coherent library interface. D2 (Ln 14-15, 263-266)
defers: input type (`qor::String` / codepoint sequence / both), output shape
(glyph IDs vs glyph + position/advance clusters), streaming-context API vs
class-based wrapper, thread-safety stance. The named consumers are extensions
to `src/qor/essentials/text/abstractstring.h`, UI code using shaping and
breaking, and TTF integration with `src/components/data/formats/ttf`.

The constraint that shapes everything below: the ported module currently
exports nothing (`KBTS_EXPORT` is gone and `CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS`
is off — `shaping/status.md` Ln 155-157), and `api.h` is the module's single
source for public declarations but records "Nothing here is exported yet: the
module boundary ... is decided at Step F" (`docs/.../shaping/api.md` Ln 7-8).
Step F is where that boundary gets drawn.

## 2. What the API actually carries (the deciding table)

`api.h` carries 109 functions in ten comment groups. Whether a category can
take the pimpl treatment is decided by the handle-ness of its state carrier,
which is fixed by `definitions.h`:

| api.h group (api.h lines) | Fns | State carrier | Handle-ness | Wrapper shape |
|---|---|---|---|---|
| Context (35-80) | 43 | `TS_shape_context*` | opaque pointer (definitions.h:2346) | **pimpl class**; creation fns map to ctors/factories; dtor -> `TS_DestroyShapeContext` |
| Direct (82-85) | 2 | scratchpad + storage (parameters) | stateless entry points | static methods; **owns the scratchpad** (section 4) |
| Font (87-105) | 16 | `TS_font` | **value type**, returned by value (definitions.h:2415; api.h:88,90) | class **holds `TS_font` by value**; factories; dtor -> `TS_FreeFont` |
| Shape config (107-117) | 10 | `TS_shape_config*` | opaque pointer (definitions.h:2343) | **pimpl class**; ctors mirror Create/Place; dtor -> `TS_DestroyShapeConfig` |
| Glyph storage (119-127) | 8 | `TS_glyph_storage` | defined struct (definitions.h:2758) | held **by value** inside ShapeGlyphs |
| Glyph config (129-134) | 4 | `TS_glyph_config*` | opaque pointer (definitions.h:2345) | pimpl-style pointer, held inside ShapeGlyphs |
| Shape scratchpad (136-143) | 5 | `TS_shape_scratchpad*` | opaque pointer (definitions.h:2348) | **folded into ShapeDirect** (section 4) |
| Glyph iterator (145-148) | 2 | `TS_glyph_iterator` | value struct (definitions.h:2731) | static helpers over the TS struct |
| Segmentation (150-164) | 10 | `TS_break_state` | defined struct (definitions.h:2527) | held **by value** in ShapeBreaking; one-shots static |
| Other (166-181) | 9 | value structs / stateless | stateless or value | static methods; FontCoverageTest small wrapper or statics |

The direct answer to "can the same pimpl approach be used with the other
category classes": **no, not uniformly.** Pimpl fits exactly the opaque-pointer
handles — `TS_shape_context`, `TS_shape_config`, `TS_shape_scratchpad`,
`TS_glyph_config`. It does not fit `TS_font` (a value type returned by value
with caller-visible memory semantics), `TS_glyph_storage` and `TS_break_state`
(fully defined structs the class holds by value), or the stateless groups
(ShapeDirect, ShapeOther, glyph iteration). Forcing pimpl onto those would
hide a value behind a heap indirection that buys nothing and costs an
allocation per font/break-state. The seven-category split is still right; each
category just gets the wrapper shape its carrier dictates.

## 3. The seven classes

All seven live in a new seventh subsystem folder, `shaping/interface/` (the
six existing folders are core/, codec/, ucd/, segment/, font/, engine/ — the
rule of 7 lands exactly), one `.h`/`.cpp` pair per class per the Step D TU
convention, plus `purpose.md`. The interface files carry the QOR license and the
`// doc:` link but not the reproduced zlib notice — they are new wrapper code,
not ported from kb_text_shape.h (maintainer, 21 Dec 2026). Namespace stays
`qor::textshaping`. Each class
is marked `qor_pp_module_interface(QOR_TEXTSHAPING)` — the non-`_gcc` form
(plan Ln 265-266; `systemPatterns.md` Ln 63; the `_gcc` variant expands to
nothing on MSVC, `codingConventions.md` Ln 64). The class-level marker is
sufficient on MSVC (`__declspec(dllexport)` on the class exports its members —
the `propertyvalue.h` Ln 56 pattern); `currentthread.h` Ln 36-83 additionally
marks members, which is harmless belt-and-braces.

**ShapeContext** (pimpl). Holds `TS_shape_context* m_context`. The six creation
functions map to constructors/factories; `TS_SizeOfShapeContext` is static;
`TS_DestroyShapeContext` is the destructor (safe unconditionally — it frees the
arenas and frees the context itself only when Create-allocated,
`api.h`/`qor_textshaping.h` Ln 312-316). Every Context-first function becomes a
method, dropping the leading parameter (the maintainer's point). Construction
ambiguity must be handled: `ShapeContext(0, 0)` is ambiguous between an
allocator overload and a memory overload, so the Create variants take
constructors and the Place/FixedMemory variants take static factories (or a
disambiguating tag) — decision Q4. PushFont returns a `TS_font*`; the class
exposes the context-font handle (`uint32_t`) rather than the raw pointer, and
documents the lifetime rules of section 6. Run/codepoint iteration keeps the
TS structs (`TS_run`, `TS_shape_codepoint`) as the output vocabulary.

**ShapeConfig** (pimpl). Holds `TS_shape_config* m_config`. Ctors mirror
`TS_CreateShapeConfig2`/`TS_PlaceShapeConfig2` (and the non-variation
variants); dtor -> `TS_DestroyShapeConfig`; `TS_ShapeConfigUid`, the
SizeOf pair and the compress pair become methods/statics. The Place variants
take caller memory; no ownership flag is needed because `TS_DestroyShapeConfig`
is a no-op on a non-Create config (`qor_textshaping.h` Ln 988-992). This class
is the one documented as shareable across threads (immutable —
`qor_textshaping.h` Ln 136-138).

**ShapeFont** (value-hold, not pimpl). Holds `TS_font m_font` by value plus,
optionally, the file-image buffer it owns. Factories `FromFile`/`FromMemory`;
`IsValid`, the info/variation/metric/name-string queries become methods;
`TS_FontCount` and `TS_WindowsIdsForLanguage` are static. Dtor -> `TS_FreeFont`
(safe unconditionally: it frees only `Font->Blob` and is a no-op when there is
no blob/allocator — `font/lifecycle.cpp` Ln 151-157). Two verified facts make
this clean: (a) after `TS_FontFromMemory`/`FromFile` returns, the font's blob
is self-contained — `TS_PlaceBlob` copies and byteswaps into `OutputMemory`
(`font/lifecycle.cpp` Ln 55-72), so `FromMemory` does **not** retain the
caller's bytes; (b) `TS_FontFromFile`'s `FileData` out-param is caller-owned
and freed by the caller (`font/lifecycle.cpp` Ln 108-117), so the class either
passes `FileData = 0` (image freed internally — the common case) or takes
ownership of it for its dtor. The low-level two-phase `TS_LoadFont`/`TS_PlaceBlob`
pair is awkward to wrap (it needs a `TS_load_font_state`); decision Q5 leaves
it internal or exposes it as statics.

**ShapeGlyphs** (hybrid). Holds `TS_glyph_storage m_storage` by value (zero-init
+ `TS_InitializeGlyphStorage`) and `TS_glyph_config* m_glyphConfig` (pimpl-style,
created from a `ShapeConfig&` + feature overrides). Methods: `PushGlyph(font,
codepoint, userId)` (uses the internal config), `ClearActiveGlyphs`,
`FreeAllGlyphs`, `ActiveGlyphs()` (returns the `TS_glyph_iterator`), plus
statics `CodepointToGlyphId` and the iteration helpers. It exposes
`TS_glyph_storage*` through a documented accessor because `TS_ShapeDirect`
takes the raw storage pointer — the interop seam of section 7. Bundling
storage + config is the maintainer's ShapeGlyphs; the cost is that one config
cannot be shared across ShapeGlyphs instances (decision Q2).

**ShapeDirect** (static entry points + owned scratchpad). Holds
`TS_shape_scratchpad* m_scratchpad`, created from a `ShapeConfig&` at
construction (this is the fold — section 4). `Shape(glyphs, direction)` and
`Shape2(glyphs, direction, variationVectorNormalized)` call `TS_ShapeDirect`/`2`,
passing the internal scratchpad and `glyphs.Storage()`. `TS_SizeOfShapeScratchpad`
is a static. This makes ShapeDirect the coherent owner of the direct API's
per-thread runtime state instead of a two-function stub.

**ShapeBreaking** (value-hold). Holds `TS_break_state m_state` by value
(zero-init on construction; `TS_BreakBegin` initialises it —
`qor_textshaping.h` Ln 1181-1192). Methods `Begin`, `AddCodepoint`, `End`,
`Break(TS_break&) -> bool`. One-shot `BreakEntireString`/`Utf32`/`Utf8` and
`GuessTextProperties`/`Utf32`/`Utf8` are statics. No pimpl: `TS_break_state`
is a plain ~600-byte struct (definitions.h:2527-2582); a heap indirection would
buy nothing.

**ShapeOther** (static utilities). Statics for the codecs (`DecodeUtf8`,
`DecodeUtf16`, `EncodeUtf8`) and script helpers (`ScriptDirection`,
`ScriptIsComplex`, `ScriptTagToScript`). The font-coverage test
(`TS_font_coverage_test`, a value struct — definitions.h:2774) is either a
small value-wrapper class (`Begin(font)`, `Codepoint(cp)`, `End() -> bool`) or
statics over the struct — decision Q3. The name mirrors api.h's "Other stuff"
(166); `ShapeUtilities` is an acceptable alternative.

## 4. The homeless pieces

The seven categories leave three pieces of `api.h` without a home. Each is
resolved here:

- **Shape scratchpad (5 fns)** — folded into **ShapeDirect**. The scratchpad is
  only meaningful as the direct API's per-thread runtime state, created from a
  config; the docs say "in practice, you are only ever shaping text with a
  single active configuration" (`qor_textshaping.h` Ln 681-684). One
  ShapeDirect per (config, thread) is the natural usage, so the fold keeps the
  category count at seven. The alternative — a separate eighth `ShapeScratchpad`
  class — is defensible (the rule of 7 is "about 7") but splits the direct API's
  state across two classes for no consumer benefit. Decision Q1.
- **Glyph iteration (2 fns)** — `TS_GlyphIteratorNext`/`IsValid` operate on the
  `TS_glyph_iterator` value struct, which is also the Glyphs member of
  `TS_run`. They become static helpers on ShapeGlyphs (keeping the TS struct as
  the vocabulary), not a per-instance method. A small value-wrapper iterator
  class (`Next(TS_glyph*&) -> bool`) is ergonomic polish for the UI consumer;
  deferred to keep Step F minimal — decision Q3.
- **`TS_LoadFont`/`TS_PlaceBlob` (2 fns)** — the manual two-phase load needs a
  `TS_load_font_state` and explicit scratch/output buffers; the common path is
  `TS_FontFromMemory`, which does both internally (`font/lifecycle.cpp` Ln 53-62).
  Decision Q5: leave them internal (the wrappers cover the common path) or
  expose them as ShapeFont statics.

## 5. The D2 decisions

- **Input type.** Raw buffers only — UTF-8 / UTF-16 / UTF-32 and codepoint
  sequences, exactly as `api.h` takes them today. **No `qor::String` at the
  boundary.** This is forced by the consumer: `abstractstring.h` lives in
  `qor_text`, and if `qor_text` gains shaping methods it must link
  `qor_textshaping` (section 6); shaping taking `qor::String` would make
  `qor_textshaping` link `qor_text`, a cycle. The abstractstring-side adapter
  transcodes (it already has `Transcode` and the codepage codecs) and feeds
  shaping's buffer entry points. Step E design section 11 already flags the
  `codec/utf` overlap with `qor_text`'s codepages; the cycle constraint settles
  it — shaping keeps `codec/utf`, and the overlap is resolved consumer-side or
  by a future lower module, never by `qor_textshaping -> qor_text`.
- **Output shape.** The TS structs stay the output vocabulary: `TS_run`/`TS_run2`
  already carry glyph + position/advance clusters (`TS_glyph` has Id,
  AdvanceX/Y, OffsetX/Y, UserIdOrCodepointIndex — definitions.h:2606-2679), and
  the API already mandates copying out during iteration ("Memory is reused from
  one run to the next", `qor_textshaping.h` Ln 443-446). No new output types are
  introduced in Step F; consumers copy what they need. Glyph IDs alone are
  sufficient for rasterization callers via `TS_glyph::Id`.
- **Streaming-context API vs class-based wrapper.** The class-based wrapper wins
  (the maintainer's preference), and it sits **on top of** the unchanged
  streaming `api.h` functions: the context API stays streaming internally, the
  class hides the `TS_shape_context*` and the Begin/End/Run protocol. Nothing in
  the ported code changes.
- **Thread-safety stance.** Document per class, defaulting to the conservative
  reading: **only `ShapeConfig` is shareable** (immutable, "trivially shared
  among threads", `qor_textshaping.h` Ln 136-138). `ShapeDirect`/scratchpad is
  per-thread mutable. `ShapeContext` is not thread-safe (single context, internal
  arenas). `ShapeFont` is safe for concurrent **read-only** use after load only
  when it is **not** pushed into a context — context shaping mutates the font
  (`TS_ShapeBegin` clears the font's Interned flags; `TS_ShapePushFont2` binds
  the caller's font into the context, `engine/context_font.cpp` Ln 205-227).
  These claims must be verified against the mutation sites before they are
  written into the class docs, not assumed — risk R5.

## 6. The consumers and the dependency direction

- **abstractstring.h (qor_text).** `qor_text` today links `qor_module qor_host
  qor_reporting qor_unicode` (`text/CMakeLists.txt` Ln 32) — no shaping. Adding
  shaping methods to `AbstractString` adds a `qor_text -> qor_textshaping` link.
  Cycle-safe today: `qor_textshaping` links `qor_module qor_host qor_reporting
  qor_current qor_unicode` (`shaping/CMakeLists.txt` Ln 90), nothing back into
  `qor_text`. **Hard constraint recorded:** `qor_textshaping` must never link
  `qor_text`, or the two become a cycle. The shaping methods on `AbstractString`
  are a later consumer-side change, not part of Step F; Step F only has to make
  the API consumable (buffer entry points, exported classes).
- **UI code.** Uses breaking and shaping directly. Needs ergonomic run/glyph
  iteration (section 4's iterator helpers) and the per-thread direct-API flow
  (ShapeConfig -> ShapeDirect -> ShapeGlyphs -> Shape). The class set above is
  shaped for exactly this flow.
- **TTF integration (src/components/data/formats/ttf, `qor_ttf`).** The
  dependency must run **components -> qor, never qor -> components**
  (`systemPatterns.md` Ln 5). `qor_ttf` links `qor_module qor_host qor_current
  qor_reporting qor_text` (`tf/CMakeLists.txt` Ln 14) and its `RawFont` holds
  per-table `BlobBuffer`s (head/cmap/loca/glyf/hhea/hmtx/kern/gpos —
  `rawfont.h` Ln 91-100), a structured parse for rasterization, **not** the
  whole font image. Shaping parses the whole image itself (`font/ttf_*`). So
  integration is a **consumer-side adapter** that hands the font file image to
  `TS_ShapePushFontFromMemory` / `TS_FontFromMemory` — which is why Step F makes
  the memory entry points first-class (ShapeFont::FromMemory,
  ShapeContext::PushFontFromMemory). Two TTF parsers coexist (shaping's
  `font/ttf_*` and `qor_ttf`); that duplication is acknowledged, not resolved
  here. D6's stdio -> pipeline replacement of shaping's internal loader
  (`shaping/plan.md` Ln 24-26) is a separate future decision; it can use
  `qor::pipeline` (a qor module) but cannot link `qor_ttf` directly.

## 7. Export mechanics

- **Marker.** `qor_pp_module_interface(QOR_TEXTSHAPING)` on each class
  (`configuration.h` Ln 33-34 via `codingConventions.md` Ln 56-61: defined token
  -> export, undefined -> import). `QOR_TEXTSHAPING` is already a PRIVATE compile
  definition on the library (`shaping/CMakeLists.txt` Ln 80-83); consumers never
  define it. The non-`_gcc` form is mandatory on MSVC (`systemPatterns.md` Ln 63).
- **TS structs/enums need no markers.** They are plain structs/enums in
  `definitions.h`; both sides include the same header, so layout is compatible.
  The wrappers are the callable surface; the TS types remain the data vocabulary.
- **Interop escape hatch.** Each wrapper exposes its underlying TS handle through
  a documented accessor (`ShapeConfig::Config()`, `ShapeGlyphs::Storage()`,
  `ShapeFont::Font()`) because the `api.h` functions take raw TS pointers and the
  classes must interoperate (ShapeDirect passes `glyphs.Storage()` and the
  internal scratchpad to `TS_ShapeDirect`). Since `api.h` is not exported,
  consumers cannot call the TS functions directly, so the accessor is only usable
  by the shaping classes themselves and by code holding the TS vocabulary.
- **CMake: library-only sources.** The wrapper TUs go in a **separate** list
  (e.g. `QOR_TEXTSHAPING_INTERFACE_SOURCES`) compiled into `qor_textshaping`
  only — **not** into `qor_textshaping_golden_ported`. The drift driver compiles
  `QOR_TEXTSHAPING_CONVERTED_SOURCES` without `QOR_TEXTSHAPING` defined
  (`shaping/CMakeLists.txt` Ln 107-110, no compile definitions on that target),
  so an export-marked wrapper class there would resolve to `dllimport` and
  defining its members would error. The goldens are unaffected either way: the
  wrappers are additive and do not touch the api functions they call.
- **api.h / definitions.h stay unchanged** (the maintainer's preference). api.h
  remains the module-internal entry-point surface used by the wrappers, the
  drift driver and the golden tools. `docs/.../shaping/api.md` is updated in the
  same change to record the boundary decision (Ln 7-8 currently says it is
  undecided).

## 8. Risks

- **R1 — marker misresolution in the drift driver.** Mitigated by the
  library-only source list (section 7). Verified by a green build of both
  targets after wiring.
- **R2 — TS_font value semantics and context-push lifetime.** A `ShapeFont`
  passed to `ShapeContext::PushFont` is referenced by the context
  (`engine/context_font.cpp` Ln 205-227); the font must outlive the context or
  the push. Fonts pushed via `PushFontFromFile`/`FromMemory` are
  context-allocated and freed on pop/destroy (the returned pointer dangles —
  `qor_textshaping.h` Ln 402-405). The class docs must state both rules; the
  context-font handle (`uint32_t`) is exposed instead of the raw `TS_font*` to
  keep the dangling-pointer case off the happy path.
- **R3 — ShapeGlyphs bundling loses cross-instance glyph-config sharing.**
  "A single glyph_config can be shared by multiple glyphs"
  (`api.h` Ln 129-130); bundling gives each ShapeGlyphs its own config. The
  context API's internal cache deduplicates config creation, so this only bites
  direct-API callers wanting to share a feature set across runs. The split
  (separate GlyphConfig class) is the documented alternative — decision Q2.
- **R4 — the cycle constraint.** The abstractstring consumer forces
  `qor_textshaping` to never link `qor_text` (section 6). Recorded so a later
  codec-dedup effort does not introduce the cycle.
- **R5 — thread-safety claims.** Section 5's stance must be verified against the
  mutation sites (font Interned flags, arena use during shaping) before it is
  written into the class docs. Default to "only ShapeConfig is shareable" until
  verified.
- **R6 — two TTF parsers coexist.** Shaping's `font/ttf_*` and `qor_ttf` both
  parse TTF. Acknowledged; not resolved by Step F. The integration seam is the
  memory entry points, not shared parse code.

## 9. Execution plan (after the decisions in section 10)

Each step is independently verifiable; the build stays green and the goldens
stay green throughout (D7). The wrappers are additive, so the 34-case
goldensweep is unaffected at every step.

- **F1 — interface folder.** `shaping/interface/` + `purpose.md`; no classes yet.
  Green build.
- **F2 — ShapeContext** (the large one). pimpl + creation factories + methods.
  Build `qor_textshaping` (export markers resolve to dllexport); goldensweep
  green (34/34).
- **F3 — ShapeConfig + ShapeFont.** pimpl config; value-hold font with the
  ownership rules of section 6. Build green; goldensweep green.
- **F4 — ShapeGlyphs + ShapeDirect** (with the folded scratchpad). Build green;
  goldensweep green.
- **F5 — ShapeBreaking + ShapeOther.** Build green; goldensweep green.
- **F6 — wiring and docs.** `QOR_TEXTSHAPING_INTERFACE_SOURCES` in CMake
  (library-only); update `docs/.../shaping/api.md` (boundary decided), add the
  interface contract docs under `docs/src/qor/essentials/text/shaping/interface/`;
  refresh `shaping/status.md` and mark plan Step F. A consumer-side smoke test
  (Step G) verifies cross-DLL export (no LNK2019).
- **Step G** turns the interface into QORTest cases under `test/text/`.

F2-F5 are the substance; F1 is mechanical, F6 is wiring and docs.

## 10. Decisions (accepted 21 Dec 2026)

- **Q1 — scratchpad home.** Fold `TS_shape_scratchpad` into **ShapeDirect**
  (recommended; keeps seven categories, gives the direct API a coherent
  per-thread owner). Alternative: a separate eighth `ShapeScratchpad` class.
- **Q2 — ShapeGlyphs bundling.** Keep the maintainer's bundle (storage by value
  + config pointer; recommended for the first pass). Alternative: split
  `GlyphConfig` out if cross-instance config sharing becomes needed (R3).
- **Q3 — iterator ergonomics.** Static helpers over the TS structs (recommended
  minimal). Alternative: small value-wrapper iterator classes
  (`GlyphIterator`, `CodepointIterator`) as UI polish, deferred to Step G.
  Same question for the FontCoverageTest wrapper vs statics.
- **Q4 — ShapeContext construction.** Create variants as constructors,
  Place/FixedMemory as static factories (recommended; avoids the `ShapeContext(0,0)`
  overload ambiguity). Alternative: a disambiguating tag struct.
- **Q5 — LoadFont/PlaceBlob.** Leave internal (recommended; `FromMemory` covers
  the common path). Alternative: expose as ShapeFont statics for manual-memory
  callers.
- **Q6 — thread-safety stance.** Document per class, defaulting to "only
  ShapeConfig is shareable" until the mutation sites are verified (R5).
- **Q7 — folder and class naming.** `shaping/interface/` folder; class names as
  the maintainer proposed (`ShapeOther` mirroring api.h's "Other stuff";
  `ShapeUtilities` acceptable).

## 11. Out-of-scope observations

- The abstractstring shaping methods (a `qor_text` change adding the
  `qor_textshaping` link and transcode-and-feed adapters) are a consumer-side
  follow-up, not part of Step F.
- D6's stdio -> pipeline replacement of shaping's internal font loader is a
  separate future decision; it cannot link `qor_ttf` (layering) and is not
  pulled by Step F.
- The `codec/utf` vs `qor_text` codepage overlap (Step E design section 11) is
  settled by the cycle constraint (R4): shaping keeps `codec/utf`; any further
  dedup needs a lower module, not a `qor_textshaping -> qor_text` link.