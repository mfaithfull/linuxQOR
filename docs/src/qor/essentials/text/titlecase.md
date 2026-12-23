# TitleCaseMapping contract

`TitleCaseMapping` implements string-level titlecase - the core specification's
**R3 toTitlecase** algorithm (3.13.2) - over a whole codepoint sequence: for each
word boundary in X, the first *cased* character F of each word maps to
`Titlecase_Mapping(F)` and every remaining character of the word maps to
`Lowercase_Mapping(C)`; uncased prefixes and caseless words copy verbatim. It is
an exported `qor_text` free function: declared in `titlecase.h`, defined in
`titlecase.cpp`, reached from the string surface through `AbstractString::ToTitle`
/ `ToTitle(locale)`. Word boundaries come from the repo's UAX #29 WB machine
(`qor::textsegment::ShapeBreaking`); the mappings come from
`qor::unicode::FullCaseMapping`. No new segmentation surface is added - A2
consumes the WB machine carved out under qor_text_plan_3 (item 3) and the TITLE
direction of `FullCaseMapping`.

## What it guarantees

- The result is assigned into `out`, which replaces its contents, so a fresh
  result needs no caller clearing (the `out.assign` replacement contract, matching
  `NormalizeCodePoints`).
- The function is total over the input: empty input yields an empty result, and
  every input codepoint contributes one or more output codepoints.
- Word boundaries are consumed exactly as the repo's WB machine emits them. If the
  machine diverges from UAX #29 on some script, that is an engine conformance gap
  to report and defer - the driver does not second-guess the engine (scope
  discipline; the engine was delivered and tested under items 3/6).

## Algorithm

1. Empty input clears `out` and returns.
2. Two whole-string mapping passes with spans (`FullCaseMapping`'s optional spans
   parameter): a TITLE pass yields the per-codepoint `Titlecase_Mapping` (a
   SpecialCasing Title row wins over the UnicodeData simple title mapping) and a
   LOWER pass yields the per-codepoint `Lowercase_Mapping` with casing contexts
   evaluated over the whole string. The spans give the codepoint-to-output
   alignment the per-codepoint pick needs (a SpecialCasing row may map one code
   point to several, or to none).
3. Word boundaries from `ShapeBreaking::BreakEntireStringUtf32`: collect the
   positions carrying `QOR_PP_TS_BREAK_FLAG_WORD`. Ascending iteration over the
   position-indexed flag array yields the bounds sorted and unique by
   construction. `Breaks`/`BreakCount` are unused and may be null; the engine
   memsets `BreakFlags` and merges duplicate emissions itself.
4. Defensive tiling: WB3a/WB3b always emit sot (position 0) and eot (position N),
   so the bounds tile `[0, N)` exactly - word k is `[bounds[k], bounds[k+1])`. If
   0 or N is missing (cannot happen with the current engine; guard anyway), fall
   back to one word `[0, N)`.
5. Per word: find the first codepoint F with `property(cp, CASED) != 0`. For each
   codepoint i in the word, append `titleOut[titleSpans[i] .. titleSpans[i+1])` if
   `i == F`, otherwise `lowerOut[lowerSpans[i] .. lowerSpans[i+1])` (the last
   codepoint's span runs to the end of its output vector). A caseless word has no
   F, so every codepoint takes its lower mapping - the identity for uncased code
   points - and copies verbatim.

## Whole-string context - the correctness crux

R3's lowercasing pass must be evaluated **over the whole string**, not per word.
`FullCaseMapping` evaluates casing contexts (Final_Sigma, After_I,
After_Soft_Dotted, More_Above, Not_Before_Dot) over the sequence handed to it, so
a per-word driver - calling `FullCaseMapping` once per word - truncates the
context at word edges and diverges from R3:

- **Final sigma.** `"ΑΣ"`: R3 lowercases the word-final Σ with F=Α as its
  predecessor -> ς (Final_Sigma) -> `"Ας"`. A per-word call sees Σ as the first
  character of its input, finds no cased predecessor, and produces plain σ ->
  `"Ασ"`. This is the repo's own final-sigma test string, and D177 deferred
  titlecase precisely for correct Final_Sigma handling. The fidelity guard in
  `test/text/test_utf8string.cpp` pins `"ΑΣ"` -> `"Ας"`.
- **lt/tr/az dot rows.** U+0307 immediately after F (`lt After_Soft_Dotted`,
  `tr After_I`): the conditions scan real predecessors/successors; word-edge calls
  lose them.

So the driver runs `FullCaseMapping` **twice over the whole string** (TITLE and
LOWER directions) and picks per codepoint. Rejected alternatives: per-word
`FullCaseMapping` calls (diverge as above), and the `str.title()` shape (title the
first cased char, leave the rest alone - not R3; leaves a word-final σ in `"ΑΣ"`
and misses the locale dot rows).

## Word-boundary position convention

The engine's break positions are absolute codepoint offsets. The convention,
confirmed by a probe (qor_text_plan_7 step 2) before the driver was written:

- **Position p is the junction before codepoint p** (between p-1 and p); p = N is
  end-of-text. WB3a/WB3b emit sot at 0 and eot at N, so the bounds tile `[0, N)`.
- The driver reads the **final** `BreakFlags` array after `BreakEntireStringUtf32`
  returns, so the engine's emission lag (the sot word break is emitted with a
  one-codepoint lag from the buffered nibble) is irrelevant - only the position
  set matters, and duplicate emissions merge idempotently.

