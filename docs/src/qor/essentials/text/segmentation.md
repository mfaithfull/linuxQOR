# Segmentation contract — Words(), BreakLines() and Graphemes() drivers

Four exported `qor_text` free functions (declared in `segmentation.h`, defined in
`segmentation.cpp`) back the three String-level segmentation methods added under
qor_text_plan_8a and qor_text_plan_8b: `AbstractString::Words()` (A6, UAX #29 word
segmentation), `AbstractString::BreakLines()` (A7, UAX #14 line-break segmentation)
and `AbstractString::Graphemes()` (A5, UAX #29 grapheme segmentation). All consume
the repo's break engine (`qor::textsegment::ShapeBreaking`, carved out under
qor_text_plan_3 item 3); no new segmentation surface is added and no topology
changes — `qor_text` already links `qor_textsegment`.

- `WordBreakPositions(out, in)` — the UAX #29 word-boundary positions of a whole
  codepoint sequence.
- `LineBreakPositions(out, in)` — the UAX #14 line-break positions (soft + hard,
  kinsoku style NORMAL) of a whole codepoint sequence.
- `GraphemeBreakPositions(out, in)` — the UAX #29 grapheme-boundary positions of a
  whole codepoint sequence; a grapheme is a visual unit and may span several
  codepoints.
- `IsWordToken(in, start, end)` — true when `[start, end)` carries at least one
  letter or digit; the `Words()` filter (decision A6-D1).

## What it guarantees

- `out` is assigned (replacement contract, matching `NormalizeCodePoints`); a
  fresh result needs no caller clearing.
- Empty input yields an empty `out` (the engine emits nothing for empty input).
- The returned bounds tile `[0, N)` exactly: `out[0] == 0`, `out.back() == N`,
  strictly ascending, unique by construction (ascending iteration over the
  position-indexed flag array). Token k is `[bounds[k], bounds[k+1])`.
- Word boundaries and line breaks are consumed exactly as the engine emits them.
  Engine conformance gaps are reported and deferred, not second-guessed here
  (the engine was delivered and tested under items 3/6).

## Position convention

Position *p* is the junction **before** codepoint *p*; *p* = N is end-of-text.
This is the convention A2 confirmed for the WORD flag (titlecase.md); the LINE
flag was re-probed for this round (qor_text_plan_8a step 1) and follows the same
convention, with two engine-specific differences:

- **The LINE flag never emits sot at position 0** (the WORD flag does). It always
  emits eot at N, as SOFT (the hard eot break needs the
  `END_OF_TEXT_GENERATES_HARD_LINE_BREAK` config flag, which the drivers do not
  set). `LineBreakPositions` therefore **prepends 0** so the bounds tile `[0, N)`
  and the leading segment survives; without it the segment up to the first
  opportunity would be dropped. Defensive: append N if the eot break is missing
  (cannot happen with the current engine).
