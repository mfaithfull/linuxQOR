# Implementation plan — Titlecase (A2) in `qor_text`

Source: `docs/qor_text_opportunities.md` §7 item 7 (line 274): *"A2 (titlecase) — highest-value
unblocked item; retires the stale comment at `abstractstring.h:612-618`."* The A2 row (§3, line 84)
states the gap: *"`ToTitle` is unexposed; the comment at `abstractstring.h:612-618` still claims it
'needs UAX #29 word segmentation'"*, blocker: *"`qor_textsegment`. Highest value, now unblocked"*.
The review row (line 67) records the unblock: shaping ships UAX #29 word segmentation
(`QOR_PP_TS_BREAK_FLAG_WORD`), and `case_direction_t::TITLE` is already supported by
`FullCaseMapping`.
Date: 22 Dec 2026.
Predecessors: §7 items 1-6 delivered — `qor_codec` (`bed4ade0`), script vocabulary (`b9071464`),
`qor_textsegment` carve (`5426ce08`), `qor_bidi` (`ea424dec`), A1+A3+A4 (`f42548bb`,
`qor_text_plan_5.md`), A14 sentence segmentation (`bb2466bb`, `qor_text_plan_6.md`). A2 consumes the
WB machine from the carve (item 3) and the TITLE direction of `FullCaseMapping`; it adds no new
segmentation surface. It blocks nothing and is blocked by nothing.
Successor: §7 item 8 — A5/A6/A7 (grapheme iterator, `Words()`, `BreakLines()`). **B1** (CJK word
dictionaries) stays a separate follow-up: A6's caveat ("wrong for CJK without B1") applies to
`Words()`, not to titlecase — CJK codepoints carry no case mappings, so titlecase is the identity
over them (§10).

Line references below are the **current** tree (post item 6). Re-locate every symbol by name during
implementation; the ranges are orientation, not gospel. (The opportunities doc cites
`abstractstring.h:612-618`; the comment now sits at `:614-621` — retire the comment, not the line
numbers.)

---

## 1. Goal

Expose string-level titlecase on `AbstractString` — `ToTitle()` / `ToTitle(locale)` — implementing
the Unicode core spec's **R3 toTitlecase** (§3.13.2): for each word boundary in X, map the first
*cased* character F of each word to `Titlecase_Mapping(F)`, and every remaining character of the
word to `Lowercase_Mapping(C)`; uncased prefixes and caseless words copy verbatim.

Word boundaries come from the repo's UAX #29 WB machine (`qor_textsegment`); the mappings come from
`qor_unicode`'s `FullCaseMapping` (SpecialCasing.txt + UnicodeData.txt simple mappings, BCP 47
locale tailoring, casing contexts). Verification is hand-written cases (§7) — no official R3
oracle exists — with the repo's own final-sigma string `"ΑΣ"` as the fidelity guard.

Additive: no value-space change, no module move, no topology change (`qor_text` already links
`qor_unicode` and `qor_textsegment`, `text/CMakeLists.txt:31`). One existing signature gains a
defaulted parameter (§3); every existing call site compiles unchanged.

## 2. Why whole-string context is the crux

R3's lowercasing pass must be evaluated **over the whole string**, not per word.
`FullCaseMapping` evaluates casing contexts (Final_Sigma, After_I, After_Soft_Dotted, More_Above,
Not_Before_Dot) over the sequence handed to it (`fullcase.cpp:67-89`, `:160-170`). A per-word
driver — calling `FullCaseMapping` once per word — truncates the context at word edges and
diverges from R3:

- **Final sigma.** `"ΑΣ"`: R3 lowercases the word-final Σ with F=Α as its predecessor → ς
  (Final_Sigma row, `SpecialCasing.txt:224`) → `"Ας"`. Per-word calls see Σ as the first character
  of their input → no cased predecessor → σ → `"Ασ"`. This is the repo's own final-sigma test
  string (`test_utf8string.cpp:495-497`), and D177 deferred titlecase precisely for correct
  Final_Sigma handling.
- **lt/tr/az dot rows.** U+0307 immediately after F: `0307; 0307; ; ; lt After_Soft_Dotted`
  (`SpecialCasing.txt:250`) and `0307; ; 0307; 0307; tr After_I` (`:276`). The conditions scan real
  predecessors/successors; word-edge calls lose them.

