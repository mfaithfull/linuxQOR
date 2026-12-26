# Implementation plan — carve `qor_textsegment` out of `qor_textshaping`

Source: `docs/qor_text_opportunities.md` §7 item 3, decision **D-1** (§8), with the
`definitions.h`/`api.h` owner split of §4/C6 and **Q-7** (script→direction lands here).
Date: 21 Dec 2026.
Predecessors: §7 item 1 (`qor_codec`) and §7 item 2 (script vocabulary → `qor_unicode`,
`qor_text_plan_2.md`) — both delivered. This carve is why item 2 had to land first:
`qor_textsegment` and `qor_textshaping` both resolve `TS_script` from `qor_unicode`.
Successor: §7 item 4 (`qor_bidi`), then the Group A String-level features (A2/A5/A6/A7)
that consume `qor_textsegment` from `qor_text`.

Line references below are the **current** tree (post item 2; `definitions.h` is 2478 lines,
not the 2836 the opportunities doc quotes — the script enums moved out). Re-locate every
symbol by name during implementation; the ranges are orientation, not gospel.

---

## 1. Goal

Move `qor_textshaping`'s `segment/` subsystem — the UAX #29/#14 break engine, the
classification machines, the text-property guesser, the segmentation tables and the
segment-owned vocabulary — into a new shared module **`qor_textsegment`**, the lower layer
of the accepted topology:

```
qor_unicode      <- qor_module qor_host qor_reporting qor_current
qor_codec        <- qor_module qor_host qor_reporting
qor_textsegment  <- qor_unicode, qor_module qor_host qor_reporting   (this plan)
qor_textshaping  <- qor_textsegment, qor_unicode, ...                (re-points here)
qor_text         <- qor_textsegment, qor_unicode, qor_codec, ...     (seam wired)
```

`qor_textshaping` keeps a dependency on `qor_textsegment` (its engine calls the break
engine — §3 of the opportunities doc). This is **not** a deletion from shaping; shaping
shrinks by the segment sources and the segmentation tables, and gains a link. The carve is
behaviour-preserving: the 34-case golden oracle must match byte-for-byte, and every test
must stay green. No value-space change, no API re-typing — the `TS_*` vocabulary moves
verbatim, exactly as item 2 did for the script enums.

## 2. What moves

### 2.1 Source files (whole, out of `shaping/segment/`)

| File | Why it moves |
|---|---|
| `segment/break_engine.{h,cpp}` | The break engine: `TSDoBreak`, `TSDoLineBreak`, `TSFlushDirection`, `TSBreakStateStartParagraph`, `TSbreak_flush_flags`, and the public `TS_BreakBegin/AddCodepoint/End/Break` definitions (`break_engine.cpp:1358-1387`). Zero references to `TS_font`/`TS_glyph`/`TS_shape_context`/`TS_language`/`TS_blob` (verified). |
| `segment/break_entry.cpp` | `TS_BreakEntireString{,Utf32,Utf8}` (`:38-67`), `TS_BreakEnd` (`:60-67` region). Needs `TS_DecodeUtf8` (see §4.2). |
| `segment/classification.{h,cpp}` | Grapheme break class/state machines **and** the Indic/Myanmar/Khmer/USE syllabic transition tables. Self-contained header (no shaping includes). |
| `segment/text_properties.cpp` | `TS_GuessTextProperties{,Utf32,Utf8}` (`:36-116`). |
| `segment/purpose.md` | Already records D-1; rewritten for the new module (§7). |

### 2.2 Vocabulary types (out of `shaping/definitions.h`, into `segment/definitions.h`)

All move **verbatim**, same names and values, into namespace `qor::textsegment`:

| Type | Current range | Note |
|---|---|---|
| `TS_break_flags` + enum | `definitions.h:1155-1187` | |
| `TS_japanese_line_break_style` + enum | `:1197-1211` | |
| `TS_break_state_flags` + enum | `:1213-1223` | used only by the break engine |
| `TS_text_format` + enum | `:1233-1242` | segment-only (guess/break entry points + ShapeBreaking) |
| `TS_direction` + enum | `:1244-1252` | |
| `TS_break_config_flags` + enum | `:1465-1471` | |
| `TS_unicode_bidirectional_class` + enum | `:1563-1578` | KBTS subdivision; stays here per Q-2 |
| `TS_line_break_class` + enum | `:1580-1659` | 68 classes + COUNT/CM/ZWJ/CJ/SOT/EOT |
| `TS_word_break_class` + enum | `:1662-1688` | |
| `QOR_PP_TS_MAXIMUM_CODEPOINT_SCRIPTS` | `:1724` | only user is `TS_break_state::ScriptSet` (`:2187`) |
| `TS_break` struct | `:2146-2155` | |
| `TS_bracket` struct | `:2157-2163` | |
| `TS_break_state` struct | `:2169-2224` | embeds `TS_break[8]`, `TS_bracket[64]`, the flags above |
| `TS_decode` struct | `:2226-2232` | **bridge** — see §4.2 |

The grapheme break class/state enums are **not** in `definitions.h` — they already live in
`segment/classification.h:34-94` and move with that file.

### 2.3 Table accessors (out of `shaping/ucd/tables.{h,cpp}`, into `segment/tables.{h,cpp}`)

The B2 segmentation data and the accessors that read it or qor_unicode data:

| Symbol | Current range | Consumer after the move |
|---|---|---|
| `TSUnicodeWordBreakClass_PageIndices/_Data` + `TSGetUnicodeWordBreakClass` | `tables.cpp:591-1280` | break engine (internal); analysis tools |
| `TSUnicodeLineBreakClass_PageIndices/_Data` + `TSGetUnicodeLineBreakClass` | `:1281-1948` | break engine; tools |
| `TSUnicodeGraphemeBreakClass_PageIndices/_Data` + `TSGetUnicodeGraphemeBreakClass` | `:1949-2516` | break engine; tools |
| `TSUnicodeBidirectionalClass_PageIndices/_Data` + `TSGetUnicodeBidirectionalClass` | `:3662-4403` | break engine; tools |
| `TSUnicodeFlags_PageIndices/_Data` + `TSGetUnicodeFlags` | `:2894-3661` | break engine **and** `font/glyph_lookup.cpp:206` → export |
| `TSScriptExtensions[486]` | `:70-88` | break engine |
| `TS_ScriptIdentity` + `TSScriptIdentities[178]` + `TSMapScriptIdentity` | `:4995-5199` | `TSGetUnicodeScriptExtension` only |
| `TSGetUnicodeScriptExtension` | `:5201-5237` | break engine; e5 tool |
| `TSScriptExtensionCount/Offset` | `:5274-5282` | break engine; e5 tool |
| `TSGetUnicodeMirrorCodepoint` | `:5239-5243` | break engine **and** `engine/shaping_ops.cpp:338` → export |

`TSGetUnicodeScriptExtension` and `TSGetUnicodeMirrorCodepoint` read `TSUnicodeUCD`
(qor_unicode data), so `segment/tables.cpp` needs its own `static qor::unicode::UCDFunctions
TSUnicodeUCD;` (mirroring `tables.cpp:44`). The residual shaping `tables.cpp` keeps one for
`TSGetUnicodeJoiningType`/`TSGetUnicodeCombiningClass` (`:4404-4422`). Two TU-local
singletons, one per module — no sharing, no cost (the adapter is stateless).

### 2.4 Functions (out of `shaping/api.h`, into `segment/api.h`, exported)

| Declaration | Current | Consumer after the move |
|---|---|---|
| `TS_GuessTextProperties{,Utf32,Utf8}` | `api.h:154-156` | ShapeBreaking; tests |
| `TS_BreakBegin/AddCodepoint/End/Break` | `api.h:158-161` | engine (`segmentation.cpp:48,151,180`, `shape_api.cpp:84`, `shape_input.cpp:203`, `shape_run.cpp:84`); ShapeBreaking |
| `TS_BreakEntireString{,Utf32,Utf8}` | `api.h:162-164` | ShapeBreaking; tests |
| `TS_ScriptDirection` | `api.h:179`, def `engine/script_shaper.cpp:69-73` | `ShapeOther::ScriptDirection`; tests (Q-7). Pure vocabulary check — no shaping-internal data. |
| `TS_DecodeUtf8` | `api.h:174`, def `codec/utf.cpp:40-119` | `engine/shape_input.cpp:266,289`; `ShapeOther::DecodeUtf8`; segment entry points (bridge — §4.2) |

