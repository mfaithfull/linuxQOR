# Text-property contract — Script(), Direction() and EastAsianWidths() drivers

Two exported `qor_text` free functions (declared in `textproperties.h`, defined in
`textproperties.cpp`) back the three String-level text-property methods added under
qor_text_plan_9: `AbstractString::Script()` and `AbstractString::Direction()` (A8,
whole-string script and base-direction detection) and `AbstractString::EastAsianWidths()`
(A11, per-codepoint raw East_Asian_Width). A8 consumes the repo's text-property
guesser (`qor::textsegment::ShapeBreaking::GuessTextPropertiesUtf32`, carved out under
qor_text_plan_3 item 3); A11 consumes `qor_unicode`'s property table
(`UCDFunctions::property(cp, EAST_ASIAN_WIDTH)`). No new segmentation surface is added,
no value space changes, and no topology changes — `qor_text` already links
`qor_textsegment` and `qor_unicode` (`text/CMakeLists.txt:33`).

- `GuessTextProperties(script, direction, in)` — the first strong script and first
  strong base direction the break engine reports over a whole codepoint sequence.
- `EastAsianWidths(out, in)` — the raw six-value East_Asian_Width of each codepoint
  in a whole codepoint sequence.

## What it guarantees

- Both drivers use the **replacement contract**: `script`/`direction`/`out` are
  assigned, not appended to; a fresh result needs no caller clearing.
- Empty input yields `DONT_KNOW`/`DONT_KNOW` (A8) and an empty `out` (A11).
- A8 is a **guess, not a resolver** (see the caveat below); A11 is exact per
  codepoint (one property lookup each, no policy baked in).
- The engine and the property table are consumed exactly as shipped; any divergence
  is reported and deferred, not second-guessed here.

## A8 — script and direction detection

`Script()` and `Direction()` both call `GuessTextProperties`, which hands the decoded
codepoints to `ShapeBreaking::GuessTextPropertiesUtf32`. The guesser runs the break
engine and takes the **first** script break and the **first** direction break, stopping
once both are known (`segment/text_properties.cpp:49-51,82-90`), so each call is
O(prefix), not O(n).

**The guesser is mono-script / mono-direction.** `segment/api.h:43-44` records the
caveat: it is *"only valid for mono-script, mono-direction input."* A mixed-script
string reports only its **first strong** script and direction; the rest is not
examined. This is the engine's shipped behaviour — recorded, not fixed.

**`Direction()` is a base-direction guess, not UAX #9.** It is the break engine's
first-strong direction (KBTS-based classification), **not** bidirectional resolution.
`qor_bidi` owns UAX #9 resolution and `qor_text` does not link it
(`text/CMakeLists.txt:33`). The two must not be confused.

**`IsComplex()` is not exposed.** `TS_ScriptIsComplex` reads `TSScriptProperties`, a
shaping-internal table (`shaping/engine/script_shaper.cpp`), and `qor_text` must never
link `qor_textshaping`. There is therefore no String-level `IsComplex()`; it stays a
shaping concern (decision A8-D3). This is an exclusion by hard constraint, not a
deferred task.

**Script vocabulary.** `Script()` returns `TS_script` (`qor::unicode`, the guesser's
native 178-ordinal vocabulary) as-is. Re-typing onto the UCD-faithful
`qor::unicode::script` would be a lossy 178→~100 mapping that drops the Cuneiform
subdivision; consolidation of the two vocabularies stays deferred (qor_text_plan_9 §8).
The per-codepoint script query (`UCDFunctions::script(cp)`) is a **different** surface
and is not A8.

**Direction type (decision A8-D2).** `Direction()` returns the `qor::text_direction_t`
local enum (DONT_KNOW/LTR/RTL), mapped in the driver, so the public header does **not**
pull in `qor_textsegment`'s `definitions.h` — consistent with the recorded preference in
`segmentation.md` (a `qor_text`-local enum keeps segment vocabulary out of consumer
headers). The three-value mirror is a small, accepted wart.

### Guesser probe (qor_text_plan_9 §6; the engine as shipped)