So the driver runs `FullCaseMapping` **twice over the whole string** (TITLE and LOWER directions)
and picks per codepoint — the spans parameter (§3) provides the codepoint-to-output alignment the
pick needs. Rejected alternatives:

- **Per-word `FullCaseMapping` calls** — diverges as above.
- **The `str.title()` shape** (title the first cased char, leave the rest alone) — not R3; leaves a
  word-final σ in `"ΑΣ"` and misses the locale dot rows. D177's Final_Sigma rationale requires the
  lowercasing pass.

## 3. `FullCaseMapping` gains an optional spans parameter (`qor_unicode`)

`unicode/fullcase.h:17-21`:

```cpp
qor_pp_module_interface(QOR_UNICODE) void FullCaseMapping(
    std::vector<codepoint_t>& out,
    const std::vector<codepoint_t>& in,
    case_direction_t direction,
    std::string_view locale,
    std::vector<uint32_t>* spans = nullptr);
```

Contract (recorded in `docs/src/qor/essentials/text/unicode/fullcase.md`):

- `spans` is optional; `nullptr` (the default) keeps the current behaviour exactly.
- When given, `spans->size() == in.size()` and `(*spans)[i]` is the index in `out` where `in[i]`'s
  mapped sequence begins. `in[i]`'s mapped sequence is `out[(*spans)[i] .. (*spans)[i+1])` for
  `i+1 < in.size()`, and `out[(*spans)[in.size()-1] .. out.size())` for the last entry.
- The caller reserves `in.size()` entries (the function pushes one per input codepoint); a
  zero-length span is legal by contract — no UCD 18.0 mapping currently produces zero codepoints,
  but SpecialCasing empty fields exist (e.g. `0307; ; 0307; 0307; tr After_I`,
  `SpecialCasing.txt:276`, drops the dot when lowercasing in tr), so the contract must not assume
  1:1.

Implementation: one line per iteration in the existing loop (`fullcase.cpp:177-227`) — push
`out.size()` before the `out.insert` (`:219`) / `out.push_back` (`:225`). Candidate selection,
conditions, and locale matching are untouched.

**Build note:** the defaulted parameter changes the mangled name; every TU including `fullcase.h`
must be rebuilt (regenerate `cmakebuild` — `techContext.md:22-24`; a stale build surfaces as
LNK2019). Existing callers compile unchanged: `abstractstring.h:1113` (`CaseMapped`) and
`test_fullcase.cpp`. (`CaseFoldMapping` is a different function, `fullcase.h:25`, unaffected.)

## 4. Driver: `titlecase.h` / `titlecase.cpp` (`qor_text`)

New files at the top level of `essentials/text`, mirroring `normalize.h`/`normalize.cpp` (exported
driver over codepoint sequences, `out.assign` replacement contract):

```cpp
// titlecase.h
// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/titlecase.md

#ifndef QOR_PP_H_TEXT_TITLECASE
#define QOR_PP_H_TEXT_TITLECASE

#include "src/configuration/configuration.h"
#include <string_view>
#include <vector>

namespace qor{

    //String-level titlecase (core-spec 3.13.2 R3 toTitlecase) over a whole
    //codepoint sequence: UAX #29 word boundaries from qor_textsegment, Titlecase
    //and Lowercase mappings from qor_unicode. Contract: titlecase.md.
    qor_pp_module_interface(QOR_TEXT) void TitleCaseMapping(
        std::vector<uint32_t>& out,
        const std::vector<uint32_t>& in,
        std::string_view locale);

}//qor

#endif//QOR_PP_H_TEXT_TITLECASE
```

Exported (not header-inline) for the same link-closure reason as plan 5: `qor_error` links
`qor_text` but not `qor_unicode`/`qor_textsegment`, so the driver must live inside `qor_text`. No
topology change — `text/CMakeLists.txt:31` already links both; the source list (`:11-15`) gains
`titlecase.cpp`.

Driver algorithm (`titlecase.cpp`; includes: `unicode/fullcase.h`, `unicode/ucdfunctions.h`,
`unicode/unicodeproperty.h`, `segment/interface/shape_breaking.h`):