- **Hard breaks land after the terminator**: LF, CR+LF (one break for the pair),
  U+2028 and U+2029 stay with the preceding segment — `"one\n"` + `"two"`, not
  `"one"` + `"two"`. Soft breaks are the indirect opportunities: after the last
  space (UAX #14 LD9), after a hyphen (not before it), between East Asian
  codepoints, ...

The GRAPHEME flag was probed for qor_text_plan_8b (step 1) and follows the same
convention, tiling `[0, N)` **like the WORD flag, not like LINE**: it emits sot at
position 0 and eot at position N, so `GraphemeBreakPositions` needs no prepended 0
(its defensive branch only fires if 0/N are missing, which the engine does not
allow). A grapheme boundary at *p* means codepoint *p* starts a new visual unit.

Probe observations (the engine as shipped; Latin behaviour is UAX #14-consistent
on every probed case — break after the last space, break after HY not before,
CR×LF as one break, no break inside `"don't"`):

| Input | N | WORD positions | WORD segments |
|---|---|---|---|
| `"a b"` | 3 | 0 1 2 3 | `a`, `" "`, `b` |
| `"ab cd"` | 5 | 0 2 3 5 | `ab`, `" "`, `cd` |
| `"don't"` | 5 | 0 5 | `don't` |
| `"e-mail"` | 6 | 0 1 2 6 | `e`, `-`, `mail` |
| `"42 apples"` | 9 | 0 2 3 9 | `42`, `" "`, `apples` |
| `"Hello, world!"` | 13 | 0 5 6 7 12 13 | `Hello`, `,`, `" "`, `world`, `!` |
| `"..."` | 3 | 0 1 2 3 | `.`, `.`, `.` |
| `""` | 0 | — | — |
| `"日本語"` | 3 | 0 1 2 3 | `日`, `本`, `語` (per-codepoint) |
| `"日本語のテスト"` | 7 | 0 1 2 3 4 7 | `日`, `本`, `語`, `の`, `テスト` |
| `"한글"` | 2 | 0 2 | `한글` (syllables glue) |

| Input | N | LINE positions | Segments (0 prepended) |
|---|---|---|---|
| `"a b"`+LF+`"c"` | 5 | 2 4 5 | `"a "`, `"b\n"`, `"c"` |
| `"hello world"` | 11 | 6 11 | `"hello "`, `"world"` |
| `"line"`+U+2028+`"next"` | 9 | 5 9 | `"line\u2028"`, `"next"` |
| `"one"`+LF+`"two"` | 7 | 4 7 | `"one\n"`, `"two"` |
| `"nospacehere"` | 11 | 11 | `"nospacehere"` |
| `"a"`+CR+LF+`"b"` | 4 | 3 4 | `"a\r\n"`, `"b"` |
| `"日本語のテスト"` | 7 | 1 2 3 4 5 6 7 | per-codepoint |
| `""` | 0 | — | — |

Katakana runs (`テスト`, engine word-break class KA) glue into one segment
because the engine's C2 case `(KA, KA)` is an unbreak; ideographs (`日本語の`,
class Onep) break per-codepoint. Both are the engine's shipped behaviour,
recorded not fixed — part of the CJK limitation below.

Grapheme probe (qor_text_plan_8b step 1; the engine as shipped):

| Input | N | GRAPHEME positions | Clusters |
|---|---|---|---|
| `"e"` + U+0301 | 2 | 0 2 | `eé` (combining mark glues) |
| `"a"` + U+0301 + `"b"` | 3 | 0 2 3 | `aé`, `b` |
| U+1F468 + ZWJ + U+1F469 | 3 | 0 3 | one cluster (GB11 ZWJ extends) |
| U+1F1E6 + U+1F1E7 (flag) | 2 | 0 2 | one cluster (GB9/GB9a RI pair) |
| U+1F44D + U+1F3FB (skin tone) | 2 | 0 2 | one cluster |
| `"a"` CR LF `"b"` | 4 | 0 1 3 4 | `a`, `\r\n`, `b` (GB2 CR × LF) |
| `"日本語"` | 3 | 0 1 2 3 | per-codepoint |
| `"한글"` (precomposed) | 2 | 0 1 2 | each syllable its own cluster |
| Hangul L+V+T Jamo (U+1100 U+1161 U+11AB) | 3 | 0 3 | one cluster (GB3 L × V, GB4 LV × T) |
| `""` | 0 | — | — |

## Graphemes() — cluster fidelity (decision A5-D1)

`Graphemes()` returns the UAX #29 grapheme clusters of the string — the visual
units between grapheme boundaries — through `GraphemeBreakPositions`. Unlike
`Words()` there is **no token filtering**: a grapheme is a visual unit, not a
"word", so whitespace, punctuation and control runs are returned as-is (the direct
analog of `BreakLines()`, which also returns every segment). A cluster may span
several codepoints, so each returned `ImplT` encodes all of its codepoints.

**Grapheme clustering is script-independent**, so it does **not** carry A6's CJK
word-dictionary limitation: CJK ideographs are each their own cluster (correct),
and pre-composed Hangul syllables are each one cluster. The honest-limitation
stance applies only to any conformance gap a probe reveals, not to a dictionary
gap.