### 2.5 The exported class

`interface/shape_breaking.{h,cpp}` (`ShapeBreaking`, `qor_pp_module_interface(QOR_TEXTSHAPING)`
at `shape_breaking.h:14`) moves to `segment/interface/`, re-marked `QOR_TEXTSEGMENT`. It is
the string-level surface the future `qor_text` bridge and the tests use (§3 API-boundary
note). Its only consumers are `test/text/test_shape_breaking.cpp` and docs — no production
caller outside shaping.

## 3. What stays in `qor_textshaping`

| Symbol / file | Why it stays |
|---|---|
| `TS_ScriptIsComplex` (`api.h:180`, `engine/script_shaper.cpp:57-67`) | reads `TSScriptProperties` (shaping shaper table, `engine/pipeline.cpp:341`) |
| `TSScriptIsWeak`/`TSShaperRtl`/`TSShaperIsComplex` (`engine/script_shaper.cpp:38-55`) | shaping-internal helpers |
| `TS_decode_utf16_flags` (`definitions.h:1473+`), `TS_encode_utf8` (`:2234-2239`), `TS_DecodeUtf16`/`TS_EncodeUtf8` (`codec/utf.cpp:121-193`) | codec family used by `font/name_lookup.cpp` and `ShapeOther`; stays with shaping's `codec/utf` (§4.2) |
| Residual `ucd/tables.cpp`: Decomposition, ParentDeltas, SyllabicInfo, JoiningType, CombiningClass, ParentInfo, UseClass + helpers (`:46-590, 2517-3661, 4404-4985, 5245-5284`) | engine/font-only (`font/glyph_lookup.cpp:205-212`, `core/types.cpp`, `engine/driver_support.cpp`, `engine/shaping_ops.cpp`) |
| `TS_shape_codepoint`/`TS_run` break fields (`definitions.h:2333-2336, 2432-2434`) | shaping types holding segment vocabulary; resolve via the re-export (§4.1) |
| `TS_shape_context::BreakState` (`core/types.h:422`) | the engine's embedded `TS_break_state`; type comes from segment |
| All of `engine/`, `font/`, the other `interface/` classes | shaping proper |

## 4. Design decisions

### 4.1 Namespace and re-export (the item-2 pattern, extended)

Moved types live in `qor::textsegment`. `qor_textshaping` must keep seeing them
**unqualified**, so `shaping/definitions.h` gains a second re-export block beside the
existing script block (`:37-43`), using C++20 `using` for the typedefs/structs/enum types
and `using enum` for the enumerators — verified on MSVC `/std:c++20 /W4` and
`clang++ -std=c++2a` in item 2 (a plain `using` of an unscoped enum does not bring its
enumerators into scope). `QOR_PP_TS_*` macros cross by `#include` (macros ignore
namespace), so `shaping/definitions.h` includes `segment/definitions.h` and the break-flag /
direction / line-break-class constants are visible to every shaping TU unchanged.

`segment/definitions.h` independently re-exports the script vocabulary from
`qor::unicode` (the same `using`/`using enum` block item 2 established), because
`TS_break::Script` is `TS_script` and the break engine reads `QOR_PP_TS_SCRIPT_*`. Both
modules pull scripts from `qor::unicode` directly; there is no transitive re-export between
them.

The classification enums (`TS_grapheme_break_class`, `TS_indic_syllabic_class`,
`TS_use_syllabic_class`, …) move with `classification.h` into `qor::textsegment`; the ones
the engine uses (`TS_indic_syllabic_class` and its enumerators) are added to the shaping
re-export block so `engine/cluster.cpp` compiles unchanged.