| Input | Script | Direction |
|---|---|---|
| `"Hello"` | LATIN | LTR |
| Arabic `"مرحبا"` | ARABIC | RTL |
| Hebrew `"שלום"` | HEBREW | RTL |
| Greek `"ΑΣ"` | GREEK | LTR |
| Hangul `"한글"` | HANGUL | **DONT_KNOW** |
| CJK `"日本語"` | CJK_IDEOGRAPHIC | **DONT_KNOW** |
| `"42"` (digits only) | DONT_KNOW | **LTR** |
| `"..."` (punctuation only) | DONT_KNOW | DONT_KNOW |
| `""` | DONT_KNOW | DONT_KNOW |
| `"Hello مرحبا"` | LATIN (first strong) | LTR |
| `"مرحبا Hello"` | ARABIC (first strong) | RTL |
| `"Hello世界"` | LATIN (first strong) | LTR |

Observations encoded by the tests:

- **CJK and Hangul report DONT_KNOW direction.** The engine's bidi table maps these
  scripts to a neutral class, so no strong direction is found even though the script is
  detected. The plan anticipated this for CJK; the probe confirmed it and Hangul behaves
  the same way.
- **Digits report DONT_KNOW script but LTR direction.** ASCII digits are script-neutral
  (no script break), but they are EN bidi class and the engine resolves them LTR — so the
  direction guess is LTR, not DONT_KNOW. This corrects the plan's initial
  "DONT_KNOW/DONT_KNOW" expectation for digits; the test encodes the probed behaviour.
- **Mixed strings report the first strong script/direction only** (mono-script caveat).

## A11 — raw East_Asian_Width

`EastAsianWidths()` reads `UCDFunctions::property(cp, EAST_ASIAN_WIDTH)` per codepoint
(the same UCDFunctions idiom `IsWordToken` uses) and maps the ordinal to
`qor::unicode::east_asian_width_t`. It returns the **real six-value property**
(N/Na/W/F/H/A), not the collapsed 1/2-cell model that `eastasian_width()` implements
(`unicode/ucdfunctions.cpp:85-92`). The collapsed model stays unchanged beside it — it
is the deliberate cell-width model the tests assert; the raw access lands beside it
(additive only). No policy is baked in: the caller derives cell width (W/F → 2 cells) or
UAX #11 context resolution (A → W in East Asian context, N otherwise) itself. This is
the raw width source A7's deferred width-aware line fitting consumes (decision A11-D1:
raw typed access now; context resolution is consumer policy).

### The ordinal-space gotcha (must be documented)

The generated table has **two** East_Asian_Width accessors whose ordinals **disagree**:

- `ucd_eaw` (`ucdtables_gen.hh:13183`) — used by the collapsed `eastasian_width()`;
  ordinal space `0=N 1=Na 2=W 3=F 4=A 5=H`, out-of-range default 0=N.
- `ucd_ea` (`ucdtables_gen.hh:13351`) — used by `property(EAST_ASIAN_WIDTH)`; ordinal
  space matching the alphabetical name table `ucd_ea_names = {A,F,H,N,Na,W}`
  (`ucdtables_gen.hh:53938`), out-of-range default 3=N, consistent with UAX #11's
  "not listed ⇒ N".

`property_value_name` indexes the name table directly, so the two spaces are only
self-consistent within their own accessor. The `east_asian_width_t` enum and the driver
map the **`ucd_ea`** space (the one `property()` returns). The probe pinned the real
ordering before the enum was written; the plan did not pre-commit the values.

**`ucd_ea` ordinal space (probe-confirmed): `0=A 1=F 2=H 3=N 4=Na 5=W`.**

### East_Asian_Width probe (qor_text_plan_9 §6)

| Codepoint | `property` ordinal | `property_value_name` | collapsed `eastasian_width()` |
|---|---|---|---|
| U+0000 (control) | 3 | N | 1 |
| U+0020 (space) | 4 | Na | 1 |
| U+0061 (`a`) | 4 | Na | 1 |
| U+00A1 (`¡`) | 0 | A | 1 |
| U+2E80 (radicals) | 5 | W | 2 |
| U+4E00 (CJK) | 5 | W | 2 |
| U+FF21 (`Ａ` fullwidth) | 1 | F | 2 |
| U+FF61 (`｡` halfwidth) | 2 | H | 1 |

