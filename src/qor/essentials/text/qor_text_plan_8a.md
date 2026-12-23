# Implementation plan — Word segmentation (A6) and line breaking (A7) in `qor_text`

Source: `docs/qor_text_opportunities.md` §7 item 8 (line 275): *"A5 / A6 / A7 — grapheme
iterator, `Words()`, `BreakLines()`. A6 must document the CJK limitation until B1 lands."* Item 8
is too large for one round, so this plan covers **A6 and A7 only**; **A5 (the grapheme
iterator) is deferred** to a successor round (it carries its own prerequisite — fixing
`UTF8Iterator::distance`, §3 line 87 — and is untouched here).

The two rows (§3):

- **A6** (line 88): *"Word segmentation at String level | WB segmenter; `Tokenize`/`Split` are
  delimiter-only (`abstractstring.h:502/598`) | No `Words()` spanning UAX #29 | `qor_textsegment`.
  Caveat: wrong for CJK without B1 — document the limitation."*
- **A7** (line 89): *"Line breaking at String level | UAX #14 + kinsoku in shaping; `Lines()`
  (`:548`) is newline-only | No width-aware breaking | `qor_textsegment`."*

Date: 23 Dec 2026.
Predecessors: §7 items 1-7 delivered — `qor_codec` (`bed4ade0`), script vocabulary
(`b9071464`), the `qor_textsegment` carve (`5426ce08`, `qor_text_plan_3.md`), `qor_bidi`
(`ea424dec`), A1+A3+A4 (`f42548bb`, `qor_text_plan_5.md`), A14 sentence segmentation
(`bb2466bb`, `qor_text_plan_6.md`), A2 titlecase (`qor_text_plan_7.md`, 22 Dec 2026). A6 and A7
consume the WB and UAX #14 machines from the carve (item 3) through the already-exported
`qor::textsegment::ShapeBreaking`; they add no new segmentation surface and change no topology —
`qor_text` already links `qor_textsegment` and `qor_unicode` (`text/CMakeLists.txt:32`).
Successor: §7 item 8's **A5** (grapheme iterator) remains; **B1** (CJK word dictionaries) stays a
separate resource-gated follow-up — A6's CJK caveat applies to `Words()`, not here.

Line references are the **current** tree (post item 7). Re-locate every symbol by name during
implementation; the ranges are orientation, not gospel.

---

## 1. Goal

Expose two String-level segmentation methods on `AbstractString`, both returning
`std::vector<ImplT>` like the existing `Split`/`Lines`/`Tokenize`:

- **A6 `Words()`** — the UAX #29 word tokens of the string, via the repo's WB machine
  (`qor_textsegment`). Delimiter-only `Tokenize`/`Split` stay unchanged; `Words()` spans UAX #29.
- **A7 `BreakLines()`** — the UAX #14 line-break segments of the string (soft + hard break
  opportunities, kinsoku-aware), via the same machine. The newline-only `Lines()` stays unchanged;
  `BreakLines()` is the UAX #14-aware segmentation.

Both are **additive**: no value-space change, no module move, no topology change, no existing
signature gains a parameter. Every existing call site compiles unchanged. The segmentation
machinery is shared (§2); the two methods differ only in which break flag they read and whether
they filter the resulting tokens (§3, §4).

## 2. Shared machinery — one exported driver in `qor_text`

Both features reduce to the same primitive: decode to codepoints, run
`ShapeBreaking::BreakEntireStringUtf32` (`segment/interface/shape_breaking.h:34`), collect the
positions carrying the wanted flag, and slice the codepoint sequence into `ImplT` segments.

**The driver lives in `qor_text`, exported, not header-inline** — the link-closure rule A2 and
D-5 established (`titlecase.md:108-121`, `systemPatterns.md` item 10): `qor_error` links
`qor_text` but **not** `qor_textsegment`, and that link is not propagated to consumers. An inline
helper in `abstractstring.h` that called `ShapeBreaking` directly would force every consumer
calling `Words()`/`BreakLines()` to link `qor_textsegment` — an LNK2019 trap. Routing through an
exported `qor_text` function keeps the requirement at `qor_text.lib`, which every consumer already
links; `qor_text.dll` itself links `qor_textsegment`, so the driver's calls resolve.

New files at the top level of `essentials/text`, mirroring `normalize.h`/`titlecase.h`:

```cpp
// segmentation.h
// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/segmentation.md

#ifndef QOR_PP_H_TEXT_SEGMENTATION
#define QOR_PP_H_TEXT_SEGMENTATION

#include "src/configuration/configuration.h"
#include <vector>

namespace qor{

    //UAX #29 word-boundary positions over a whole codepoint sequence. Position p is
    //the junction before codepoint p; p = N is end-of-text. Contract: segmentation.md.
    qor_pp_module_interface(QOR_TEXT) void WordBreakPositions(
        std::vector<int>& out,
        const std::vector<uint32_t>& in);

    //UAX #14 line-break positions (soft + hard) over a whole codepoint sequence,
    //same position convention. Kinsoku style defaults to NORMAL.
    qor_pp_module_interface(QOR_TEXT) void LineBreakPositions(
        std::vector<int>& out,
        const std::vector<uint32_t>& in);

    //True when the codepoint range [start, end) contains at least one letter or
    //digit - a "word" token in the ordinary sense. Drops space-, punctuation-
    //and symbol-only runs so Words() yields words, not UAX #29's raw segments.
    qor_pp_module_interface(QOR_TEXT) bool IsWordToken(
        const std::vector<uint32_t>& in,
        int start,
        int end);

}//qor

#endif//QOR_PP_H_TEXT_SEGMENTATION
```

`segmentation.cpp` includes `segment/interface/shape_breaking.h` and, for `IsWordToken`,
`unicode/ucdfunctions.h` + `unicode/unicodeproperty.h`. Each driver:

1. Empty `in` → `out.clear(); return;` (the engine emits nothing for empty input).
2. Reserve `in.size() + 2` flags, call `BreakEntireStringUtf32` with
   `QOR_PP_TS_DIRECTION_DONT_KNOW`, `QOR_PP_TS_JAPANESE_LINE_BREAK_STYLE_NORMAL`,
   `QOR_PP_TS_BREAK_CONFIG_FLAG_NONE`, `Breaks`/`BreakCount` null, and the flag array; then
   collect positions `p` where `flags[p] & mask` (`mask` = `QOR_PP_TS_BREAK_FLAG_WORD` for
   `WordBreakPositions`, `QOR_PP_TS_BREAK_FLAG_LINE` for `LineBreakPositions`). Ascending
   iteration over the position-indexed array yields the bounds sorted and unique by
   construction (`definitions.h:48-79`; the engine memsets `BreakFlags` and merges duplicate
   emissions itself, `break_entry.cpp`).
3. `out.assign(positions)` — replacement contract, matching `NormalizeCodePoints`.

`IsWordToken` scans `[start, end)` and returns true on the first codepoint whose
`unicode_property_t::GENERAL_CATEGORY` is a letter (L\*) or a decimal digit (Nd); the property
lookup is the same idiom the case drivers use (`fullcase.cpp:75`, `unicodeproperty.h:34`).

**Position convention** (carried over from A2, confirmed by its probe — `titlecase.md:78-106`):
position *p* is the junction **before** codepoint *p*; *p* = N is end-of-text. The sot/eot
emissions tile `[0, N)`, so token *k* is `[bounds[k], bounds[k+1])`. The drivers read the final
flag array after the call returns, so the engine's emission lag is irrelevant. §6 re-probes this
for the LINE flag before `BreakLines()` is written, since A2 only probed WORD.

Cost: one segmentation pass per call (plus a per-token category scan for `Words()`). No caching.
Acceptable for a string-level API.

## 3. A6 — `Words()`: the crux is token semantics, not the engine

UAX #29 word segmentation does **not** produce "words" in the ordinary sense — it produces the
segments between word boundaries, and those segments include whitespace and punctuation runs.
A2's probe already recorded this (`titlecase.md:90-104`):

| Input | N | WORD positions | Raw UAX #29 segments |
|---|---|---|---|
| `"a b"` | 3 | 0 1 2 3 | `a`, `" "`, `b` |
| `"ab cd"` | 5 | 0 2 3 5 | `ab`, `" "`, `cd` |
| `"don't"` | 5 | 0 5 | `don't` |
| `"e-mail"` | 6 | 0 1 2 6 | `e`, `-`, `mail` |

So a raw `Words()` would return `" "` as a word. **Decision A6-D1 (recommend: filter).**
`Words()` returns the **letter/digit-bearing** tokens — the segments for which `IsWordToken` is
true — dropping space-, punctuation- and symbol-only runs. That matches the method name and the
ordinary meaning of "words", and is consistent with `Tokenize` already dropping empty fields
(`abstractstring.h:601-613`). The rejected alternative — returning every raw UAX #29 segment —
is faithful to the standard but surfaces `" "` and `"-"` as words, which is not what a caller
asking for `Words()` expects. The filter is a String-surface policy, so it lives behind the
exported `IsWordToken` (§2), keeping the link requirement at `qor_text.lib`.

