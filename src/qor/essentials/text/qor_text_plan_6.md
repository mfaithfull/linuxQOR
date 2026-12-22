# Implementation plan — Sentence segmentation (A14) in `qor_textsegment`

Source: `docs/qor_text_opportunities.md` §7 item 6, with decision **D-4** (§8): *"`qor_textsegment`
includes sentence segmentation (A14)."* The A14 row (§3, line 96) states the gap: *"No segmenter
anywhere — `TS_break_flags` has GRAPHEME/WORD/LINE/DIRECTION/SCRIPT/PARAGRAPH_DIRECTION/MANUAL but
no SENTENCE (`definitions.h`)"*, and the resolution: *"lands in `qor_textsegment` as a UAX #29 SB
rule set, plus a `QOR_PP_TS_BREAK_FLAG_SENTENCE` flag."* §7 item 6: *"A14 (sentence segmentation)
inside `qor_textsegment`, alongside the carve rather than after it — the SB rule set belongs with
the other UAX #29 machines."*
Date: 22 Dec 2026.
Predecessors: §7 items 1-5 delivered — `qor_codec` (`bed4ade0`), script vocabulary → `qor_unicode`
(`b9071464`, `qor_text_plan_2.md`), `qor_textsegment` carve (`5426ce08`, `qor_text_plan_3.md`),
`qor_bidi` (`ea424dec`, `qor_text_plan_4.md`), A1+A3+A4 on `AbstractString` (`f42548bb`,
`qor_text_plan_5.md`). A14 is orthogonal to all five: it lives entirely inside `qor_textsegment`
and touches no string surface. It blocks §7 item 7 (A2 titlecase consumes word segmentation, not
sentence) and items 8 (A5-A7 iterators); it is blocked by none.
Successor: §7 items 7-8 — A2 (titlecase), A5/A6/A7 (grapheme iterator, `Words()`, `BreakLines()`).
None is touched here.

Line references below are the **current** tree (post item 5). Re-locate every symbol by name during
implementation; the ranges are orientation, not gospel.

---

## 1. Goal

Land the UAX #29 default sentence-boundary machine (UAX29-C3-1) inside `qor_textsegment`, as a
fourth UAX #29 machine beside grapheme/word/line, emitting a new `QOR_PP_TS_BREAK_FLAG_SENTENCE`
break flag. Verified against the official `SentenceBreakTest.txt` oracle (UCD 18.0.0), already
downloaded to `test/data/SentenceBreakTest-18.0.0.txt` (87946 bytes, 542 lines).

This is **additive and opt-in**: the SB machine runs only when the caller requests it via a new
`QOR_PP_TS_BREAK_CONFIG_FLAG_SENTENCE_SEGMENTATION` config flag, so every existing caller (shaping,
goldens, `TS_BreakEntireString*` users) is byte-identical. No value space changes, no module moves,
no topology change.

```
qor_textsegment  <- qor_module qor_host qor_reporting qor_unicode   (unchanged)
```

## 2. What lands where (nothing moves)

| Piece | File | Nature |
|---|---|---|
| `QOR_PP_TS_BREAK_FLAG_SENTENCE = 1 << 8` | `segment/definitions.h` | new break flag bit (bits 0-7 taken) |
| `TS_sentence_break_class` enum (15 ordinals + SOT sentinel) | `segment/definitions.h` | new vocabulary, mirrors `ucd_sb_names` order |
| SB chain / transparency / pending state fields | `segment/definitions.h` (`TS_break_state`) | new state |
| `QOR_PP_TS_BREAK_CONFIG_FLAG_SENTENCE_SEGMENTATION = 2` | `segment/definitions.h` (`TS_break_config_flags_enum`) | opt-in gate |
| `TSGetUnicodeSentenceBreakClass(uint32_t)` | `segment/tables.h` / `tables.cpp` | accessor over `TSUnicodeUCD.property(cp, SENTENCE_BREAK)` |
| SB rule machine | `segment/break_engine.cpp` (`TSBreakAddCodepoint`) | the algorithm |
| SOT sentinel init | `segment/break_entry.cpp` (`TS_BreakBegin`) | required (SB class 0 is ATerm) |
| Conformance suite | `test/text/test_sentence_conformance.cpp` | oracle driver |

No new source file is required for the machine (it joins the break engine); the accessor joins
`tables.cpp`. `segment/CMakeLists.txt` is unchanged (no new TU). `test/CMakeLists.txt` gains one
source.

