# Implementation plan — Grapheme-aware iteration (A5) in `qor_text`

Source: `docs/qor_text_opportunities.md` §7 item 8 (line 275) and §3 line 87 (the A5 row).
Item 8's **A6 and A7 are delivered** (`qor_text_plan_8a`, 23 Dec 2026); **A5 is the remaining
part of item 8**, and landing it completes item 8. This plan covers **A5 only**.

The A5 row (§3, line 87):

- **Gap:** Grapheme-aware iteration / cursor movement.
- **What exists:** the GCB segmenter (UAX #29 grapheme clustering, in `qor_textsegment`);
  `UTF8Iterator` is codepoint-aware only (`iterators/utf8iterator.h:90-100`).
- **What's missing:** no grapheme iterator in `qor_text`.
- **Blocker:** `qor_textsegment`. *"Fix iterator `distance` first — it returns code-unit
  distance while `advance` is codepoint-aware (`utf8iterator.h:80-87`)."*

Date: 23 Dec 2026.

Predecessors: §7 items 1-8 delivered — `qor_codec` (`bed4ade0`), script vocabulary
(`b9071464`), the `qor_textsegment` carve (`5426ce08`, `qor_text_plan_3.md`), `qor_bidi`
(`ea424dec`), A1+A3+A4 (`f42548bb`, `qor_text_plan_5.md`), A14 sentence segmentation
(`bb2466bb`, `qor_text_plan_6.md`), A2 titlecase (`de516fd3`, `qor_text_plan_7.md`), and
A6+A7 (`qor_text_plan_8a`, 23 Dec 2026). A5 consumes the GCB machine from the carve through
the already-exported `qor::textsegment::ShapeBreaking`; it adds no new segmentation surface and
changes no topology — `qor_text` already links `qor_textsegment` (`text/CMakeLists.txt:33`).

Successor: item 8 is complete once A5 lands. The remaining §7 work is item 9 (**B4**, conformance
data) and item 10 (**D**, hygiene); item 11 (**B1/B2/B3/B5/B6/B7**) stays resource-gated. A5's
CJK/emoji behaviour is the engine's, recorded not fixed — the dictionary work is **B1**, out of
scope here.

Line references are the **current** tree (post item 8). Re-locate every symbol by name during
implementation; the ranges are orientation, not gospel.

**Delivery record (23 Dec 2026).** Decisions accepted as recommended: **A5-D1** (vector
`Graphemes()` + exported `GraphemeBreakPositions` driver, not a smart-iterator), **A5-D2**
(leave `AdvanceUTF8ly`/`AdvanceUTF16ly` `distance` untouched — deliberate and load-bearing per
D165), **A5-D3** (cursor movement deferred). The §6 probe settled the GRAPHEME convention: it
tiles `[0, N)` **like the WORD flag** (sot at 0, eot at N), so the driver mirrors
`WordBreakPositions`, not `LineBreakPositions` — no prepended 0. One plan expectation was
corrected by the probe: **CR + LF is one grapheme cluster** (UAX #29 GB2 `CR × LF`), not two
standalone — `Graphemes("a\r\nb")` is `{"a","\r\n","b"}` (§7 updated accordingly). Clusters
glue as expected: combining marks, ZWJ sequences, RI pairs, skin-tone modifiers and Hangul
L+V+T Jamo each form one cluster; CJK is per-codepoint (correct, script-independent).
Implemented and verified: four new `test_utf8string.cpp` cases green, full suite
`[OK](1054/1054)`, exit 0.

---

## 1. The challenge — why A5 is not a copy of A6/A7

A6 and A7 were vector-returning string methods (`Words()`, `BreakLines()`) over a positional
break machine. A5 is framed as a **grapheme iterator** with a **prerequisite** ("fix iterator
`distance` first"). Both halves of that framing collide with how this repo actually works, and
resolving them is the substance of this round. Two tensions:

### T1 — the iterator framework is stateless; GCB is stateful

The smart iterator (`src/qor/essentials/iterators/iterator.h`) is
`Iterator<containerT, AdvanceDistanceFunctorT, BeginEndFunctorT>`. Movement is driven by a
**stateless** advance functor — a static `advance(iter, steps, begin, end, distFromBegin,
distToEnd)` that moves the *raw container iterator* (`iterator.h:254-260`). `AdvanceUTF8ly`
steps by code points using only the lead-byte table (`utf8iterator.h:13-77`); it carries no
per-position state.

Grapheme clustering is the opposite: a **stateful** machine. `break_engine.cpp:1344-1375` runs
`TS_GraphemeBreakTransition[GraphemeBreakClass][State->GraphemeBreakState]` (`segment/
classification.h:99`), where the state depends on the run so far (Extend, ZWJ, RI pairs, Hangul
LV/LVT, Indic linkers). A stateless functor cannot carry that state across steps. Stepping one
grapheme forward would have to re-derive the GCB state from the start of the buffer — **O(n) per
step, O(n²) over the string** — or duplicate the engine inside the functor, or pull
`qor_textsegment` types into the iterator header. None of those fit the framework's shape.

**Consequence:** a *true* grapheme iterator on the existing smart-iterator framework is awkward
at best. The clean, consistent path is a **vector-returning segmentation method** — the exact
pattern A6/A7 just landed — plus an exported boundary driver. That delivers "grapheme-aware
iteration" (range-for over grapheme clusters) without iterator-framework surgery. A standalone
grapheme *view* type (not the smart `Iterator`) is the only way to get a literal iterator
cleanly, and it is a new public seam — see decision A5-D1.

### T2 — the "fix distance first" prerequisite contradicts load-bearing, documented behaviour

The row says to fix `UTF8Iterator::distance` because it "returns code-unit distance while
`advance` is codepoint-aware." But that behaviour is **deliberate and relied upon**:

- `docs/src/qor/essentials/text/iterators/utf8iterator.md:24-31` documents it explicitly:
  "`distance` returns the pointer (byte) distance between iterators, **not** a code-point count —
  deliberately ... Consumers use subtraction for storage sizing (the UTF8String iterator-range
  constructor uses it as a unit count), never as a character count."
- `docs/agent/decisions/D165.md:38-42` depends on it: at the `operator[]` sites, "`Iterator::
  operator-` (iterator.h:150) binds and delegates to `AdvanceUTF8ly::distance`/`AdvanceUTF16ly::
  distance`, **which return plain pointer distance**. Remaining storage units is what `Decode`
  wants." D165's fix (the re-enabled Korean `Right(3)` and the UTF-16 surrogate-pair fixtures)
  is only correct *because* subtraction yields units.

So "fixing" `distance` to return a codepoint/grapheme count would **break D165 and the
iterator-range constructor** — it is a behaviour change with callers, not a clean prerequisite.
The reconciliation:

- The existing `AdvanceUTF8ly`/`AdvanceUTF16ly` `distance` stays **as-is** (documented,
  load-bearing). The "inconsistency" is a documented gotcha, not a bug: subtraction is for
  storage sizing, and the docs warn against using it as a character count.
- For the recommended vector-method deliverable (A5-D1 option a), **the iterators are never
  touched**, so the distance question is moot — the driver works on decoded codepoints, not on
  smart iterators.
- Only if a *true* grapheme iterator is chosen (A5-D1 option b) does distance become a live
  question, and then it is a **separate decision** with its own call-site audit and a
  decision-record — not a precondition smuggled in as "fix first."

This is the "interesting challenge": the row's prerequisite is a mischaracterisation of a
deliberate, tested behaviour, and the row's "iterator" framing collides with a stateless
framework. The plan resolves both by recommending the segmentation-driver path and recording the
distance reconciliation.

---

## 2. Goal

Expose grapheme-aware iteration on `AbstractString`, mirroring the A6/A7 pattern:

- **A5 `Graphemes()`** — the UAX #29 grapheme clusters of the string, via the repo's GCB machine
  (`qor_textsegment`). Each returned `ImplT` is one visual unit: a base codepoint plus any
  combining marks, ZWJ-joined sequences, regional-indicator pairs, Hangul Jamo runs, or
  skin-tone-modifier sequences it governs.

Additive: no value-space change, no module move, no topology change, no existing signature gains
a parameter. Every existing call site compiles unchanged. The segmentation machinery is shared
(§3); `Graphemes()` differs from `Words()` only in which break flag it reads and that it does
**no** token filtering (grapheme clusters are the raw visual units — §4).

Cursor movement (the row's second phrase) is noted as a follow-up, not core: the shaping header
already frames graphemes as the caret unit (`shaping/qor_textshaping.h:1307-1308`, "go to the
next grapheme boundary instead of ... the next codepoint"), but a caret/index API on
`AbstractString` is a separate surface and is not delivered here.

## 3. Shared machinery — one exported driver in `qor_text`

`Graphemes()` reduces to the same primitive A6/A7 used: decode to codepoints, run
`ShapeBreaking::BreakEntireStringUtf32` (`segment/interface/shape_breaking.h:34`), collect the
positions carrying `QOR_PP_TS_BREAK_FLAG_GRAPHEME` (`segment/definitions.h:56`), and slice the
codepoint sequence into `ImplT` segments.

**The driver lives in `qor_text`, exported, not header-inline** — the link-closure rule A2, D-5
and A6/A7 established (`segmentation.md:134-146`, `systemPatterns.md` item 10): `qor_error` links
`qor_text` but **not** `qor_textsegment`, and that link is not propagated to consumers. An inline
helper in `abstractstring.h` calling `ShapeBreaking` directly would force every consumer calling
`Graphemes()` to link `qor_textsegment` — an LNK2019 trap. Routing through an exported `qor_text`
function keeps the requirement at `qor_text.lib`, which every consumer already links;
`qor_text.dll` itself links `qor_textsegment`, so the driver's calls resolve.

**No new TU.** `GraphemeBreakPositions` is added to the **existing** `segmentation.h`/
`segmentation.cpp` (already in `text/CMakeLists.txt:17`), so there is **no `cmakebuild`
regeneration and no LNK2019 risk** — a simplification over 8a, which added `segmentation.cpp` as
a new TU.

Declaration added to `segmentation.h`, beside `WordBreakPositions`/`LineBreakPositions`:

```cpp
//UAX #29 grapheme-boundary positions over a whole codepoint sequence. Position p is
//the junction before codepoint p; p = N is end-of-text. The bounds tile [0, N).
//Contract: segmentation.md.
qor_pp_module_interface(QOR_TEXT) void GraphemeBreakPositions(
    std::vector<int>& out,
    const std::vector<uint32_t>& in);
```

`segmentation.cpp` already includes `segment/interface/shape_breaking.h`; the driver mirrors
`WordBreakPositions` exactly:

1. Empty `in` → `out.clear(); return;`.
2. Reserve `in.size() + 2` flags, call `BreakEntireStringUtf32` with
   `QOR_PP_TS_DIRECTION_DONT_KNOW`, `QOR_PP_TS_JAPANESE_LINE_BREAK_STYLE_NORMAL`,
   `QOR_PP_TS_BREAK_CONFIG_FLAG_NONE`, `Breaks`/`BreakCount` null, and the flag array; then
   collect positions `p` where `flags[p] & QOR_PP_TS_BREAK_FLAG_GRAPHEME`. Ascending iteration
   yields the bounds sorted and unique by construction.
3. **Tiling is an empirical unknown for GRAPHEME — settle it by probe (§6), do not pre-commit.**
   WORD emits sot at 0 and eot at N (tiles `[0, N)`); LINE emits **no** sot at 0, so
   `LineBreakPositions` prepends 0 (`segmentation.cpp:103-114`). The GRAPHEME section
   (`break_engine.cpp:1344-1375`) emits at `EndOfText` and at GCB state transitions
   (`QOR_PP_TS_BREAK`/`QOR_PP_TS_BREAK2`, `break_engine.cpp:455-456`), and the flush path
   (`:1533-1538`) shifts positions — whether sot/eot tile `[0, N)` for GRAPHEME is **not**
   established in-tree. The probe records it; the driver then prepends/appends defensively the
   same way `LineBreakPositions` does if 0/N are missing.
4. `out.assign(positions)` — replacement contract, matching `NormalizeCodePoints`.

Cost: one segmentation pass per call. No caching. Acceptable for a string-level API.

## 4. A5 — `Graphemes()`: the crux is cluster fidelity, not the engine

UAX #29 grapheme segmentation produces **visual units**, and a unit may span several codepoints.
Unlike `Words()` (which filters to letter/digit-bearing tokens, decision A6-D1), `Graphemes()`
does **no filtering**: every grapheme cluster is returned, including whitespace, punctuation and
control runs, because a grapheme is a visual unit, not a "word". This is the faithful GCB
segmentation and the direct analog of `BreakLines()` (which also returns every segment).

Cluster shapes the engine must reproduce (recorded by probe, not pre-committed):

- **Combining marks** glue to the base: `"e" + U+0301` → one cluster `é` (decomposed form).
- **ZWJ sequences** glue: an emoji ZWJ joiner keeps the joined glyphs in one cluster.
- **Regional indicators** pair: two RI codepoints form one flag cluster.
- **Hangul Jamo** runs glue: an LV/T (LVT) sequence is one cluster; pre-composed syllables are
  one cluster each.
- **Skin-tone modifiers** glue to a preceding pictographic base.
- **CR and LF** are each their own cluster (GCB treats them as standalone).
- **Prepend / Indic** runs glue per the engine's Indic-linker states
  (`QOR_PP_TS_GRAPHEME_BREAK_STATE_IndicLinker*`, `classification.h:72-79`).

String surface, beside `Words()`/`BreakLines()` (`abstractstring.h:625-676`); CRTP inheritance
covers all specialisations (UTF8/UTF16/UCS2/UCS4) from one implementation:

```cpp
std::vector<ImplT> Graphemes() const
{
    const std::vector<uint32_t> codePoints = DecodedCodePoints();
    std::vector<int> bounds;
    qor::GraphemeBreakPositions(bounds, codePoints);
    std::vector<ImplT> graphemes;
    AbstractCharacterCodec< CharT >* Codec = GetCodec();
    for(size_t k = 0; k + 1 < bounds.size(); ++k)
    {
        BufferT field;
        for(int i = bounds[k]; i < bounds[k + 1]; ++i)
        {
            EncodeIntoOutput(field, Codec, CodePoint(codePoints[i]));
        }
        graphemes.push_back(ImplT(field));
    }
    return graphemes;
}
```

Add `#include "src/qor/essentials/text/segmentation.h"` (already present from A6/A7). Defensive
tiling: if 0 or N is missing from `bounds` (cannot happen once the probe confirms the convention;
guard anyway), fall back to the single cluster `[0, N)`. No token filtering.

**CJK/emoji note:** grapheme clustering is script-independent — it does **not** carry A6's CJK
word-dictionary limitation. CJK ideographs are each their own grapheme (correct), and emoji/ZWJ
clusters are reproduced by the GCB machine. The honest-limitation stance applies to any
conformance gap the probe reveals, not to a dictionary gap.

## 5. Decisions to confirm before implementing

- **A5-D1 — what surface to deliver.**
  - **(a) Recommended:** `Graphemes()` vector method + exported `GraphemeBreakPositions` driver,
    mirroring A6/A7. Delivers "grapheme-aware iteration" via range-for; no iterator-framework
    surgery; no new TU; consistent with the just-landed pattern.
  - **(b) Literal "iterator":** a true grapheme iterator class. Costs per §1/T1: the stateless
    advance functor cannot carry GCB state, so it is O(n²) or duplicates the engine or pulls
    `qor_textsegment` into the iterator header; or a standalone grapheme *view* type, which is a
    new public seam. Not recommended this round.
  - **(c) Both:** (a) now, (b) as a follow-up if a literal iterator is still wanted.
  Recommended: **(a)**. Confirm before implementing.
- **A5-D2 — the distance prerequisite.** Do **not** change `AdvanceUTF8ly`/`AdvanceUTF16ly`
  `distance` (deliberate and load-bearing per D165 and `utf8iterator.md:24-31`). For option (a)
  the iterators are untouched, so this is moot. If option (b) is chosen, its distance semantics
  are a separate decision needing a call-site audit and a decision-record — not a precondition.
  Recommended: leave the iterators' `distance` alone; record the reconciliation in the plan and
  in `utf8iterator.md` if the owner wants the gotcha sharpened.
- **A5-D3 (optional) — cursor movement.** Ship a grapheme-aware caret/index helper now vs. later.
  Recommended: later (it is a separate surface; the row's core is iteration).

## 6. Probes (before writing the driver)

A2 probed WORD, 8a re-probed LINE; this round probes **GRAPHEME**, since its emission is
unobserved in-tree. A scratch app (or temporary test) under `tmp/` (git-ignored, deleted once
verified — `techContext.md:34-36`) runs each string through `BreakEntireStringUtf32` and prints
the GRAPHEME-flagged positions:

- `"e\u0301"` (e + combining acute) — expect one cluster; record whether the break lands at 0/2.
- `"a\u0301b"` — two clusters.
- A ZWJ emoji family sequence — one cluster; record the position set.
- Two regional indicators (a flag) — one cluster.
- `"한"` (pre-composed syllable) and an LV+T Jamo run — one cluster each.
- `"a\r\nb"` — CR and LF as standalone clusters.
- A skin-tone-modifier sequence — base + modifier as one cluster.
- `"日本語"` — per-codepoint clusters (correct, not a dictionary gap).
- `""` — empty.

Record, for the GRAPHEME flag: the **position convention** (junction before codepoint *p*?) and
the **sot/eot tiling** (does it emit sot at 0 and eot at N like WORD, or neither/one like LINE?).
Everything the driver's tiling branch depends on is settled here. If a probe shows boundaries
diverging from UAX #29 GCB on Latin text, that is an engine conformance gap — report and defer, do
not fix inside this item (the engine was delivered and tested under items 3/6).

## 7. Tests (`test_utf8string.cpp`, no new files)

No GraphemeBreak conformance file is in-tree (only `SentenceBreakTest-18.0.0.txt`, `test/data`),
and A2/8a set the precedent of hand-written cases for a String-level surface with no oracle.
`test/CMakeLists.txt` is unchanged (`test_utf8string.cpp` already listed; `QORTest` already links
`qor_textsegment`). Cases in the style of the existing segmentation tests
(`test_utf8string.cpp:447-557`):

**`Graphemes()`**

| Input | Expected | Why it is in the table |
|---|---|---|
| `"e\u0301"` | one cluster `é` | combining mark glues to the base |
| `"a\u0301b"` | two clusters | mark stays with its base; `b` separate |
| ZWJ emoji family | one cluster | ZWJ joiner keeps the sequence united (confirm via §6) |
| two regional indicators | one cluster | RI pair forms a flag (confirm via §6) |
| `"한"` + an LV+T Jamo run | one cluster each | Hangul Jamo gluing (confirm via §6) |
| `"a\r\nb"` | `{"a","\r\n","b"}` (3 clusters) | **CR+LF is one cluster** (GB2 `CR × LF`) — the probe corrected the earlier "each standalone" guess |
| skin-tone modifier sequence | one cluster | modifier glues to the pictographic base |
| `"日本語"` | three per-codepoint clusters | **correct** — graphemes are script-independent (contrast A6's CJK caveat) |
| `""` | `{}` | empty |

Plus one cross-class check: `UTF16String(u"e\u0301").Graphemes()` equals the UTF8 result (codec
round-trip through the shared CRTP implementation), mirroring A6/A7's cross-codec check
(`test_utf8string.cpp:559-569`).

Expectations marked "confirm via §6" are **not** pre-committed: record what the probe shows and
encode that, with a comment noting the engine's behaviour.

## 8. Steps

1. **Probe** (§6): scratch app printing GRAPHEME positions + the cluster set for the §6 strings;
   record the position convention, the sot/eot tiling, and the cluster behaviour; delete the
   scratch.
2. **Driver**: add `GraphemeBreakPositions` to `segmentation.h`/`segmentation.cpp` (existing TU —
   **no** `cmakebuild` regeneration).
3. **Surface**: `Graphemes()` + include in `abstractstring.h`; build the string specialisations.
4. **Tests**: the §7 table in `test_utf8string.cpp`; run the `QORTest` target from its own build
   directory (`techContext.md:26-28`).
5. **Docs + status**: §9.
6. Full build + full test run; confirm the existing segmentation tests
   (`test_shape_breaking.cpp`, `test_sentence_conformance.cpp`) and case-mapping tests stay green —
   the change is additive.

Step 3 depends on the probe's recorded tiling convention; otherwise the steps are sequential.

## 9. Documentation

- `docs/src/qor/essentials/text/segmentation.md`: add the `GraphemeBreakPositions` contract —
  the GRAPHEME mask, the position convention and **sot/eot tiling observed by the probe** (the
  driver's prepend/append branch), the cluster-fidelity behaviour table, and the note that
  graphemes are script-independent (no A6-style dictionary caveat). Mirror the WORD/LINE sections'
  shape.
- `docs/src/qor/essentials/text/abstractstring.md`: a `Graphemes()` entry beside the `Words()`/
  `BreakLines()` entries (`abstractstring.md:121-141`), noting the cluster shapes and that no
  filtering is applied.
- `docs/src/qor/essentials/text/iterators/utf8iterator.md` (and the UTF16 mirror): optionally
  sharpen the Distance section to state explicitly that subtraction is **never** a character or
  grapheme count, and that a grapheme surface is delivered through `Graphemes()`, not through the
  iterators — this records the §1/T2 reconciliation so the "fix distance first" reading does not
  recur.
- `src/qor/essentials/text/status.md`: note the A5 addition beside the A6/A7 line (`status.md:12`).
- `docs/qor_text_opportunities.md`: mark §7 item 8's **A5 delivered** and item 8 complete; note the
  remaining §7 items (B4, D hygiene).

Source files touched carry their `// doc:` lines already (`abstractstring.h`, `segmentation.h`,
`segmentation.cpp`, the iterator headers).

## 10. Verification

- Build all targets; existing segmentation and case-mapping tests stay green — the change is
  additive, and no new TU means no link-closure surprise.
- New tests green (§7).
- Hand spot-checks: `Graphemes("e\u0301")` → one cluster; `Graphemes("a\r\nb")` → CR and LF
  standalone; `Graphemes("日本語")` → three per-codepoint clusters.
- Emoji/ZWJ sanity: a ZWJ family sequence and an RI flag each come back as one cluster — that is
  the cluster-fidelity statement; any divergence is an engine conformance gap to report, not fix.

## 11. Risks and notes

- **Two empirical unknowns**, both settled by the §6 probe before the driver is written: the
  GRAPHEME position convention and the sot/eot tiling. Everything else is archaeology-confirmed.
- **A5-D1 and A5-D2 are the design decisions**; confirm before implementing. The recommendations
  (vector method; leave `distance` alone) are grounded in §1's framework analysis and the
  D165/`utf8iterator.md` record, but they are policy choices the owner may want to weigh — the row
  literally says "iterator", so the owner may still want option (b) despite its costs.
- **The "fix distance first" prerequisite is a mischaracterisation**, not a to-do: `distance`
  returning pointer-distance is deliberate, documented (`utf8iterator.md:24-31`) and load-bearing
  (D165). Changing it would break the `operator[]` storage-sizing fix and the iterator-range
  constructor. Recorded here so the reconciliation is explicit.
- **Engine gaps are out of scope**: if a probe shows divergence from UAX #29 GCB, report and defer.
  The driver consumes the engine as shipped.
- **No new TU**: `GraphemeBreakPositions` extends the existing `segmentation.cpp`, so there is no
  `cmakebuild` regeneration and no LNK2019 risk — unlike 8a.
- **Performance**: one segmentation pass per call; no caching introduced. Acceptable for a
  string-level API.
- **Cursor movement** (the row's second phrase) is deferred to a follow-up (A5-D3); the row's core
  is grapheme iteration, delivered by `Graphemes()`.
- The opportunities doc's A5 blocker (`qor_textsegment`) is satisfied by the carve (`5426ce08`) —
  no new segmentation surface is added here.