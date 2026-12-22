# Implementation plan — raise `qor_bidi` (UAX #9 bidirectional resolution)

Source: `docs/qor_text_opportunities.md` §7 item 4, decision **D-2** (§8), with **Q-2**/**Q-6**
(§4/C1) and the target topology of §1.
Date: 22 Dec 2026.
Predecessors: §7 items 1-3 delivered — `qor_codec` (`bed4ade0`), script vocabulary →
`qor_unicode` (`b9071464`, `qor_text_plan_2.md`), `qor_textsegment` carve (`5426ce08`,
`qor_text_plan_3.md`). This item lands after the carve, per §7.
Successor: §7 items 5-8 (Group A String-level features A1/A3/A4, A14, A2, A5-A7) consume
`qor_textsegment` and are orthogonal to `qor_bidi` — this module blocks none of them.

Line references below are the **current** tree (post item 3). Re-locate every symbol by name
during implementation; the ranges are orientation, not gospel.

---

## 1. Goal

Raise **`qor_bidi`**: a new module owning UAX #9 (tr9-52) bidirectional **resolution** — the
piece shaping never had. Today the break engine carries run-direction detection for breaking
(a 2-slot shift buffer, an N1-equivalent neutral resolution, bracket pairing), and shaping
carries whole-run glyph reversal and glyph mirroring, but **embedding levels, explicit
direction control and level-based visual reordering are absent** (§4/C1: "No level stack; no
hits for `0x202A-0x202E`, `0x2066-0x2069`, or `EmbeddingLevel` anywhere in `*.cpp`").
`qor_bidi` implements them faithfully on `qor_unicode`'s authoritative data, per Q-6.

This is the **opposite shape from items 1-3**: those were moves/extractions of existing code
with verbatim vocabularies. Item 4 is **net-new** — no code moves out of `qor_textsegment` or
`qor_textshaping`, no value-space change, no re-typing. The KBTS break engine keeps its legacy
direction-flush behaviour (Q-6: "No behaviour change, no golden risk, fully reversible").
`qor_bidi` is the standard-faithful resolution sitting beside it — that is where the
digit-resolution divergence the break engine admits (`segment/break_engine.cpp:1115-1121`) is
fixed "in one place": qor_bidi resolves digits per the standard, and the break engine's
papered-over path stays as the legacy breaking behaviour.

Topology (§1):

```
qor_unicode      <- qor_module qor_host qor_reporting qor_current
qor_bidi         <- qor_module qor_host qor_reporting qor_unicode      (this plan; Q-6)
qor_textsegment  <- qor_unicode, ...                                   (unchanged)
qor_textshaping  <- qor_textsegment, qor_unicode, ...                  (unchanged)
qor_text         <- qor_textsegment, qor_unicode, qor_codec, ...       (unchanged)
```

`qor_bidi` links `qor_unicode` only. It does **not** link `qor_textsegment`,
`qor_textshaping` or `qor_text` (Q-2's "raised above it" = it sits above the lower segment
module in the stack as a sibling consumer of the same authoritative data, not as a dependent;
the §1 topology line is the link list). Acyclic in every direction, and removable without
touching anything else.

## 2. What stays where (nothing moves)

| Symbol / behaviour | Home | Why it stays |
|---|---|---|
| Direction-flush + 2-slot class resolution (W3/W5/W6/W7-equivalents, NSM, EN/AN/ET coercion, N1-equivalent) | `segment/break_engine.cpp:1010-1147` | Drives breaking's direction flags; KBTS legacy; the goldens depend on it |
| Digit-resolution divergence comment | `segment/break_engine.cpp:1115-1121` | Accurate record of the legacy behaviour; qor_bidi is the standard-faithful path alongside it |
| Bracket pairing (mirror-codepoint stack, 64 slots) | `segment/break_engine.cpp:310-382` | Breaking's legacy pairing; qor_bidi does its own N0 pairing from qor_unicode data |
| KBTS Bidi_Class table + `TSGetUnicodeBidirectionalClass` | `segment/tables.{h,cpp}` (Q-2) | Breaking's legacy direction-flush data; stays in the lower module |
| `TS_direction` / `TS_unicode_bidirectional_class` vocabulary | `segment/definitions.h:125-157` | Segment's breaking vocabulary; qor_bidi owns its own (no TS_ prefix — this is not a KBTS port) |
| Glyph mirroring in RTL runs | `shaping/engine/shaping_ops.cpp:328-344` | Font/glyph-level mirroring during shaping (needs font coverage); a different concern from codepoint-level mirroring |
| Whole-run glyph reversal | `shaping/engine/shaping_ops.cpp:1531-1533` | Shaping's run output; not UAX #9 reordering |
| `TS_ScriptDirection` (script→direction) | `segment/api.h:64` | Script detection is segment's (Q-7); bidi resolution needs no script |

## 3. Scope — the UAX #9 pieces `qor_bidi` owns

Per tr9-52. (The opportunities doc's "P2/P3, P4" shorthand covers these phases; tr9 numbers
them P1-P3, X1-X10, W1-W7, N0-N2, I1-I2, L1-L4.)

| Phase | Rules | State today | qor_bidi |
|---|---|---|---|
| Paragraph level | P1-P3 | Break engine takes the first directional hint as the paragraph direction (`qor_textshaping.h:422-423`) | Implements P2/P3 auto-detection + explicit override (HL1-style) |
| Explicit levels/directions | X1-X10 (LRE/RLE/LRO/RLO/PDF; LRI/RLI/FSI/PDI; max_depth 125, BD2) | **Absent** — no level stack | Implements the level stack, directional-override status (BD6), isolates (BD8), depth limit |
| Weak types | W1-W7 (NSM, EN/AN/ET coercion) | 2-slot buffer in the break engine (legacy) | Implements per the standard — the digit rules the break engine diverges from |
| Neutral/isolate types | N0-N2 (bracket pairing BD14-BD16, neutral resolution) | Break engine pairs brackets via mirror codepoints | Implements N0 pairing (mirror-based, §4.8) + N1/N2 |
| Implicit levels | I1-I2 | Absent | Implements |
| Reordering | L1-L4 | Only whole-run reversal in shaping | Implements level-run reordering → visual order |
| Mirroring | tr9 §7 | Glyph mirroring in shaping (font-level) | Implements codepoint-level mirroring (Bidi_Mirroring_Glyph via qor_unicode) |
| Control characters | X9; Bidi_Control property | Absent | Identifies/handles the directional formatting characters |

## 4. Design decisions

### 4.1 Module placement, links, namespace

- `src/qor/essentials/text/bidi/`, DLL `qor_bidi`, namespace `qor::bidi`, compile definition
  `QOR_BIDI`.
- Links: `qor_module qor_host qor_reporting qor_unicode` — mirrors `segment/CMakeLists.txt:34`
  minus `qor_current` (the resolver reads no current-context state; add it only if the build
  demands). `qor_unicode` is required: the resolver reads `UCDFunctions` (§4.2).
- Registration: `qor_bidi.cpp` with a file-static `ThisModule()` only, copying
  `segment/qor_textsegment.cpp:11-15` (the recent text modules carry no `Library` singleton in
  the registration TU).
- CMake: copy `segment/CMakeLists.txt` — `add_library(qor_bidi SHARED ...)`,
  `target_compile_definitions(... PRIVATE QOR_BIDI qor_pp_ver_*=...)`,
  `target_link_libraries(...)`. Parent `text/CMakeLists.txt` gains `add_subdirectory(bidi)`
  (`:3-6`).
- **No TS_ prefix, no KBTS lineage.** KBTS has no UAX #9 (that is the §4/C1 finding), so there
  is nothing to port: `qor_bidi` is an original implementation. Files carry the QOR license
  header only — **no zlib/Jimmy Lefevre block** (unlike segment's ported sources). No `TS_*`
  symbols, so no collision risk with segment/shaping exports.

### 4.2 Data access — qor_unicode, per Q-6

The resolver holds a TU-static adapter, exactly as `segment/tables.cpp:41` does:
`static qor::unicode::UCDFunctions UCD;` (stateless; one per module, no sharing — the plan-3
precedent). Reads:

- `property(cp, BIDI_CLASS)` (`unicode/func.h:102`, dispatch `ucdtables_gen.hh:53959`) → an
  ordinal into the generated `ucd_bc_names[23]` (`ucdtables_gen.hh:53736`, UCD 18.0.0
  ordering). `qor_bidi` maps ordinals to its own `bidi_class_t` enum. **Read the actual
  `ucd_bc_names` array during implementation** — do not assume the ordering; the pinning test
  (§6 step 2) asserts every ordinal against `property_value_name(BIDI_CLASS, i)` so a
  regenerated table fails loudly rather than silently re-mapping. (Hardcode + pin matches the
  E5 adapter precedent `TSScriptIdentities`/`TSMapScriptIdentity`; an init-time name-resolved
  table is the fallback if the ordering proves unstable.)
- `mirroring(cp)` (`unicode/func.h:92`, `ucdfunctions.cpp:99-102`) → the
  Bidi_Mirroring_Glyph; returns `cp` itself when there is no mirror (the sweep records the KBTS
  0-for-no-mirror convention difference, `shaping/ucd_sweep.cpp:168-196`). qor_bidi uses
  `mirroring(cp) == cp` as "no mirror".
- `property(cp, BIDI_CONTROL)` (`unicodeproperty.h:37`) is available for a generic
  directional-formatting check; the X-pass distinguishes LRE/RLE/LRO/RLO/PDF/LRI/RLI/FSI/PDI by
  codepoint anyway (the algorithm must tell them apart), so the property is optional.

**Rejected:** adding a dedicated `bidi_class()` accessor or Bidi_Paired_Bracket properties to
`qor_unicode` — Q-6 says qor_bidi reads the BIDI_CLASS *property*; extending qor_unicode's
enum/generator is scope creep (and the BidiBrackets gap is §4.8).

### 4.3 Vocabulary — own, minimal

`definitions.h` in `qor::bidi`:

- `bidi_class_t` — the classes the resolver distinguishes (L, R, AL, EN, ES, ET, AN, CS, NSM,
  BN, B, S, WS, ON + the formatting characters), mapped from UCD ordinals.
- Embedding level type (`uint8_t` suffices — max_depth is 125, BD2).
- `MAX_DEPTH = 125` (BD2 — "will not be increased (or decreased) in future versions"; safe as a
  constant).
- `BRACKET_STACK_SIZE = 63` (BD16 — "exactly 63 elements"). Note this differs from the break
  engine's 64-slot `TS_bracket` stack; they are independent.
- Direction / level-run result types (even level = L, odd = R, BD3).

No re-export block needed — qor_bidi pulls nothing from the segment/shaping vocabulary. It does
not include `scripts_ts.h` (bidi resolution needs no script).

### 4.4 Paragraph level — the divergence fix

The break engine carries `TS_direction ParagraphDirection` with a `DONT_KNOW` state, and its
digit rule resolves neutrals-flanked-by-uncoerced-digits to the paragraph direction "which may
be DONT_KNOW" because "the standard assumes the paragraph direction is always known, whereas in
our case it isn't" (`break_engine.cpp:1118-1120`). UAX #9 has no unknown-paragraph-level state:
P2/P3 **derive** the level from the first strong character, or a higher-level protocol supplies
it (HL1). `qor_bidi` therefore takes the paragraph level as either an explicit 0/1 or "auto"
(P2/P3), and its W5/W6/W7/N1/N2 digit rules run on a known level — the standard's model. A
future bridge maps `TS_direction` → paragraph level; qor_bidi never sees `TS_direction` (it does
not link segment).

### 4.5 Buffers and out-params

Raw codepoint buffers in (`const int* Utf32, int Count` — the segment/shaping Utf32 entry-point
convention), `std::vector` out-params. `qor_bidi` links only `qor_unicode`, so it cannot reach
`qor_text`'s buffer toolkit; the qor_unicode drivers already take `std::vector` out-params for
exactly this reason (`systemPatterns.md:39` — `FullCaseMapping`, `CollationSortKey`). Do not
link `qor_text` for buffers: it contradicts the topology and the cycle caution applies to the
transitive closure, not a target's direct link list.

### 4.6 Export surface — one exported class

`api.h` declares the module's single seam, an exported class per the §3 API-boundary note
("bridges go through exported classes"):

```cpp
namespace qor{ namespace bidi{

    class qor_pp_module_interface(QOR_BIDI) BidiResolver
    {
    public:
        BidiResolver();
        BidiResolver(const BidiResolver & src) = delete;
        BidiResolver & operator =(const BidiResolver & src) = delete;
        BidiResolver(BidiResolver && src) noexcept;
        BidiResolver & operator =(BidiResolver && src) noexcept;
        ~BidiResolver();

        // P2/P3 auto-detection, or an explicit paragraph level (HL1-style) when >= 0.
        static int ParagraphLevel(const int* Utf32, int Count, int ExplicitLevel);

        // Full resolution of one paragraph: per-codepoint embedding levels (X/W/N/I), and
        // optionally the display order (L1-L4 + mirroring). Out-params resized to Count.
        static void Resolve(const int* Utf32, int Count, std::vector<uint8_t>& Levels,
                            std::vector<int>* VisualOrder, int ExplicitLevel);
    };

}}//qor::bidi
```

- Class shape mirrors `ShapeBreaking` (`segment/interface/shape_breaking.h:14-44`: copy
  deleted, move allowed, static whole-string entry points). The name is trivial to adjust if the
  team prefers another.
- Marker is `qor_pp_module_interface(QOR_BIDI)` — **not** the `_gcc` variant
  (`systemPatterns.md:63`: the `_gcc` form expands to nothing on MSVC and produces LNK2019 for
  anything used across the DLL boundary).
- The engine itself is internal: stateless free functions in `resolver.cpp` (UAX #9 is a pure
  transform), wrapped by the class. No instance state is needed; resolution is per-paragraph.
- The class declaration lives in `api.h` (a single surface; the `interface/` folder only pays
  off with multiple classes — segment/shaping carry several).

### 4.7 The digit-resolution divergence

`qor_bidi` implements W5/W6/W7 and N1/N2 per tr9-52, including the digit cases the break engine
diverges from. The break engine is **not** touched: its divergence comment stays as an accurate
record of the legacy breaking behaviour (Q-6). `qor_bidi`'s contract doc records the
relationship: qor_bidi is the standard-faithful resolution; the break engine's path is legacy
breaking behaviour. Consumers needing standard bidi resolution use qor_bidi; consumers needing
breaking's direction flags use qor_textsegment.

### 4.8 Bracket pairing — mirror-based v1, BD16 gap recorded

UAX #9 N0/BD14-BD16 pair brackets via **Bidi_Paired_Bracket** / **Bidi_Paired_Bracket_Type**
(from `BidiBrackets.txt`), with canonical-equivalence matching for U+3008/3009 and
U+2329/232A. `qor_unicode` does not expose these: the properties are absent from
`unicode_property_t` (`unicodeproperty.h:13-94`), and `BidiBrackets.txt` is not in
`unicode/ucd/` (only `BidiMirroring.txt` is; the bpb/bpt aliases exist in
`PropertyAliases.txt`/`PropertyValueAliases.txt` but no table is generated).

**Decision (v1):** pair brackets through `mirroring()` — the break engine's precedent
(`break_engine.cpp:272,310-382`, and the sweep confirmed the mirror accessor is bucket A,
`ucd_sweep.cpp:168-196`). Open/close classification and the 63-slot stack follow BD16's shape.
**Recorded deviation:** mirror-based pairing is not strictly BD16 (no Bidi_Paired_Bracket value
matching, no U+3008/3009 / U+2329/232A canonical equivalence). Strict conformance is a follow-up
that would extend `qor_unicode` (add the BidiBrackets data + enum entries) — deliberately out of
this item's scope.

## 5. New module layout

```
src/qor/essentials/text/bidi/
  qor_bidi.cpp          module registration (ThisModule, copy qor_textsegment.cpp:1-15)
  api.h                 exported BidiResolver class (§4.6)
  definitions.h         bidi_class_t, MAX_DEPTH, BRACKET_STACK_SIZE, level/run types (§4.3)
  resolver.h            internal engine declaration (stateless free functions)
  resolver.cpp          UAX #9 engine (P/X/W/N/I/L + mirroring) + BidiResolver bodies
  purpose.md            folder purpose (Rule of 7, systemPatterns.md:16)
  CMakeLists.txt        §4.1
```

Every source carries `// doc: docs/src/qor/essentials/text/bidi/<name>.md` (AGENTS.md
source-doc rule); the docs may not exist yet but the line is added, and the contract docs are
written in §7.

## 6. Steps

Test-first per `codingConventions.md:81` (write the test, see RED, implement to GREEN; report
honestly when RED was not observed). Each step leaves the tree building; regenerate `cmakebuild`
after every `CMakeLists.txt` change (`techContext.md:22-24`) and build one target per command.

1. **Module skeleton.** Create `bidi/` with `qor_bidi.cpp`, `CMakeLists.txt` (§4.1),
   `purpose.md`. Add `add_subdirectory(bidi)` to `text/CMakeLists.txt`; add `qor_bidi` to
   `QORTest`'s link lists (`test/CMakeLists.txt:112` Linux, `:123` Windows). Build `qor_bidi`
   (empty) and `QORTest` (links). Tree green.

2. **Vocabulary + UCD adapter + ordinal pin (test-first).** `definitions.h` (§4.3); resolver
   adapter (`static qor::unicode::UCDFunctions UCD;` + the ordinal→`bidi_class_t` map). First
   test `test/text/test_bidi.cpp`: `bidiClassOrdinalMappingPinsUcdNames` walks ordinals 0..22 and
   asserts each against `property_value_name(BIDI_CLASS, i)` — RED (no map yet), then GREEN.
   Register the test in the `test/CMakeLists.txt` source list (`:89-93` area). Build.

3. **Paragraph level (P1-P3).** `ParagraphLevel` with auto-detection + explicit override;
   isolate-skip per P2's note. Tests: RTL text → level 1, LTR → 0, first strong inside an
   isolate is skipped, explicit override wins. Build.

4. **Explicit levels (X1-X10).** The level stack, directional-override status (BD6), embedding
   initiators (BD10) and isolates (BD8), matching PDI/PDF (BD9/BD11), max_depth 125
   (X5a-X5c). Tests: LRE/RLE/LRO/RLO nesting + PDF pop; LRI/RLI/FSI/PDI; depth limit clamps at
   125; unmatched PDF/PDI leave levels unchanged (no crash). Build.

5. **Weak/neutral/isolate resolution (W1-W7, N0-N2, I1-I2).** NSM inheritance, EN/AN/ET
   coercion, the standard digit rules (§4.4), N0 bracket pairing via `mirroring()` (§4.8), N1/N2
   neutral resolution, I1/I2 implicit levels. Tests: digit cases (the divergence cases), N1
   neutrals between strong types, bracket pairing ("a ( b ) c" pairs, "a ) b ( c" does not).
   Build.

6. **Reordering + mirroring (L1-L4, tr9 §7).** Level-run reordering → `VisualOrder`; codepoint
   mirroring in RTL. Tests: visual order matches hand-computed tr9 examples (e.g. the BD7
   "car is THE CAR in arabic" level example); mirrored codepoints flip under RTL. Build.

7. **Export surface + verify (§8).** `api.h` class (§4.6) wrapping the engine; re-point the
   tests at the exported surface. Full build; `QORTest` green; goldens byte-identical; no DLL
   symbol collisions.

8. **Documentation (§7).**

## 7. Documentation

- New contract docs `docs/src/qor/essentials/text/bidi/`: `qor_bidi.md`, `api.md`,
  `definitions.md`, `resolver.md`. State the D-2/Q-6 topology, the §4.2 data access, the §4.7
  divergence relationship and the §4.8 bracket-pairing deviation.
- `src/qor/essentials/text/bidi/purpose.md` — folder purpose: UAX #9 resolution module above
  `qor_unicode`, beside (not below) `qor_textsegment`.
- `text/status.md` — add a `bidi` line (new module, 22 Dec 2026, qor_text_plan_4 D-2).
- `shaping/qor_textshaping.h:1568-1580` — the "Explicit direction control characters are not
  supported" block stays true for shaping; add a pointer note that UAX #9 resolution now lives in
  `qor_bidi` (documentation only; the block is KBTS doc, not a declaration).
- `segment/break_engine.cpp:1115-1121` — **not touched**: the divergence comment is an accurate
  record of the legacy behaviour. The relationship is recorded in `resolver.md`, not by editing
  the break engine (golden-critical file).
- memory-bank (at implementation time): `systemPatterns.md` topology note for `qor_bidi`;
  `now.md` session plan.

Per the comment conventions, read each doc before editing and update it in the same change; a doc
that contradicts the code is worse than none.

## 8. Verification

- Full build green: `qor_bidi`, `QORTest`, `qor_textshaping`, `qor_textsegment`, `qor_text`,
  `qor_codec`, `qor_unicode`, the drift driver and the four analysis executables. Regenerate
  `cmakebuild` after the `CMakeLists.txt` changes.
- `QORTest` green from its own build directory: `[OK](n/n)`, exit 0 (tests address `test/data` by
  relative path — `techContext.md:26`).
- **Golden oracle byte-identical:** `test_shape_goldens` matches `test/data/goldens`
  byte-for-byte. The change is additive — shaping/segment are untouched — so any diff is a bug,
  not a re-baseline.
- Ordinal pin: every BIDI_CLASS ordinal 0..22 matches `property_value_name`.
- No DLL symbol collisions: `qor_bidi` defines no `TS_*`/KBTS symbols; confirm no duplicate
  definitions across the DLLs (the new namespace and absence of the TS_ prefix guarantee this).
- Acyclicity: confirm `qor_bidi` links nothing back into `qor_textsegment`/`qor_textshaping`/
  `qor_text`, and nothing links `qor_bidi` except `QORTest`.
- Spot-check tr9-52 examples: the BD7 paragraph-level example and the §2 control-character
  behaviour.

## 9. Risks and notes

- **Net-new, not a move.** The inverse of items 1-3: no code relocates, no vocabulary is
  re-typed, nothing downstream changes. Fully reversible (Q-6) — deleting `bidi/` and its two
  CMake lines leaves the tree exactly as before.
- **The break engine is untouched and load-bearing.** Its 2-slot resolution, bracket pairing and
  digit divergence stay as the legacy breaking behaviour; the goldens depend on them. Do not
  "clean up" the break engine as part of this item.
- **The ordinal mapping is the fragile seam.** `ucd_bc_names` ordering is generated; the
  pinning test is the guard. If a regenerated UCD reorders it, the test fails loudly — fix the
  map, do not relax the test.
- **Bracket pairing is mirror-based v1.** The BD16 gap (no Bidi_Paired_Bracket, no
  U+3008/3009 / U+2329/232A canonical equivalence) is recorded in `resolver.md`; strict
  conformance is a qor_unicode extension, deliberately deferred.
- **No TS_ prefix, no zlib attribution.** `qor_bidi` is original code (KBTS has no UAX #9 to
  port); QOR license header only. Do not copy KBTS-style code or the Jimmy Lefevre zlib block.
- **Paragraph level ≠ `TS_direction`.** qor_bidi's level vocabulary (0/1, even=L/odd=R) is not
  segment's `TS_direction` (DONT_KNOW/LTR/RTL). A future bridge maps between them; do not
  conflate or re-export.
- **Do not touch `qor::unicode::script` / `scripts.h`.** Bidi resolution needs no script; the two
  script vocabularies stay coexisting per Q-1 (consolidation deferred).
- **Export marker.** `qor_pp_module_interface(QOR_BIDI)`, not the `_gcc` variant
  (`systemPatterns.md:63`).
- **Ordering and parallelism.** Lands after the carve (item 3, done). It blocks none of §7
  items 5-8 — the Group A String-level features consume `qor_textsegment`, not `qor_bidi`, and
  A1/A3/A4 may land in parallel (§7 item 5).
- **No production wiring yet.** The only consumer today is `QORTest`. Wiring `qor_text` (a
  String-level bidi API) or UI rendering code is a follow-up decision, not part of this item —
  the topology keeps `qor_text` off `qor_bidi`.