Consequences of the engine's behaviour, recorded not pre-committed:

- **Apostrophe joins** (`"don't"` is one token): the engine's C3 case `(ALnep, SQ, ALnep)` is an
  unbreak (`break_engine.cpp`), so `Words("don't")` → `{"don't"}`.
- **Hyphen breaks** (`"e-mail"` is two tokens): the engine breaks on both sides of the hyphen, so
  `Words("e-mail")` → `{"e", "mail"}`. This is the engine's shipped behaviour; document it, do not
  "fix" it here (scope discipline — the engine was delivered and tested under items 3/6).

**CJK caveat (must be documented, per the A6 row):** without **B1** dictionaries the WB machine
has no CJK word segmentation, so CJK ideographs come back per-codepoint (each ideograph its own
token) rather than as multi-character words. `Words()` is therefore *wrong for CJK* until B1
lands. Record this in `segmentation.md`, in `abstractstring.md`, and as the honest limitation in
the test table (§7). This is the same honest-limitation stance A2 took for CJK titlecase
(`titlecase.md:135-137`).

String surface, beside `Split`/`Lines`/`Tokenize` (`abstractstring.h:505-613`):

```cpp
std::vector<ImplT> Words() const
{
    const std::vector<uint32_t> codePoints = DecodedCodePoints();
    std::vector<int> bounds;
    qor::WordBreakPositions(bounds, codePoints);
    std::vector<ImplT> words;
    for(size_t k = 0; k + 1 < bounds.size(); ++k)
    {
        const int start = bounds[k];
        const int end = bounds[k + 1];
        if(!qor::IsWordToken(codePoints, start, end))
        {
            continue;
        }
        BufferT field;
        for(int i = start; i < end; ++i)
        {
            EncodeIntoOutput(field, GetCodec(), CodePoint(codePoints[i]));
        }
        words.push_back(ImplT(field));
    }
    return words;
}
```

Add `#include "src/qor/essentials/text/segmentation.h"`. All `AbstractString` specialisations
(UTF8/UTF16/UCS2/UCS4) inherit the method from the CRTP base — one implementation covers all
codecs. Defensive tiling: if 0 or N is missing from `bounds` (cannot happen with the current
engine; guard anyway), fall back to the single token `[0, N)`.

## 4. A7 — `BreakLines()`: the crux is segmentation vs. width-aware

The A7 row names the missing piece *"width-aware breaking"*, but the repo's machine is
**positional**: `ShapeBreaking` emits break *opportunities* (soft = may break, hard = must break,
`definitions.h:64-78`), not width-fitted lines. Fitting lines to a target width needs a width
source, and `qor_text` has no font metrics.

**Decision A7-D1 (recommend: segmentation now, width-aware deferred).** Deliver `BreakLines()` as
the UAX #14 **line-break segmentation** — the segments between break opportunities (soft + hard),
kinsoku-aware via the Japanese line-break style. This is the clean primitive, the direct analog of
`Words()`, and it closes the stated gap that `Lines()` is newline-only: `BreakLines()` breaks at
UAX #14 opportunities (including the hard line terminators `\n`, `\r`, U+2028, U+2029), not just
at newlines.

True **width-aware fitting** — greedy lines filled to a maximum width — is scoped **out** of this
round, because:

- it needs a per-codepoint width, and the only width source in-tree is the collapsed
  `eastasian_width()` (1/2 cells, `ucdfunctions.cpp:85-92`); recovering the raw
  `EAST_ASIAN_WIDTH` property is **A11**, a separate unlanded item the doc itself flags as mattering
  for A7 (line 93);
- a cell-width model is a monospace approximation with no font metrics behind it, so it is a layout
  concern rather than a string-library primitive;
- conflating segmentation with layout in one method would muddy the seam.

If width-aware fitting is wanted in this round, the feasible option is a cell-based greedy overload
`BreakLines(maxWidthCells)` using the collapsed `eastasian_width` — note it as an option, not the
recommendation, and flag that it is approximate and interacts with A11. **Confirm A7-D1 before
implementing.**

Kinsoku: `LineBreakPositions` defaults to `QOR_PP_TS_JAPANESE_LINE_BREAK_STYLE_NORMAL`. Exposing the
STRICT/LOOSE styles at the String level is a natural refinement (a `BreakLines(style)` overload,
with a `qor_text`-local enum so the public header does not pull in `qor_textsegment` types); it is
**not** in this round's scope — noted as a follow-up.

String surface, beside `Lines()` (`abstractstring.h:551-599`); `Lines()` is left unchanged:

```cpp
std::vector<ImplT> BreakLines() const
{
    const std::vector<uint32_t> codePoints = DecodedCodePoints();
    std::vector<int> bounds;
    qor::LineBreakPositions(bounds, codePoints);
    std::vector<ImplT> lines;
    for(size_t k = 0; k + 1 < bounds.size(); ++k)
    {
        BufferT field;
        for(int i = bounds[k]; i < bounds[k + 1]; ++i)
        {
            EncodeIntoOutput(field, GetCodec(), CodePoint(codePoints[i]));
        }
        lines.push_back(ImplT(field));
    }
    return lines;
}
```

No token filtering: every UAX #14 segment is returned. Same defensive-tiling guard as §3. Same
CRTP inheritance across specialisations.

## 5. Decisions to confirm before implementing

- **A6-D1** — `Words()` filters to letter/digit-bearing tokens (recommended) vs. returns every raw
  UAX #29 segment. Recommended: filter.
- **A7-D1** — `BreakLines()` is UAX #14 segmentation only (recommended), with width-aware fitting
  deferred to a follow-up gated on **A11**; vs. shipping a cell-based greedy `BreakLines(maxWidth)`
  now (approximate, no font metrics). Recommended: segmentation only.
- **A7-D2** (optional) — expose the kinsoku style as a `BreakLines(style)` overload now vs. later.
  Recommended: later (keeps the public header free of `qor_textsegment` types).

## 6. Probes (before writing the drivers)

A2's probe settled the WORD convention; this round re-probes for the LINE flag and for the
word-token filter, since neither has been observed in-tree. A scratch app (or temporary test) under
`tmp/` (git-ignored, deleted once verified — `techContext.md:34-36`) runs each string through
`BreakEntireStringUtf32` and prints the flagged positions:

- **WORD + filter** (§3): `"a b"`, `"ab cd"`, `"don't"`, `"e-mail"`, a CJK string (e.g. `"日本語"`),
  `"42 apples"`, `""`. Expected under the convention: `"a b"` → {0,1,2,3} → tokens `a`,`b` after the
  filter; `"e-mail"` → {0,1,2,6} → `e`,`mail`; CJK → per-codepoint tokens (record the actual set —
  this is the B1 caveat evidence). If positions come back shifted by one, the convention is
  "junction after codepoint p" and token *k* is `[bounds[k]+1, bounds[k+1]+1)`; record whatever the
  engine shows in `segmentation.md`.
- **LINE** (§4): `"a b\nc"`, `"hello world"`, a string with U+2028, `"日本語のテスト"`. Record where
  soft and hard breaks land and whether the eot break lands at N. Confirm `QOR_PP_TS_BREAK_FLAG_LINE`
  (= soft|hard) tiles `[0, N)`.
- If a probe shows boundaries diverging from UAX #14/#29 on Latin text, that is an engine
  conformance gap — report and defer, do not fix inside this item (the engine was delivered and
  tested under items 3/6).

## 7. Tests (`test_utf8string.cpp`, no new files)

No WordBreak/LineBreak conformance file is in-tree (only `SentenceBreakTest-18.0.0.txt`,
`test/data`), and A2 set the precedent of hand-written cases for a String-level surface with no
oracle (`titlecase.md:104-106`). `test/CMakeLists.txt` is unchanged (`test_utf8string.cpp` is
already listed, `:78`; `QORTest` already links `qor_textsegment`, `:114/:125`). Cases in the style
of the existing case-mapping tests (`test_utf8string.cpp:447-602`):

**`Words()`**

| Input | Expected | Why it is in the table |
|---|---|---|
| `"hello world"` | `{"hello","world"}` | baseline multi-word; the space is dropped by the filter |
| `"Hello, world!"` | `{"Hello","world"}` | punctuation runs dropped |
| `"42 apples"` | `{"42","apples"}` | digit token kept |
| `"don't"` | `{"don't"}` | apostrophe joins (engine C3 quote rule; confirm via §6) |
| `"e-mail"` | `{"e","mail"}` | engine breaks the hyphen — record, do not pre-commit from UAX #29 |
| `"a b"` | `{"a","b"}` | the space-only segment is dropped |
| `"..."` | `{}` | punctuation-only → no word tokens |
| `""` | `{}` | empty |
| CJK (e.g. `"日本語"`) | per-codepoint tokens | **B1 caveat**: document that this is wrong for CJK |

**`BreakLines()`**

| Input | Expected | Why it is in the table |
|---|---|---|
| `"a b"` | `{"a"," ","b"}` or per §6 probe | UAX #14 opportunities, not just newlines |
| `"one\ntwo"` | `{"one","two"}` | hard break at `\n` |
| `"line\u2028next"` | `{"line","next"}` | U+2028 is a hard break |
| `"nospacehere"` | `{"nospacehere"}` | no opportunity → one segment |
| `""` | `{}` | empty |