## 3. The SB property accessor

`qor_unicode` already exposes the SB property: `unicode_property_t::SENTENCE_BREAK`
(`unicode/unicodeproperty.h:19`) resolves via `ucd_sb(cp)` (`ucdtables_gen.hh:13272`), and
`IUnicodeFunctions::property(codepoint_t, unicode_property_t)` returns the ordinal
(`func.h:102`). The ordinal order is `ucd_sb_names[15]` (`ucdtables_gen.hh:53827-53832`):

```
ATerm=0  CR=1  Close=2  Extend=3  Format=4  LF=5  Lower=6  Numeric=7  OLetter=8
Other=9  SContinue=10  STerm=11  Sep=12  Sp=13  Upper=14
```

`tables.cpp:41` already holds `static qor::unicode::UCDFunctions TSUnicodeUCD;` (used for
`script_extensions` at `:3715` and `mirroring` at `:3752`). Add, beside the other accessors:

```cpp
uint8_t TSGetUnicodeSentenceBreakClass(uint32_t Codepoint)
{
  return (uint8_t)TSUnicodeUCD.property(Codepoint, qor::unicode::unicode_property_t::SENTENCE_BREAK);
}
```

Declared in `tables.h` with `qor_pp_module_interface(QOR_TEXTSEGMENT)` beside the word/line/grapheme
accessors (`tables.h:41-45`). **No new packed table** — the accessor is the only addition; the UCD
data already lives in `qor_unicode`. `out-of-range` codepoints resolve to `Other` (XX=9) via the
UCD default, matching the oracle's treatment of unassigned code points.

## 4. Vocabulary: the SB class enum and the flag

In `definitions.h`, beside `TS_word_break_class` (`:257`), add:

```cpp
typedef uint8_t TS_sentence_break_class;
enum TS_sentence_break_class_enum
{
  // Ordinals mirror ucd_sb_names (ucdtables_gen.hh) so the accessor value is the class.
  QOR_PP_TS_SENTENCE_BREAK_CLASS_ATerm   = 0,
  QOR_PP_TS_SENTENCE_BREAK_CLASS_CR      = 1,
  QOR_PP_TS_SENTENCE_BREAK_CLASS_Close   = 2,
  QOR_PP_TS_SENTENCE_BREAK_CLASS_Extend  = 3,
  QOR_PP_TS_SENTENCE_BREAK_CLASS_Format  = 4,
  QOR_PP_TS_SENTENCE_BREAK_CLASS_LF      = 5,
  QOR_PP_TS_SENTENCE_BREAK_CLASS_Lower   = 6,
  QOR_PP_TS_SENTENCE_BREAK_CLASS_Numeric = 7,
  QOR_PP_TS_SENTENCE_BREAK_CLASS_OLetter = 8,
  QOR_PP_TS_SENTENCE_BREAK_CLASS_Other   = 9,
  QOR_PP_TS_SENTENCE_BREAK_CLASS_SContinue = 10,
  QOR_PP_TS_SENTENCE_BREAK_CLASS_STerm   = 11,
  QOR_PP_TS_SENTENCE_BREAK_CLASS_Sep     = 12,
  QOR_PP_TS_SENTENCE_BREAK_CLASS_Sp      = 13,
  QOR_PP_TS_SENTENCE_BREAK_CLASS_Upper   = 14,
  QOR_PP_TS_SENTENCE_BREAK_CLASS_COUNT   = 15,

  // Sentinel for "start of text". SB class 0 is ATerm, so a memset-zeroed state would
  // otherwise read the first codepoint's predecessor as ATerm. TS_BreakBegin must set this.
  QOR_PP_TS_SENTENCE_BREAK_CLASS_SOT = 0xFF,
};
```

Break flag, in `TS_break_flags_enum` (`definitions.h:45-76`, bits 0-7 taken):

```cpp
// Sentence boundaries (UAX #29 SB). Opt-in via the config flag; not part of FLAG_ANY.
QOR_PP_TS_BREAK_FLAG_SENTENCE = 1 << 8,
```

`QOR_PP_TS_BREAK_FLAG_ANY` (`:75`) is **left unchanged** — it already excludes
PARAGRAPH_DIRECTION and MANUAL, and folding SENTENCE in would change its value for every caller.
SENTENCE is a distinct opt-in flag.

Config gate, in `TS_break_config_flags_enum` (`definitions.h:135-141`):