**CR + LF is one cluster** (UAX #29 GB2 `CR × LF`): `"a\r\nb"` is
`{"a", "\r\n", "b"}`, three clusters, not four. This corrects the plan's initial
"CR and LF are each their own cluster" guess — the probe (qor_text_plan_8b step 1)
caught it, and the test encodes the probed behaviour.

## IsWordToken — the Words() filter (decision A6-D1)

UAX #29 word segmentation does not produce "words" in the ordinary sense: the
raw segments include the whitespace and punctuation runs (the probe table above
shows `" "` and `-` as segments). `Words()` returns the **letter/digit-bearing**
tokens — the segments for which `IsWordToken` is true — dropping the rest. That
matches the method name and is consistent with `Tokenize` already dropping empty
fields. The rejected alternative — returning every raw UAX #29 segment — surfaces
`" "` and `"-"` as words, which is not what a caller asking for `Words()` expects.

**Letter signal: the Alphabetic derived property, not General_Category L\*.**
The plan specified `general_category` L\*/Nd, but the repo's
`unicode/ucd/UnicodeData.txt` is **trimmed**: the large blocks — CJK Unified
Ideographs and all extensions (4E00..9FFF, 3400..4DBF, 20000..33479), Hangul
Syllables (AC00..D7A3), Tangut, Jurchen, Seal characters — carry only
First/Last sentinel rows, so `general_category` reads Cn (2) for most codepoints
inside them (probe-verified: 65E5, 4E8C, D55C, AE00, AC01, 3401 all Cn; only the
sentinel rows themselves carry a category). A gc-only filter would drop whole
scripts from `Words()` — `Words("日本語")` and `Words("한글")` would be empty,
contradicting the per-codepoint CJK behaviour this contract documents. The
`Alphabetic` property (DerivedCoreProperties.txt, range-based) is complete for
those blocks (`3400..4DBF`, `4E00..A014`, `AC00..D7A3` ranges) and is a superset
of L\* (it adds Nl letter numbers and Other_Alphabetic). Digits stay Nd via
`general_category`; no digit block is trimmed. Restoring the full
UnicodeData.txt is a data-resource follow-up (the B4 family), not this round.

## CJK limitation (A6, must be documented)

Without the **B1** dictionaries the WB machine has no CJK word segmentation, so
CJK ideographs come back **per-codepoint** (each ideograph its own token) rather
than as multi-character words: `Words("日本語")` → `{"日","本","語"}`. Hangul
syllables glue into one segment per run (`Words("한글")` → `{"한글"}`). `Words()`
is therefore **wrong for CJK** until B1 lands — the same honest-limitation stance
A2 took for CJK titlecase. This applies to `Words()`, not to the engine or the
drivers.

## A7 scope — segmentation now, width-aware deferred (decision A7-D1)

`BreakLines()` is the UAX #14 **line-break segmentation** — the segments between
break opportunities (soft + hard), kinsoku-aware at the NORMAL style. True
**width-aware fitting** (greedy lines filled to a maximum width) is out of scope:
it needs a per-codepoint width source, and the only width source in-tree is the
collapsed `eastasian_width()` (1/2 cells); recovering the raw
`EAST_ASIAN_WIDTH` property is **A11**, a separate unlanded item. A cell-width
model is a monospace approximation with no font metrics behind it — a layout
concern, not a string-library primitive. Exposing the STRICT/LOOSE kinsoku styles
at the String level (`BreakLines(style)`, a `qor_text`-local enum so the public
header does not pull in `qor_textsegment` types) is a natural follow-up, not this
round.

## Placement and linkage

The drivers live in `qor_text` (exported, not header-inline) for the same
link-closure reason as `NormalizeCodePoints` and `TitleCaseMapping` (D-5):
`qor_error` links `qor_text` but **not** `qor_unicode` or `qor_textsegment`, and
those links are not propagated to consumers. An inline driver in
`abstractstring.h` calling `ShapeBreaking` or `UCDFunctions` directly would force
every consumer calling `Words()`/`BreakLines()` to link `qor_textsegment` and
`qor_unicode` — an LNK2019 trap. Routing through exported `qor_text` functions
keeps the requirement at `qor_text.lib`, which every consumer already links;
`qor_text.dll` itself links `qor_textsegment` and `qor_unicode`, so the drivers'
calls resolve. The source list gains `segmentation.cpp` (new TU — regenerate
`cmakebuild`). Do not inline the drivers into `abstractstring.h`.

## Cost

One segmentation pass per call; `Words()` adds a per-token property scan
(Alphabetic + gc per codepoint). No caching is introduced. Acceptable for a
string-level API.

## Assumptions

- The input is a decoded codepoint sequence in iteration order; the bounds are
  codepoint offsets.
- The caller wants a fresh result: `out` is replaced, not appended to.
- The engine is consumed as shipped; divergence from UAX #14/#29 on any script is
  an engine conformance gap to report and defer.
- The UCD tables are pinned to 18.0.0; the trimmed UnicodeData.txt limitation is
  recorded above and affects any gc-based feature, not just these drivers.