### 4.2 The codec bridge — `TS_decode` + `TS_DecodeUtf8` move, the rest stays

`segment/` is the lower layer and cannot call shaping's `codec/utf`. But the codec family
is used on both sides: `TS_DecodeUtf8` by the segment entry points **and** by
`engine/shape_input.cpp:266,289` + `ShapeOther::DecodeUtf8`; `TS_DecodeUtf16`/`TS_EncodeUtf8`
only by `font/name_lookup.cpp` + `ShapeOther`. C6 assigns the whole codec family to
`qor_codec`, but `codec/utf.cpp` is coupled to shaping core (`TSReadU16Unaligned_`
`core/types.cpp:320`, `TSByteSwap16` `core/macros.cpp:38`) that `font/` also uses heavily —
moving the family to `qor_codec` now would ripple through shaping's font/core TUs, and the
opportunities doc leaves codec consolidation unsequenced.

**Decision (bridge):** move exactly what the carve needs — `TS_decode` (`:2226-2232`) and
`TS_DecodeUtf8` (`codec/utf.cpp:40-119`) — into `qor_textsegment`, exported. `TS_DecodeUtf8`
needs only `QOR_PP_TS__ZERO` (`{}`) and `QOR_PP_TS__FOR` (loop macro), both trivial and
re-defined locally in the segment TU; it needs no `TSReadU16Unaligned`/`TSByteSwap16`.
`TS_DecodeUtf16`, `TS_EncodeUtf8`, `TS_encode_utf8` and `TS_decode_utf16_flags` stay in
shaping's `codec/utf`. `TS_DecodeUtf16` returns the moved `TS_decode` — shaping's
`definitions.h` re-exports it (§4.1), so it compiles. The codec family is rejoined in
`qor_codec` by the deferred consolidation work; this split is a recorded bridge, not a
final home.

### 4.3 The export surface

`api.h` is internal today (no export markers, `status.md:128-130`), so no free `TS_*`
function is reachable across a DLL boundary. The carve fixes this for the segment module:
every moved function that **any other module** consumes gets
`qor_pp_module_interface(QOR_TEXTSEGMENT)` on its declaration in `segment/api.h` (the
free-function export precedent is `unicode/scripts_ts.h:382`). When `QOR_TEXTSEGMENT` is
undefined (shaping, tools, `qor_text`) the marker resolves to `dllimport`; defined (the
segment target) to `dllexport` (`configuration.h:33`, `systemPatterns.md:37,63`).

Exported (marked): the §2.4 functions, plus the table accessors `TSGetUnicodeFlags`,
`TSGetUnicodeMirrorCodepoint`, `TSGetUnicodeScriptExtension`, `TSScriptExtensionCount/Offset`,
`TSGetUnicode{Word,Line,Grapheme}BreakClass`, `TSGetUnicodeBidirectionalClass` (the tools
link the module and import these; exporting the break-class accessors also future-proofs
A5/A6/A7).

Internal (unmarked): `TSDoBreak`, `TSDoLineBreak`, `TSFlushDirection`,
`TSBreakStateStartParagraph`, `TSbreak_flush_flags`, the C1–C4 line-break macros, and
`TS_GraphemeBreakTransition` (only the break engine reads it).

**Classification syllabic tables:** `engine/cluster.cpp` reads `TS_IndicSyllabicTransition`
(`:148`), `TS_UseTransition` (`:739`), `TS_KhmerSyllabicTransition` (`:798`),
`TS_MyanmarSyllabicTransition` (`:924`) — cross-DLL now, so those four `extern` declarations
in `classification.h` get the marker. They are syllabic-clustering data owned by the engine
but physically living in segment's `classification.h`; marking them is the acyclic bridge.
Known wart: a future split of `classification.h` (grapheme → segment, syllabic → shaping)
would be cleaner ownership; not done here.

### 4.4 `ShapeBreaking` moves, name kept