1. If `in` is empty → `out.clear(); return;` (the engine emits nothing for empty input —
   `TS_BreakEntireString`'s loop never runs, `break_entry.cpp:98`).
2. Two whole-string mapping passes with spans:
   - `titleOut`/`titleSpans`: `FullCaseMapping(titleOut, in, case_direction_t::TITLE, locale,
     &titleSpans)` — per-codepoint Titlecase_Mapping (SpecialCasing Title rows win over the
     UnicodeData simple title mapping).
   - `lowerOut`/`lowerSpans`: `FullCaseMapping(lowerOut, in, case_direction_t::LOWER, locale,
     &lowerSpans)` — per-codepoint Lowercase_Mapping with full-string casing contexts.
3. Word boundaries from the WB machine:

   ```cpp
   std::vector<TS_break_flags> flags(N + 2, 0);   // positions 0..N; +2 slack
   qor::textsegment::ShapeBreaking::BreakEntireStringUtf32(
       QOR_PP_TS_DIRECTION_DONT_KNOW,
       QOR_PP_TS_JAPANESE_LINE_BREAK_STYLE_NORMAL,
       QOR_PP_TS_BREAK_CONFIG_FLAG_NONE,
       reinterpret_cast<const int*>(in.data()), (int)in.size(),
       nullptr, 0, nullptr,                        // Breaks / counts unused
       flags.data(), (int)flags.size(), nullptr);
   ```

   Collect `p` where `flags[p] & QOR_PP_TS_BREAK_FLAG_WORD` (`definitions.h:44`, `:60`); sort and
   dedupe. `BreakEntireStringUtf32` drains internally per codepoint (`break_entry.cpp:129-131`), so
   the 8-slot `TS_break_state::Breaks` buffer cannot overflow; it memsets `BreakFlags` itself
   (`:93-96`); `Breaks`/`BreakCount` may be null.
4. Defensive tiling: WB3a/WB3b always emit sot (position 0) and eot (position N), so the sorted
   positions tile `[0, N)` exactly — word k is `[bounds[k], bounds[k+1])`. If 0 or N is missing
   (cannot happen with the current engine; guard anyway), fall back to one word `[0, N)`.
5. Per word: find the first codepoint F with `UCDFunctions::property(cp, unicode_property_t::CASED)
   != 0` (`unicodeproperty.h:38`; idiom at `fullcase.cpp:75`). For each codepoint i in the word:
   if `i == F`, append `titleOut[titleSpans[i] .. titleSpans[i+1])`; otherwise append
   `lowerOut[lowerSpans[i] .. lowerSpans[i+1])`.
6. `out.assign(...)` — replacement contract, matching `NormalizeCodePoints` (`normalize.cpp:177`).

Cost: two mapping passes plus one segmentation pass per call. Fine for a string-level API; no
caching introduced.

## 5. Word-boundary position convention — pin it with a probe (step 2)

The engine's break positions are absolute codepoint offsets (`TS_break::Position`,
`definitions.h:335-344`: *"The break code mostly works in relative positions, but we convert to
absolute positions for the user"*). The convention to confirm: **position p = the junction before
codepoint p** (between p−1 and p); p = N is end-of-text.

Evidence (high confidence, to be confirmed by probe):

- The sentence machine emits at `TSDoBreak(State, 0, …)` while processing codepoint i → position i,
  and `test_sentence_conformance.cpp:192` pins *"junction j = token[2j], the break before codepoint
  j"*; its EOT test expects position N (`:288`: `"U.S.A. is"` → [0, 9]).
- `TS_BreakEnd` runs an EOT pass with codepoint 3 and `PositionIncrement = 0`
  (`break_engine.cpp:1564-1568`), so the EOT break lands at `CurrentPosition = N`
  (`break_engine.cpp:1537`).
- The sot word break lands at position 0, emitted with a one-codepoint lag from the buffered
  nibble; duplicate emissions merge via `BreakFlags[Position] |=` (`break_entry.cpp:173-176`),
  which is idempotent for the driver.

The driver reads the **final** `BreakFlags` array after `BreakEntireStringUtf32` returns, so the
emission lag is irrelevant — only the position set matters.

**Probe (step 2, before writing the driver):** a scratch app (or temporary test) running `"a b"`,
`"ab cd"`, `"don't"`, `"e-mail"` through `BreakEntireStringUtf32`, printing the WORD-flagged
positions.

- Expected under the convention: `"a b"` → {0,1,2,3}; `"ab cd"` → {0,2,5}; `"don't"` → {0,4} — the
  engine's modern WB set has the quote rule: the C3 case `(ALnep, SQ, ALnep)` is an unbreak
  (`break_engine.cpp:1447`, `:1455-1456`), so the apostrophe joins the word and titlecase yields
  `"Don't"`; `"e-mail"` → observe (the hyphen class decides; record the engine's actual behaviour —
  R3 consumes UAX #29 boundaries as the repo's engine emits them).
- If positions come back shifted by one (e.g. `"a b"` → {0,2,3}), the convention is "position p =
  junction after codepoint p"; word k is then `[bounds[k]+1, bounds[k+1]+1)`. Record the observed
  convention in `titlecase.md` and a code comment so the next reader does not re-derive it.
- Also record where the EOT break lands for each probe string (expected N).

If the probe shows boundaries diverging from UAX #29 on Latin text (e.g. a break inside `"ab"`),
that is a WB conformance gap in the engine — report it, do not fix it inside this item (scope
discipline; the engine was delivered and tested under items 3/6).

## 6. String surface: `ToTitle` (`abstractstring.h`)

Beside `ToUpper`/`ToLower` (`abstractstring.h:622-640`):

```cpp
ImplT ToTitle() const
{
    return TitleMapped(std::string_view());
}

ImplT ToTitle(std::string_view locale) const
{
    return TitleMapped(locale);
}
```

with a private helper mirroring `CaseMapped` (`:1109-1121`): decode via `DecodedCodePoints`
(`:1142-1156`), call `qor::TitleCaseMapping`, re-encode via `EncodeIntoOutput`. Add
`#include "src/qor/essentials/text/titlecase.h"`.

Retire the stale comment at `:614-621`: remove the sentence *"Titlecase is not exposed here: it
needs UAX #29 word segmentation."* and extend the block to describe titlecase (R3; word boundaries
from `qor_textsegment`; locale tailoring applies to the Title rows as well). Do not retrofit
anything else.

All `AbstractString` specialisations (UTF8/UTF16/UCS2/UCS4) inherit the method from the CRTP base —
one implementation covers all codecs; one cross-class test covers the round-trip (§7).

## 7. Tests (`test_utf8string.cpp`, no new files)

No official R3 oracle exists (the UCD auxiliary directory carries WordBreakTest.txt, but no
titlecase conformance file, and `test/data` holds only `SentenceBreakTest-18.0.0.txt`), so the
suite is hand-written in the style of the existing case-mapping cases (`test_utf8string.cpp:447-602`).
`test/CMakeLists.txt` is unchanged (`test_utf8string.cpp` is already listed, `:78`).

| Input | Locale | Expected | Why it is in the table |
|---|---|---|---|
| `"hello world"` | root | `"Hello World"` | baseline multi-word |
| `"HELLO WORLD"` | root | `"Hello World"` | R3 lowercases the rest, not just titles the first |
| `"ǆ"` (U+01C6) | root | `"ǅ"` (U+01C5) | digraphic titlecase (simple title mapping) |
| `"ﬀ"` (U+FB00) | root | `"Ff"` | SpecialCasing Title row expands (`SpecialCasing.txt:85`) |
| `"ß"` | root | `"Ss"` | SpecialCasing Title row (`:77`) — note: title is "Ss", upper is "SS" |
| `"ΑΣ"` | root | `"Ας"` | **fidelity guard**: word-final Σ lowercased with F=Α predecessor (Final_Sigma, `:224`). The repo's own final-sigma string (`test_utf8string.cpp:495`). The per-word-divergence case from §2 |
| `"ΣΑ"` | root | `"Σα"` | non-final sigma stays σ |
| `"«abc»"` | root | `"«Abc»"` | uncased prefix copied verbatim; F is the first *cased* char |
| `"49ers"` | root | `"49Ers"` | R3: first cased char is 'e'; digits are uncased |
| `"e"` + U+0301 | root | `"E"` + U+0301 | combining mark after F lowercases to itself |
| `"é"` (U+00E9) | root | `"É"` (U+00C9) | precomposed cased char is F |
| `"don't"` | root | `"Don't"` | apostrophe joins the word (engine C3 quote rule; confirm via the §5 probe) |
| `"istanbul"` | `"tr"` | `"İstanbul"` | tr Title row: U+0069 → U+0130 (`SpecialCasing.txt:286`) |
| `"istanbul"` | root | `"Istanbul"` | root has no tailoring |
| `""` | root | `""` | empty |
| `"123"` | root | `"123"` | caseless word copied |
| `"Hello World"` | root | `"Hello World"` (applied twice) | idempotence spot-check |

Plus one cross-class check: `UTF16String(u"ΑΣ").ToTitle()` equals the UTF8 result (codec
round-trip through the shared CRTP implementation).

The `"e-mail"` expectation is **not** pre-committed: record what the probe shows (§5), encode that,
with a comment noting the engine's hyphen behaviour.

## 8. Steps

1. **Spans parameter** (`qor_unicode`): `fullcase.h` declaration + the one-line push per iteration
   in `fullcase.cpp`; update `fullcase.md`; regenerate `cmakebuild` (mangled-name change); build
   `qor_unicode` and the existing case tests green.
2. **Probe** (§5): scratch app printing WORD positions for `"a b"`, `"ab cd"`, `"don't"`,
   `"e-mail"`; record the convention and position set; delete the scratch.
3. **Driver**: `titlecase.h`/`titlecase.cpp` + `text/CMakeLists.txt` source list; regenerate
   `cmakebuild`.
4. **Tests**: the §7 table in `test_utf8string.cpp`; run the text test target.
5. **String surface**: `ToTitle` + comment retirement + include in `abstractstring.h`; build all
   string specialisations.
6. **Docs + status**: §9.
7. Full build + full test run; confirm no LNK2019 (regeneration covered in steps 1 and 3).

## 9. Documentation

- `docs/src/qor/essentials/text/titlecase.md` (new): R3 algorithm, driver contract (`out.assign`,
  spans-based assembly), the observed word-position convention from the probe, link-closure
  rationale, cost note. Mirror `normalize.md`'s shape.
- `docs/src/qor/essentials/text/unicode/fullcase.md`: the spans parameter contract (§3), including
  zero-length-span legality and the mangled-name rebuild note.
- `docs/src/qor/essentials/text/abstractstring.md`: `ToTitle`/`ToTitle(locale)` entries beside the
  `ToUpper`/`ToLower` entries.
- `src/qor/essentials/text/status.md`: note the A2 addition (status changes are part of the touch,
  not after — opportunities doc step 10).
- `docs/qor_text_opportunities.md`: mark §7 item 7 / A2 delivered once the implementation lands.

Source files touched carry their `// doc:` lines already (`fullcase.h`/`fullcase.cpp`,
`abstractstring.h`); the new `titlecase.h`/`titlecase.cpp` carry
`// doc: docs/src/qor/essentials/text/titlecase.md`.

## 10. Verification

- `cmakebuild` regeneration after step 1 and step 3 (mangled name + new TU).
- Build all targets; existing case-mapping tests (`test_utf8string.cpp:447-602`,
  `test_fullcase.cpp`) stay green — the spans parameter is defaulted and additive.
- New tests green (§7).
- Hand spot-checks: `"ΑΣ"` → `"Ας"`; `"ǆ"` → `"ǅ"`; `"ß"` → `"Ss"`; `"istanbul"` + tr →
  `"İstanbul"`.
- CJK sanity: a Japanese/Chinese string titlecases to itself (no case mappings → F never found →
  every codepoint lowercases to itself). That is the honest limitation statement; the dictionary
  work is **B1**, out of scope here.

## 11. Risks and notes

- **Word-position convention** is the one empirical unknown; the probe (§5, step 2) settles it
  before the driver is written. Everything else is archaeology-confirmed.
- **Engine WB gaps** are out of scope: if the probe shows divergence from UAX #29 on Latin text,
  report and defer. The driver consumes the engine as shipped.
- **Mangled-name rebuild**: forgetting `cmakebuild` regeneration after the spans parameter surfaces
  as LNK2019 at link (`techContext.md:22-24`).
- **Idempotence** is not guaranteed by R3 in general; the test spot-checks only the plain cases.
- **Performance**: two mapping passes + one segmentation pass per call; `FullCaseMapping` allocates
  per call (existing behaviour). Acceptable for a string-level API.
- The opportunities doc's A2 blocker (`qor_textsegment`) is satisfied by the carve (item 3,
  `5426ce08`) — no new segmentation surface is added here.