The collapsed model still returns 2 for W/F and 1 otherwise — unchanged. The raw
ordinal round-trips through `property_value_name` to the expected name on every probed
case, confirming the `ucd_ea` ordering. U+2E80 turned out to be **assigned** (W), not
unassigned; the N default is instead confirmed by U+0000.

## Enum home (decision A11-D2)

`east_asian_width_t` lives in `qor_unicode`'s `func.h`, beside
`unicode_property_t::EAST_ASIAN_WIDTH` and the other `func.h` value enums
(`case_direction_t`, `case_fold_mode_t`, `normalization_form_t`). `func.h` is already
pulled into `abstractstring.h` via `fullcase.h`, so the String surface gets the enum
with no new include. **No new `qor_unicode` method** is added: `property(cp,
EAST_ASIAN_WIDTH)` is already the raw per-codepoint accessor; the `qor_text` driver maps
ordinal → enum. The D-5 split is honored — `qor_unicode` keeps per-codepoint primitives,
`qor_text` owns string-level drivers.

## Placement and linkage

The drivers live in `qor_text` (exported, not header-inline) for the same link-closure
reason as the segmentation drivers (D-5): `qor_error` links `qor_text` but **not**
`qor_unicode` or `qor_textsegment`, and those links are not propagated to consumers. An
inline driver in `abstractstring.h` calling `ShapeBreaking` or `UCDFunctions` directly
would force every consumer calling `Script()`/`Direction()`/`EastAsianWidths()` to link
those modules — an LNK2019 trap. Routing through exported `qor_text` functions keeps the
requirement at `qor_text.lib`, which every consumer already links; `qor_text.dll` itself
links `qor_textsegment` and `qor_unicode`, so the drivers' calls resolve. The source list
gains `textproperties.cpp` (new TU — regenerate `cmakebuild`). Do not inline the drivers
into `abstractstring.h`.

## A7 gap closed — DisplayWidth() (decision A11-D3)

`qor_text_plan_8a` A7-D1 deferred width-aware `BreakLines(maxWidthCells)` because the
only width source in-tree was the collapsed `eastasian_width()`; recovering the raw
property was named **A11**. A11 lifted that gate, and the gap's remaining piece — the
cell-width/display-width policy model — is now delivered as `AbstractString::DisplayWidth()`
(decision A11-D3, previously deferred): it sums the per-codepoint cell widths from the raw
East_Asian_Width property, counting **Wide and Fullwidth as 2 cells and everything else
(Neutral, Narrow, Halfwidth, Ambiguous) as 1** — the standard monospace cell model, matching
the collapsed `eastasian_width()` model. Ambiguous collapses to 1 here; UAX #11 context
resolution (A -> W in an East Asian context) stays consumer policy, not baked in. Empty
string yields 0.

`DisplayWidth()` is a String-surface reduction over the `EastAsianWidths` driver, not a new
`textproperties.h` driver — the cell policy is a one-line W/F test in `abstractstring.h`, so
no new TU and no `cmakebuild` regeneration. It is the measurement the future width-aware line
fitting consumes; the greedy fitting itself (`BreakLines(maxWidthCells)`) remains a separate
future item — a cell-width model with no font metrics is a layout concern, not a
string-library primitive.

## Cost

A8: one guesser pass per call, O(prefix) via the early exit. A11: one property lookup per
codepoint, O(n). No caching is introduced. Acceptable for a string-level API.

## Assumptions

- The input is a decoded codepoint sequence in iteration order.
- The caller wants a fresh result: `script`/`direction`/`out` are replaced.
- The guesser and the property table are consumed as shipped; divergence on any script is
  an engine/table behaviour to report and defer.
- A8 is valid for mono-script/mono-direction input; mixed-script strings report only the
  first strong script/direction (documented caveat, not a bug to fix here).