The class keeps its name (only test + docs reference it; renaming is orthogonal churn and
the whole carve is name-preserving). It re-homes to `segment/interface/`, re-marked
`QOR_TEXTSEGMENT`, namespace `qor::textsegment`. Inside the module its calls to
`TS_Break*`/`TS_Guess*` are local (no import). `test_shape_breaking.cpp` re-points its
include and `using namespace`; `QORTest` gains an explicit `qor_textsegment` link.

### 4.5 Reference tools and the drift driver

- **Drift driver** `qor_textshaping_golden_ported` (`shaping/CMakeLists.txt:122`) compiles
  `QOR_TEXTSHAPING_CONVERTED_SOURCES`, which includes `segment/*.cpp` and `ucd/tables.cpp`.
  After the carve it drops the segment sources from that list and links `qor_textsegment`
  (the existing POST_BUILD DLL copy at `:130-137` carries the runtime DLL). It still compiles
  the residual shaping sources; goldens must be byte-identical.
- **The four ucd analysis executables** (`:145,154,163,174`) compile `ucd/tables.cpp`
  directly and reference both moved and residual accessors (sweep: CombiningClass/Mirror/
  Word/Line/Bidi/Joining/ScriptExtension/Flags/Syllabic/Grapheme/Decomposition; gap:
  Word/Line/Bidi; e4: Decomposition/Flags/Syllabic/Grapheme; e5: ScriptExtension only).
  Each gains a `qor_textsegment` link and includes **both** `segment/tables.h` (moved
  accessors, imported) and `shaping/ucd/tables.h` (residual, compiled statically). They do
  **not** compile `segment/tables.cpp` (that would clash with the imported definitions).
  Reference-only; they must build and link, their reports are not gated.

### 4.6 The `qor_text` seam

D-1 puts `qor_text -> qor_textsegment`. Wire it now (one line, `text/CMakeLists.txt:22`):
zero callers today, acyclic (segment links nothing back into text), and it is the seam the
Group A features (A2 titlecase, A5 grapheme iteration, A6 `Words()`, A7 `BreakLines()`)
land on. Mirrors the Step E2 seam-wiring precedent (`shaping/CMakeLists.txt:100-105`).

## 5. New module layout

```
src/qor/essentials/text/segment/
  qor_textsegment.cpp          module registration (ThisModule, copy qor_codec.cpp:1-16 pattern)
  api.h                        exported segment API (marked free functions + class)
  definitions.h                segment-owned vocabulary + script re-export from qor::unicode
  tables.h / tables.cpp        segmentation tables + shared accessors (split from ucd/tables.*)
  break_engine.h / break_engine.cpp
  break_entry.cpp
  classification.h / classification.cpp
  text_properties.cpp
  interface/shape_breaking.h / shape_breaking.cpp
  purpose.md
```

`segment/CMakeLists.txt` mirrors `codec/CMakeLists.txt`: `add_library(qor_textsegment SHARED
…)`, `target_compile_definitions(… PRIVATE QOR_TEXTSEGMENT qor_pp_ver_*=…)`,
`target_link_libraries(qor_textsegment qor_module qor_host qor_reporting qor_unicode)`.
`qor_unicode` is required (`tables.cpp` reads `TSUnicodeUCD`; `definitions.h` pulls
`scripts_ts.h`). Add `qor_current` only if the build demands it. Parent
`text/CMakeLists.txt` gains `add_subdirectory(segment)` (`:3-5`). Every new source carries
`// doc: docs/src/qor/essentials/text/segment/<name>.md` (AGENTS.md source-doc rule); the
docs may not exist yet but the line is added, and the contract docs are written in §7.

## 6. Steps

Each step leaves the tree building. Steps 2, 3 and 5 are atomic (a type/function's
definition and its re-export must land together); the others are independent.

1. **Module skeleton.** Create `segment/` with `qor_textsegment.cpp` (registration TU),
   `CMakeLists.txt` (§5), `purpose.md`. Add `add_subdirectory(segment)` to
   `text/CMakeLists.txt`; make `qor_textshaping` link `qor_textsegment`
   (`shaping/CMakeLists.txt:105`). Build: the empty module compiles, shaping unchanged.