Plus one cross-class check per method: `UTF16String(u"hello world").Words()` equals the UTF8
result (codec round-trip through the shared CRTP implementation), mirroring A2's cross-class check.

Expectations marked "confirm via §6" are **not** pre-committed: record what the probe shows and
encode that, with a comment noting the engine's behaviour.

## 8. Steps

1. **Probe** (§6): scratch app printing WORD and LINE positions + the filtered token set for the
   §6 strings; record the conventions and the CJK behaviour; delete the scratch.
2. **Driver**: `segmentation.h`/`segmentation.cpp` + the `text/CMakeLists.txt` source list
   (`:11-16` gains `segmentation.cpp`); regenerate `cmakebuild` (new TU — `techContext.md:22-24`).
3. **A6 surface**: `Words()` + `IsWordToken` filter + include in `abstractstring.h`; build the
   string specialisations.
4. **A7 surface**: `BreakLines()` + include in `abstractstring.h`.
5. **Tests**: the §7 tables in `test_utf8string.cpp`; run the `QORTest` target from its own build
   directory (`techContext.md:26-28`).
6. **Docs + status**: §9.
7. Full build + full test run; confirm no LNK2019 (regeneration covered in step 2).

Steps 3 and 4 are independent of each other and of the probe's outcome beyond the recorded
conventions; A6 and A7 can land in either order.

## 9. Documentation

- `docs/src/qor/essentials/text/segmentation.md` (new): the driver contract (`out` replacement,
  position convention carried from A2, the WORD/LINE masks), the `IsWordToken` filter policy and
  its rationale (A6-D1), the observed word/line behaviour from the probes, the **CJK limitation**
  (A6 wrong until B1), the width-aware deferral (A7-D1), and the link-closure rationale. Mirror
  `titlecase.md`'s shape.
- `docs/src/qor/essentials/text/abstractstring.md`: `Words()` and `BreakLines()` entries beside the
  `Split`/`Lines`/`Tokenize` entries, each noting the CJK caveat for `Words()`.
- `src/qor/essentials/text/status.md`: note the A6/A7 addition (status changes are part of the
  touch, not after — opportunities doc step 10).
- `docs/qor_text_opportunities.md`: mark §7 item 8's A6/A7 delivered once the implementation
  lands, and note A5 as the remaining part of item 8.

Source files touched carry their `// doc:` lines already (`abstractstring.h`); the new
`segmentation.h`/`segmentation.cpp` carry `// doc: docs/src/qor/essentials/text/segmentation.md`.

## 10. Verification

- `cmakebuild` regeneration after step 2 (new TU).
- Build all targets; existing segmentation tests (`test_shape_breaking.cpp`,
  `test_sentence_conformance.cpp`) and case-mapping tests stay green — the change is additive.
- New tests green (§7).
- Hand spot-checks: `Words("hello world")` → `{"hello","world"}`; `Words("don't")` → `{"don't"}`;
  `BreakLines("one\ntwo")` → `{"one","two"}`.
- CJK sanity: a Japanese/Chinese string's `Words()` returns per-codepoint tokens — that is the
  honest limitation statement; the dictionary work is **B1**, out of scope here.

## 11. Risks and notes

- **Two empirical unknowns**, both settled by the §6 probe before the drivers are written: the
  LINE position convention (A2 only probed WORD) and the CJK word-segment set (the B1 caveat
  evidence). Everything else is archaeology-confirmed.
- **A6-D1 and A7-D1 are the design decisions**; confirm before implementing. The recommendations
  (filter for A6; segmentation-only for A7) are grounded in the probe table and the link-closure
  precedent, but they are policy choices the owner may want to weigh.
- **Engine gaps are out of scope**: if a probe shows divergence from UAX #14/#29 on Latin text,
  report and defer. The drivers consume the engine as shipped.
- **Hyphen/CJK behaviour** is the engine's, recorded not corrected — `Words("e-mail")` splits, and
  CJK is per-codepoint until B1. Both are documented limitations, not bugs to fix here.
- **New-TU rebuild**: forgetting `cmakebuild` regeneration after adding `segmentation.cpp`
  surfaces as LNK2019 at link (`techContext.md:22-24`).
- **Performance**: one segmentation pass per call; `Words()` adds a per-token category scan.
  Acceptable for a string-level API; no caching introduced.
- The opportunities doc's A6/A7 blocker (`qor_textsegment`) is satisfied by the carve
  (`5426ce08`) — no new segmentation surface is added here.