Probe observations (Latin, the engine as shipped):

| Input | N | WORD positions | Words | Titlecase |
|---|---|---|---|---|
| `"a b"` | 3 | 0 1 2 3 | `a`, ` `, `b` | `"A B"` |
| `"ab cd"` | 5 | 0 2 3 5 | `ab`, ` `, `cd` | `"Ab Cd"` |
| `"don't"` | 5 | 0 5 | `don't` | `"Don't"` |
| `"e-mail"` | 6 | 0 1 2 6 | `e`, `-`, `mail` | `"E-Mail"` |

A space breaks on both sides (it is isolated as its own word, which is uncased and
copies verbatim). The apostrophe joins the word (the engine's C3 case
`(ALnep, SQ, ALnep)` is an unbreak), so `"don't"` is one word. The hyphen breaks on
both sides, so `"e-mail"` is three words and titles to `"E-Mail"` - the engine's
hyphen behaviour is recorded here and encoded in the test rather than pre-committed
from UAX #29. No divergence from UAX #29 on Latin text was observed; there is no
official R3 oracle (the UCD auxiliary directory carries WordBreakTest.txt but no
titlecase conformance file), so the suite is hand-written.

## Placement and linkage

The driver lives in `qor_text` (exported, not header-inline) for the same
link-closure reason as `NormalizeCodePoints` (D-5): `qor_error` links `qor_text`
but **not** `qor_unicode` or `qor_textsegment`, and those links are not propagated
to consumers' link interface. An inline driver in `abstractstring.h` that
constructed `UCDFunctions` or called `ShapeBreaking` would force every consumer
calling `ToTitle` to link `qor_unicode` and `qor_textsegment` directly - an
LNK2019 trap. Routing the driver through an exported `qor_text` function keeps the
requirement at `qor_text.lib`, which every consumer already links; `qor_text.dll`
itself links `qor_unicode` and `qor_textsegment` (`text/CMakeLists.txt`), so the
driver's calls resolve. There is no topology change: `qor_text` already linked both
modules; the source list gains `titlecase.cpp`. Do not inline the driver into
`abstractstring.h`.

## Cost

Two mapping passes plus one segmentation pass per call. `FullCaseMapping`
allocates per call (existing behaviour); no caching is introduced. Acceptable for
a string-level API.

## Assumptions

- The input is a decoded codepoint sequence in iteration order; `codepoint_t` is
  `uint32_t`, so the signature matches `DecodedCodePoints` and the full-case
  drivers interchangeably.
- The caller wants a fresh result: `out` is replaced, not appended to.
- CJK codepoints carry no case mappings, so titlecase is the identity over them -
  F is never found and every codepoint lowercases to itself. That is the honest
  limitation; the CJK word dictionaries are B1, out of scope here.
- Idempotence is not guaranteed by R3 in general; the test spot-checks only the
  plain cases.
- The UCD tables are pinned to 18.0.0; re-verify the mappings on a UCD upgrade.