2. **Move the vocabulary (atomic).** Create `segment/definitions.h` with the §2.2 types
   (verbatim) + the script re-export block. In `shaping/definitions.h`: include
   `segment/definitions.h`, delete the §2.2 type definitions, add the `using`/`using enum`
   re-export block (§4.1). Build `qor_textshaping`: every call site
   (`TS_shape_codepoint::BreakFlags`, `TS_run::Direction`, the break engines) resolves
   through the re-export. Spot-check `QOR_PP_TS_BREAK_FLAG_*`, `QOR_PP_TS_DIRECTION_*`,
   `QOR_PP_TS_LINE_BREAK_CLASS_*` values are unchanged.

3. **Move classification (atomic).** Move `classification.{h,cpp}` to `segment/`. Mark the
   four syllabic/USE `extern` tables (§4.3). Re-point the five engine includes of
   `../segment/classification.h` (`cluster.cpp:35`, `shaper_support.cpp:35`,
   `shape_config.cpp:35`, `shape_direct.cpp:35`, `shaping_ops.cpp:36`) at
   `src/qor/essentials/text/segment/classification.h`. Add the classification enums the
   engine uses to the shaping re-export. Build.

4. **Split the tables.** Create `segment/tables.{h,cpp}` with the §2.3 accessors + a
   `TSUnicodeUCD` static; mark the exported ones. Trim `shaping/ucd/tables.{h,cpp}` to the
   residual set (§3), keeping its `TSUnicodeUCD` static. Re-point `font/glyph_lookup.cpp:206`
   and `engine/shaping_ops.cpp:338` at the imported `TSGetUnicodeFlags`/
   `TSGetUnicodeMirrorCodepoint` (via `segment/tables.h`). Build `qor_textshaping` + the
   four analysis tools (§4.5 link/include changes land here or step 7).

5. **Move the engines and the api split (atomic).** Move `break_engine.{h,cpp}`,
   `break_entry.cpp`, `text_properties.cpp` to `segment/`; they include `segment/api.h` +
   `segment/definitions.h`. Create `segment/api.h` with the §2.4 declarations (marked) and
   the `ShapeBreaking`-facing surface. Move `TS_decode` + `TS_DecodeUtf8` per §4.2; delete
   them from shaping's `codec/utf.{h,cpp}` + `api.h:174`. In `shaping/api.h`: delete
   `:154-164,174,179` and `#include "src/qor/essentials/text/segment/api.h"` so shaping's
   existing TUs still see the declarations (now `dllimport`). Move `TS_ScriptDirection`'s
   definition out of `engine/script_shaper.cpp:69-73` into segment. Re-point the engine
   `TS_Break*` call sites' includes if they relied on shaping `api.h` (they now get it via
   the include). Build `qor_textshaping` + the drift driver.

6. **Move ShapeBreaking + re-point the test.** Move `interface/shape_breaking.{h,cpp}` to
   `segment/interface/`, re-mark `QOR_TEXTSEGMENT`, namespace `qor::textsegment`. Update
   `test/text/test_shape_breaking.cpp:12,16` (include + `using namespace qor::textsegment`).
   Add `qor_textsegment` to `QORTest`'s link lists (`test/CMakeLists.txt:112,123`). Build.

7. **Re-point the reference tools.** Apply §4.5 to the four ucd executables and the drift
   driver (drop segment sources from `QOR_TEXTSHAPING_CONVERTED_SOURCES`
   `shaping/CMakeLists.txt:66-69`, add the `qor_textsegment` link). Build all.

8. **Wire the `qor_text` seam.** Add `qor_textsegment` to `qor_text`'s link
   (`text/CMakeLists.txt:22`). Build.

9. **Verify (§8).** Full build; `QORTest` green; goldens byte-identical.

10. **Documentation (§7).**

## 7. Documentation

- New `docs/src/qor/essentials/text/segment/` contract docs for each moved file
  (`api.md`, `definitions.md`, `tables.md`, `break_engine.md`, `classification.md`,
  `text_properties.md`, `interface/shape_breaking.md`), plus a module `purpose.md`. State
  the D-1 topology and the §4.2 codec bridge.