```cpp
QOR_PP_TS_BREAK_CONFIG_FLAG_SENTENCE_SEGMENTATION = 2,
```

## 5. State additions to `TS_break_state`

`TS_BreakBegin` memsets the state to 0 (`break_entry.cpp:45`). SB class 0 is ATerm, so the
last-class fields **must** be initialised to the SOT sentinel. Add to `TS_break_state`
(`definitions.h:310-365`), near the other `Last*` fields:

```cpp
uint8_t LastSentenceBreakClass;    // effective (SB5-collapsed) previous class; init SOT
uint8_t LastSentenceBreakClass2;   // class before LastSentenceBreakClass (SB7); init SOT
uint8_t SentenceBreakChain;        // NONE / TERM / CLOSE / SP (SATerm chain position)
uint8_t SentenceBreakChainIsATerm; // whether the chain anchor is ATerm (vs STerm)
uint8_t SentenceBreakSB8Pending;   // deferred SB8 resolution active
uint32_t SentenceBreakSB8Position; // absolute position of the chain anchor (SB8 fail target)
```

Chain enum (file-internal to the engine or in definitions.h):

```cpp
enum TS_sentence_break_chain
{
  QOR_PP_TS_SENTENCE_BREAK_CHAIN_NONE,
  QOR_PP_TS_SENTENCE_BREAK_CHAIN_TERM,   // just saw SATerm
  QOR_PP_TS_SENTENCE_BREAK_CHAIN_CLOSE,  // SATerm Close+
  QOR_PP_TS_SENTENCE_BREAK_CHAIN_SP,     // SATerm Close* Sp+
};
```

`TS_BreakBegin` sets `LastSentenceBreakClass = LastSentenceBreakClass2 = SOT` (and the chain fields
to 0). Everything else is already zeroed.

## 6. The rule set (UAX #29 §5.1.1, tr29-46)

Macros: **ParaSep** = (Sep | CR | LF) = classes {1, 5, 12}; **SATerm** = (STerm | ATerm) = {0, 11}.
Rules are applied top-to-bottom; the first that matches decides the boundary. Polarity (÷ break /
× no-break) confirmed against the oracle:

| Rule | Left | Op | Right | Polarity |
|---|---|---|---|---|
| SB1 | sot | ÷ | Any | **break** |
| SB2 | Any | ÷ | eot | **break** |
| SB3 | CR | × | LF | no-break |
| SB4 | ParaSep | ÷ | (empty) | **break** |
| SB5 | X (Extend\|Format)* | → | X | transparency (see §7) |
| SB6 | ATerm | × | Numeric | no-break |
| SB7 | (Upper\|Lower) ATerm | × | Upper | no-break |
| SB8 | ATerm Close* Sp* | × | (¬(OLetter\|Upper\|Lower\|ParaSep\|SATerm))* Lower | no-break |
| SB8a | SATerm Close* Sp* | × | (SContinue \| SATerm) | no-break |
| SB9 | SATerm Close* | × | (Close \| Sp \| ParaSep) | no-break |
| SB10 | SATerm Close* Sp* | × | (Sp \| ParaSep) | no-break |
| SB11 | SATerm Close* Sp* ParaSep? | ÷ | (empty) | **break** |
| SB998 | Any | × | Any | no-break |

Only SB1, SB2, SB4 and SB11 produce breaks; every other rule is a no-break. This is the single most
important fact for the implementation: the machine's job is to decide, at each junction, whether one
of those four fires, and SB11 is the catch-all break for a completed SATerm chain.

**ATerm vs STerm asymmetry (oracle-verified).** SB6, SB7 and SB8 are ATerm-only. STerm does not get
SB6/SB7/SB8; after an STerm chain the break comes from SB11 (or SB9/SB10 for Close/Sp/ParaSep).
Concretely: `STerm × Lower` → ÷ [11.0] (break), but `ATerm × Lower` → × [8.0] (no break).

**SB9 vs SB10 (the Sp distinction, oracle-verified).** SB9's left side is `SATerm Close*` (ends at the
terminal or a Close); SB10's is `SATerm Close* Sp*` (may end at Sp). `÷ 0021 × 0020 × 0020 ÷` gives
STerm×Sp [9.0] then Sp×Sp [10.0]. So a Sp immediately after the terminal/Close is SB9; a Sp after
that Sp is SB10.

## 7. SB5 transparency (oracle-verified)

SB5 makes Extend/Format transparent: a run of them is treated as the character before it. The
exception (tr29-46 SB5 note): *"except after sot, ParaSep, and within CRLF."* Model:

- When the codepoint being added is Extend or Format **and** the effective previous class is a valid
  base (not SOT, not ParaSep), the codepoint is **transparent**: it does not update the previous
  class, and the junction before it is a no-break (SB5's "Any × (Format | Extend)" effect).
- When the effective previous class **is** SOT or ParaSep, the Extend/Format is **not** transparent:
  it becomes the new previous class, and the junction is decided normally (SB1 after sot → break;
  SB4 after ParaSep → break).

Oracle evidence:
- `÷ 002E × 0308 × 000D ÷` (ATerm, Extend, CR): ATerm×Extend [5.0] (transparent), then
  Extend×CR [9.0] — the rules see the **ATerm** anchor, and SB9 (SATerm × ParaSep) fires. If the
  Extend had collapsed to nothing or to CR, SB4 would mis-fire.
- `÷ 000D ÷ 0308 × 000D ÷` (CR, Extend, CR): CR×Extend [4.0] (SB4 break — **not** transparent after
  ParaSep), then Extend×CR [998.0].
- `÷ 0300 × 0061 ÷` (Extend, Lower at sot): [998.0] — no collapse to sot produces a break.

The ParaSep exception is load-bearing: without it, `CR Extend CR` would collapse the Extend into CR
and re-fire SB4 at the `Extend × CR` junction, which the oracle marks [998.0].

## 8. The SB8 chain and deferred resolution

SB8 is the only rule needing forward context: `ATerm Close* Sp* × (¬(OLetter|Upper|Lower|ParaSep|
SATerm))* Lower`. It fires at the junction immediately after the maximal `ATerm Close* Sp*` prefix,
and only when a Lower is reachable forward through the run set. The run set (the negation) is
{Close, Extend, Format, Numeric, Other, SContinue, Sp}.

Oracle-verified behaviour:
- `÷ … 002E × 0061 ÷` (ATerm × Lower): × [8.0]. Lower directly after the anchor → SB8 fires.
- `÷ … 0065 0074 0063 002E 0029 2019 00A0 0074 0068 0065 ÷` ("etc.)' the"): every junction in the
  `ATerm Close Close Sp` chain is × [8.0] — a Lower is reachable through the run, so SB8 suppresses
  the break at each chain junction. One sentence.
- `÷ … 002E 0029 2019 00A0 ÷ 0054 …` ("etc.)' The"): the chain junctions are × [9.0] (SB9), and
  `Sp × Upper` is ÷ [11.0] (SB11). No Lower is reachable, so SB8 fails and SB11 breaks.
- `÷ 0055 002E 0053 002E 0041 0300 002E 0020 0069 0073 ÷` ("U.S.A. is"): `ATerm × Sp` [8.0] and
  `Sp × Lower` [8.0] — abbreviation followed by lowercase is one sentence.

**Design — chain state + deferred SB8.** Track the SATerm chain (`SentenceBreakChain`,
`SentenceBreakChainIsATerm`) as codepoints arrive:
- SATerm → chain = TERM, record `ChainIsATerm` and the anchor's absolute position.
- Close while chain ∈ {TERM, CLOSE} → chain = CLOSE.
- Sp while chain ∈ {TERM, CLOSE, SP} → chain = SP.
- Anything else → chain = NONE.

At the junction after the chain, decide SB8 by lookahead. Because the engine is streaming, use a
**pending** record: when the chain is active and the forward class is undecided (a run-set char whose
Lower-reachability is not yet known, principally `Other`/XX, and any run char that is not itself a
chain extension or a no-break trigger), record `SentenceBreakSB8Pending` and the anchor position.
Then:
- A `Lower` reached through the run → SB8 matched, no break, clear pending.
- A run-set char that is a chain extension (Close/Sp) or a no-break trigger (Numeric→SB6,
  SContinue→SB8a, Extend/Format→transparent) → the junction is a no-break anyway; keep/advance the
  chain.
- `OLetter`/`Upper`/`ParaSep`/`SATerm`/eot reached → SB8 **fails**; the break comes from SB11 (or
  SB9/SB10 for Close/Sp/ParaSep) at the current junction.

The oracle contains **no** `ATerm + Other + Lower` case (`0000`/XX appears only terminally), so the
deferred path is not directly exercised by the suite, but correctness still requires it: an XX in the
run must not be mistaken for a chain end. Implement the pending path and note the oracle gap.

**Break emission.** A sentence break is emitted at the junction **before** the current codepoint,
i.e. at `State->CurrentPosition` (the current codepoint's start offset, since `CurrentPosition` is
incremented at the end of `TSBreakAddCodepoint`, `break_engine.cpp:1352`). `TSDoBreak(State, 0,
QOR_PP_TS_BREAK_FLAG_SENTENCE, 0, 0, 0)` satisfies the `BreakPosition <= CurrentPosition` guard
(`break_engine.cpp:54`) and lands the break exactly at the junction. SB1 fires on `StartOfText`
(before the first codepoint, position 0); SB2 fires on `EndOfText` (Codepoint==3, `PositionIncrement`
==0, `break_engine.cpp:1372`), landing at the final position. No backward offsets are needed for the
common path; the SB8-fail path may need the anchor position, which is tracked absolutely.

## 9. Integration point

The SB block joins `TSBreakAddCodepoint` (`break_engine.cpp:262`), gated on
`State->ConfigFlags & QOR_PP_TS_BREAK_CONFIG_FLAG_SENTENCE_SEGMENTATION`. It reads the codepoint's SB
class via the new accessor, applies SB5 transparency, updates the chain, evaluates SB1-SB11/SB998 in
order, and emits `QOR_PP_TS_BREAK(…, 0)`-style breaks through `TSDoBreak`. The existing
grapheme/word/line/direction/script machines are untouched; the SB block is a self-contained addition
that only runs under the config flag. `TS_BreakEnd`/`TS_Break` need no change (SB2 rides the existing
end-of-text path).

## 10. Conformance test

`test/text/test_sentence_conformance.cpp`, modelled on `test_normalize_conformance.cpp`
(`ReadFileText`/`SplitLines`/`qor::test`). It:
- Reads `test/data/SentenceBreakTest-18.0.0.txt` via `QOR_TEST_SHAPING_DATA_DIR`
  (`test/CMakeLists.txt:103`, the same mechanism `test_shape_goldens.cpp:82` uses).
- Parses each test line: skip `#` comments; the payload is `÷ <cp> × <cp> … ÷` with TAB-separated
  tokens. The leading token is `sot÷first`, middle tokens are `cp×cp`, the trailing token is the
  `eot` break. Only the ÷/× outcome matters (the `[rule]` annotations are documentation).
- Feeds the codepoints through `TS_BreakEntireStringUtf32` with the SENTENCE config flag set, with
  `PositionIncrement = 1` per codepoint so positions are codepoint indices.
- Collects the SENTENCE-flagged break positions and compares them, junction by junction, against the
  oracle's ÷ positions: junction Jk (before codepoint k) is a break iff the oracle marks it ÷. J0
  (sot÷first) and Jn (last÷eot) are always breaks (SB1/SB2).
- Reports the first divergent line with its codepoints and the expected/actual junction outcomes.

Hand-written cases in the same file (or `test_shape_breaking.cpp`): empty text, single codepoint,
CRLF (SB3), "U.S.A. is" (SB8 abbreviation), "etc.)' The" (SB11 after Upper), "resps. leaders" (SB8 +
lowercase), ATerm/STerm asymmetry, Extend transparency, ParaSep exception.

## 11. Steps (test-first, per `codingConventions.md:81`)

Each step leaves the tree building. Regenerate `cmakebuild` after the `test/CMakeLists.txt` change
(`techContext.md:22-24`); build one target per command; never CMake-configure `build/`.

1. **RED.** Add `test/text/test_sentence_conformance.cpp` and register it in `test/CMakeLists.txt`
   (source list, `:89-90` area). Regenerate, build `QORTest`. RED — the SENTENCE flag/config/accessor
   do not exist yet, so the suite cannot compile/run. Report honestly if RED was not observed.
2. **Vocabulary.** Add the flag, the class enum, the chain enum, the config flag and the state fields
   to `definitions.h`. Build `qor_textsegment`.
3. **Accessor.** Add `TSGetUnicodeSentenceBreakClass` to `tables.h`/`tables.cpp`. Build.
4. **Machine.** Implement the SB block in `break_engine.cpp` and the SOT sentinel init in
   `break_entry.cpp`. Build `qor_textsegment`, then `QORTest`. Iterate to GREEN against the oracle.
5. **Verify (§13).** Full build; goldens byte-identical; oracle suite green.
6. **Documentation (§12).**

## 12. Documentation

- `docs/src/qor/essentials/text/segment/break_engine.md` — add the SB machine to the contract
  (the fourth UAX #29 machine), note the config-flag gate and the golden-diff rule still holds.
- `docs/src/qor/essentials/text/segment/tables.md` — add `TSGetUnicodeSentenceBreakClass` and the
  SB-property backing (`TSUnicodeUCD.property(SENTENCE_BREAK)`), no new packed table.
- `docs/src/qor/essentials/text/segment/api.md` — note the SENTENCE flag and config flag are part of
  the exported vocabulary (they live in definitions.h, consumed across the DLL seam).
- `docs/src/qor/essentials/text/segment/definitions.md` — the new enum/flag/state fields.
- `src/qor/essentials/text/segment/purpose.md` — mention sentence segmentation among the machines.
- `src/qor/essentials/text/status.md` (if present) / memory-bank — note the A14 addition.
- Provenance for the oracle: cite `https://www.unicode.org/Public/18.0.0/ucd/auxiliary/
  SentenceBreakTest.txt` (UCD 18.0.0, dated 2026-06-12) next to the data, as the other conformance
  tests do.

Read each doc before editing and update it in the same change; a doc that contradicts the code is
worse than none.

## 13. Verification

- Full build green: `qor_textsegment`, `QORTest`, and the untouched `qor_text`/`qor_textshaping`/
  `qor_unicode`/`qor_bidi`/`qor_codec`. Regenerate `cmakebuild` after the test source-list change.
- `QORTest` green from its own build directory: `[OK](n/n)`, exit 0.
- **`SentenceBreakTest-18.0.0.txt` passes junction-for-junction** against the SB machine (all 542
  lines, or the full non-comment suite).
- **Golden oracle byte-identical:** `test_shape_goldens` matches `test/data/goldens` byte-for-byte.
  The SB machine is opt-in (config flag) and shaping/goldens never set it, so any diff is a bug, not
  a re-baseline (`break_engine.md:25-26`).
- Hand-written spot checks: CRLF one break (SB3), "U.S.A. is" one sentence, "etc.)' The" breaks
  before "The", ATerm×Lower no-break vs STerm×Lower break, Extend transparency after ATerm, no
  transparency after ParaSep/sot.
- No DLL symbol collisions: the only new export is `TSGetUnicodeSentenceBreakClass`; the enum/flag/
  config values are header constants.
- Acyclicity: `qor_textsegment`'s link list is unchanged; the accessor reads `qor_unicode`, which is
  already linked (`segment/CMakeLists.txt:34`).

## 14. Risks and notes

- **Additive and reversible.** Deleting the flag/enum/state fields, the accessor and the SB block
  leaves the tree exactly as before. The config gate means nothing existing changes behaviour.
- **The config gate is load-bearing for the goldens.** Do not make SB always-on; shaping and the
  goldens must never see a SENTENCE break, or flag merging at shared positions would perturb them.
- **SB5 transparency is the correctness crux.** The sot/ParaSep exceptions (and "within CRLF") must
  be exact; the oracle's `CR Extend CR` and `ATerm Extend CR` lines are the guards.
- **SB8 deferred resolution is the subtle part.** The oracle does not exercise `ATerm + XX + Lower`,
  so a bug there would pass the suite but be wrong. Implement the pending path anyway and keep the
  note; if time-boxed, at minimum handle the run-set chars the oracle does exercise (Lower direct,
  Close/Sp chain, Numeric/SContinue/Extend) and record the XX gap.
- **ATerm/STerm asymmetry.** SB6/SB7/SB8 are ATerm-only; do not apply them to STerm. STerm chains end
  in SB11 (break) or SB9/SB10 (no-break for Close/Sp/ParaSep).
- **Do not fold SENTENCE into `QOR_PP_TS_BREAK_FLAG_ANY`.** ANY already excludes other flags; changing
  it would alter every caller's mask.
- **SB class 0 is ATerm.** The memset-zeroed state would read the first codepoint's predecessor as
  ATerm; `TS_BreakBegin` must set the SOT sentinel explicitly.
- **Position semantics.** During `TSBreakAddCodepoint`, `CurrentPosition` is the current codepoint's
  start offset; a junction break is emitted at offset 0. Feed the conformance driver one codepoint per
  call with `PositionIncrement = 1` so positions are codepoint indices and match the oracle's
  junction numbering.
- **Ordering.** Item 6 blocks none of §7 items 7-8 and is blocked by none. It can land now.