- `shaping/definitions.md`, `shaping/api.md`, `shaping/ucd/tables.md`,
  `shaping/codec/utf.md`, `shaping/engine/script_shaper.md`,
  `shaping/interface/shape_breaking.md` (deleted/moved), `shaping/engine/pipeline.md`:
  record what left. Read each before editing; update in the same change.
- `shaping/segment/purpose.md` → rewritten as `segment/purpose.md` (the §6 hygiene note:
  "Internal to the module, not part of the exported interface" is now false — it is a
  module boundary).
- `shaping/status.md`: the §6 hygiene items about `segment/text_properties.h` /
  `segment/break_entry.h` (which do not exist) and the shaping-vs-segment split.
- `text/status.md`: note the new module.
- `qor_textshaping.h:1332,1376,1185-1196` KBTS doc blocks for breaking: add a note that the
  declarations now live in `qor_textsegment` (documentation only; the block is not a
  declaration — `api.h` supplies the real ones).

## 8. Verification

- Full build green: `qor_textsegment`, `qor_textshaping`, `qor_text`, the drift driver, the
  four analysis executables, `QORTest`. Regenerate `cmakebuild` after every `CMakeLists.txt`
  change (`techContext.md:22-24`); build one target per command.
- `QORTest` green from its own build directory: `[OK](n/n)`, exit 0. `test_shape_breaking`
  (5 cases) and `test_shape_other` (`ScriptDirection`/`ScriptIsComplex`) pass.
- **Golden oracle byte-identical:** `test_shape_goldens` matches `test/data/goldens`
  byte-for-byte. The carve preserves every value and every code path; any diff is a bug,
  not a re-baseline.
- Spot-check enum values against pre-move: `QOR_PP_TS_BREAK_FLAG_ANY`,
  `QOR_PP_TS_DIRECTION_RTL`, `QOR_PP_TS_LINE_BREAK_CLASS_COUNT`, a `QOR_PP_TS_SCRIPT_*`
  constant, and `TS_break_state` field order (it crosses the DLL boundary by value through
  `TS_shape_context::BreakState` — layout must be identical, which verbatim move guarantees).
- Confirm `qor_textshaping` no longer defines any moved symbol (no duplicate definitions
  across the two DLLs); the drift driver links rather than recompiles segment.

## 9. Risks and notes

- **Value/layout preservation is the whole point.** Types move verbatim; `TS_break_state`
  is embedded by value in shaping's `TS_shape_context` and held by value in `ShapeBreaking`
  — both DLLs must agree on its layout, which the same header guarantees. Any golden diff
  is a bug.
- **The re-export is load-bearing.** If `using enum` were unavailable the carve would need
  ~12 per-enumerator re-export blocks; C++20 is tree-wide and item 2 verified the pattern on
  both toolchains.
- **The export markers are the new seam.** `api.h` was internal; the marked free functions
  are the first cross-DLL `TS_*` surface. Use `qor_pp_module_interface(QOR_TEXTSEGMENT)`
  (not the `_gcc` variant — `systemPatterns.md:63`).
- **The codec bridge (§4.2) is deliberate and temporary.** `TS_decode`/`TS_DecodeUtf8` live
  in segment until the deferred codec consolidation rejoins the family in `qor_codec`. Do
  not let it spread: `TS_DecodeUtf16`/`TS_EncodeUtf8` stay in shaping.
- **Do not touch `qor::unicode::script` or `scripts.h`.** The two script vocabularies coexist
  by design (Q-1); consolidation stays deferred (§8 of the opportunities doc).
- **Ordering relative to item 4.** `qor_bidi` (§7 item 4) lands after this carve and reads
  qor_unicode's BIDI_CLASS (Q-6 coexistence); the KBTS Bidi_Class table moved here with the
  break engine is exactly the table `qor_bidi` will sit beside, not replace.
- **Group A is now reachable.** With `qor_text -> qor_textsegment` wired (step 8), A2/A5/A6/A7
  can land without touching shaping — the topology's promised payoff.