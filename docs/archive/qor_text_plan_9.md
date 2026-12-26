# Implementation plan — Script/direction detection (A8) and raw East_Asian_Width (A11) in `qor_text`

Source: `docs/qor_text_opportunities.md` §3 rows **A8** (line 90) and **A11** (line 93). The owner
has decided to batch these two: both are String-level Unicode text-property access, both consume
machinery that already exists below `qor_text`, and both land as exported `qor_text` drivers in one
new TU. Date: 23 Dec 2026.

The two rows (§3):

- **A8** (line 90): *"Script / direction detection at String level | `GuessTextProperties*` (moves
  with `segment/`); `TS_ScriptDirection`/`TS_ScriptIsComplex` live in `engine/script_shaper.cpp:57,69`,
  `TS_ScriptTagToScript` in `engine/pipeline.cpp:523` | Nothing in `qor_text` | **Q-1/Q-7 accepted:**
  the script types move unmodified to `qor_unicode`; `TS_ScriptDirection` lands in `qor_textsegment`
  beside `TS_direction`. No new resources needed."*
- **A11** (line 93): *"Raw East_Asian_Width access | Ordinal reachable via
  `property(cp, EAST_ASIAN_WIDTH)` | `eastasian_width()` collapses N/Na/A/H to 1/2 cells
  (`ucdfunctions.cpp:85-92`); callers cannot recover the property | None. Add a raw accessor or a
  context-aware overload. Matters for A7 and UI width."*

**Line references are stale and re-located here by name** (the shaping engine was restructured by the
`qor_textsegment` carve and the script-vocabulary move, so the opportunities doc's refs predate both):

- `TS_GuessTextProperties{,Utf32,Utf8}` now live in **`segment/text_properties.cpp:36-116`** (moved
  with `segment/` per D-1), exported at `segment/api.h:45-47` and wrapped by
  `ShapeBreaking::GuessTextProperties*` (`segment/interface/shape_breaking.h:37-39`).
- `TS_ScriptDirection` moved out of shaping to **`segment/text_properties.cpp:119-123`** (Q-7
  executed), exported at `segment/api.h:64`. `TS_ScriptIsComplex` **stayed in shaping** at
  `shaping/engine/script_shaper.cpp:57-67` — it reads `TSScriptProperties`
  (`shaping/engine/pipeline.cpp:341`, declared `pipeline.h:401`), a shaping-internal table.
- `TS_ScriptTagToScript` moved to **`qor_unicode`** (`unicode/scripts_ts.cpp:10`, declared
  `unicode/scripts_ts.h:382`) per Q-1; `shaping/definitions.h:45` and `shaping/api.h:37-39,48`
  re-export it.
- `eastasian_width()`'s collapse is confirmed at **`unicode/ucdfunctions.cpp:85-92`**; the raw ordinal
  is reachable via `property(cp, EAST_ASIAN_WIDTH)` (`unicode/ucdfunctions.h:38`,
  `unicode/func.h:102`, dispatch `unicode/ucdtables_gen.hh:53978`).

Predecessors: §7 items 1-9 delivered — `qor_codec` (`bed4ade0`), script vocabulary → `qor_unicode`
(`b9071464`, `qor_text_plan_2.md`), the `qor_textsegment` carve (`5426ce08`, `qor_text_plan_3.md`),
`qor_bidi` (`ea424dec`, `qor_text_plan_4.md`), A1+A3+A4 (`f42548bb`, `qor_text_plan_5.md`), A14
sentence segmentation (`bb2466bb`, `qor_text_plan_6.md`), A2 titlecase (`de516fd3`,
`qor_text_plan_7.md`), A6+A7 (`qor_text_plan_8a.md`), A5 (`qor_text_plan_8b.md`), B4 conformance data
(landed with A3/A4). A8 consumes the guesser from the carve through the already-exported
`qor::textsegment::ShapeBreaking`; A11 consumes `qor_unicode`'s property table, which `qor_text`
already links. Neither adds a segmentation surface and neither changes topology —
`qor_text` already links `qor_textsegment`, `qor_unicode` and `qor_codec`
(`text/CMakeLists.txt:33`).

Successor: **A7's deferred width-aware line fitting** (decision A7-D1 in `qor_text_plan_8a.md` was
explicitly A11-gated; A11 lifts that gate — the fitting itself remains a separate future item). §7
item 10 (D hygiene) and item 11 (B1/B2/B3/B5/B6/B7) remain. **Explicitly deferred / out of scope
here:** A9 (codepage completeness — large, separate, preconditions), A10 (transcode best-fit — owner
needs more understanding), A12 (character-name lookup — deferred), A13 (variation sequences —
  deferred). None is touched by this plan.

**Delivery record (23 Dec 2026).** Decisions accepted as recommended: **A8-D1** (`Script()` +
`Direction()` getters backed by one driver; the optional combined method was not added), **A8-D2**
(the `qor::text_direction_t` local enum mapped in the driver, keeping `segment/definitions.h` out of
the public header), **A8-D3** (no String-level `IsComplex()` — shaping-internal, `qor_text` must not
link `qor_textshaping`), **A11-D1** (raw typed access now; context resolution deferred to consumers),
**A11-D2** (`east_asian_width_t` in `qor_unicode` `func.h`; no new `qor_unicode` method), **A11-D3**
(`CellWidth()`/`DisplayWidth()` deferred). The §6 probes settled both empirical unknowns before the
drivers were written. Guesser: latin→LATIN/LTR, arabic→ARABIC/RTL, hebrew→HEBREW/RTL,
greek→GREEK/LTR; **CJK and Hangul report their script but DONT_KNOW direction** (the engine's bidi
table maps them to a neutral class); **digits report DONT_KNOW script but LTR direction** (EN class —
corrected the plan's DONT_KNOW/DONT_KNOW expectation for digits); punctuation/empty→DONT_KNOW/
DONT_KNOW; mixed strings report the first strong script only (mono-script caveat confirmed). EAW: the
`ucd_ea` ordinal space is **0=A 1=F 2=H 3=N 4=Na 5=W** (probe-pinned before the enum was written), and
the collapsed `eastasian_width()` is unchanged (2 for W/F, else 1); U+2E80 turned out assigned (W), so
the N default is confirmed by U+0000 instead. Implemented and verified: new `textproperties.h`/`.cpp`
driver TU (+ `cmakebuild` regeneration), `east_asian_width_t` in `func.h`, `Script()`/`Direction()`/
`EastAsianWidths()` in `abstractstring.h`, eight new `test_utf8string.cpp` cases green, full suite
`[OK](1062/1062)`, exit 0. A7's width-aware fitting is unblocked (the A11 gate is lifted); the
follow-up `DisplayWidth()` (A11-D3, delivered the same day — a String-surface cell-width reduction
over `EastAsianWidths`, W/F→2 else 1) closes the A7 width-aware fitting gap, and the greedy fitting
itself remains a separate future item.

---

## 1. Goal

Expose String-level Unicode text-property access on `AbstractString`, in two additive families:

- **A8 — script and direction detection.** Whole-string script and base-direction detection via the
  repo's text-property guesser (`qor::textsegment::ShapeBreaking::GuessTextPropertiesUtf32`), through
  a new exported `qor_text` driver and String methods. `Script()` reports the first strong script
  (`TS_script`); `Direction()` reports the first strong base direction.
- **A11 — raw East_Asian_Width.** Per-codepoint raw East_Asian_Width access via `qor_unicode`'s
  property table, through a new exported `qor_text` driver and a String method, exposing the real
  six-value property (N/Na/W/F/A/H) instead of the collapsed 1/2-cell model. This **unblocks A7's
  deferred width-aware line fitting** (A7-D1 was A11-gated) and serves UI width.

Both are **additive**: no value-space change, no module move, no topology change, no existing
signature gains a parameter, and the existing collapsed `eastasian_width()` (a deliberate, tested
cell-width model — `test_unicode_functions.cpp:78-81`) stays unchanged beside the new raw access.
Every existing call site compiles unchanged.

## 2. The challenge — why these two batch, and what each carries

**Why batched.** A8 and A11 are the same shape of work: String-level access to a Unicode text
property that already exists below `qor_text` but is not exposed on the String surface. Both reduce
to "decode to codepoints, hand the sequence to an exported `qor_text` driver that consumes a lower
module, return the result" — the exact pattern `Words()`/`BreakLines()`/`Graphemes()`/`Normalize`
established. They share one driver TU (§3), so batching costs one new TU, one `cmakebuild`
regeneration, and one contract doc rather than two of each. The String surface gains a coherent
text-property trio — **script, direction, width** — all reachable through `qor_text` alone, with no
consumer forced to link `qor_textsegment` or `qor_unicode` directly.

**What A8 carries.**

- *The guesser is a guess, not a resolver.* `TS_GuessTextProperties` runs the break engine and takes
  the **first** script break and the **first** direction break, stopping once both are known
  (`segment/text_properties.cpp:49-51,82-90`). `segment/api.h:43-44` and
  `docs/src/qor/essentials/text/segment/text_properties.md:18` both record the caveat: *"only valid
  for mono-script, mono-direction input."* A mixed-script string reports only its first strong
  script. This is the engine's shipped behaviour; the plan records it, does not "fix" it.
- *`Direction()` is a base-direction guess, not UAX #9.* It is the break engine's first-strong
  direction (KBTS-based classification), **not** bidirectional resolution — `qor_bidi` owns UAX #9
  resolution (`systemPatterns.md` item 9) and `qor_text` does not link `qor_bidi`
  (`text/CMakeLists.txt:33`). The distinction must be documented so the two are not confused.
- *`IsComplex()` is out of reach.* `TS_ScriptIsComplex` (`shaping/engine/script_shaper.cpp:57-67`)
  reads `TSScriptProperties`, a shaping-internal table. `qor_text` must **never** link
  `qor_textshaping` (§1 hard constraint, line 54), so there is no String-level `IsComplex()`. It
  stays a shaping concern. Recorded, not deferred-as-a-task.
- *Two script vocabularies coexist (Q-1).* `TS_script` (178 ordinals, `unicode/scripts_ts.h:198-380`)
  and the UCD-faithful `qor::unicode::script` (`unicode/scripts.h:29`, tag-valued, one CUNEIFORM)
  live side by side in `qor_unicode`; consolidation is deferred (§8, lines 298-300). A8 exposes
  `TS_script` — the guesser's native output vocabulary — because re-typing onto `qor::unicode::script`
  would be a lossy 178→~100 mapping that drops the Cuneiform subdivision. The per-codepoint script
  query (`UCDFunctions::script(cp)`, the `ScriptOf` named in `abstractstring.md:210-215`) is a
  *different* surface and is not A8.

**What A11 carries.**

- *The row overstates the gap.* "Callers cannot recover the property" is not quite true — the raw
  ordinal is already reachable via `property(cp, EAST_ASIAN_WIDTH)` (`unicode/func.h:102`). What is
  genuinely missing is a **typed, named** value (today only a `uint32_t` ordinal plus a name-string
  via `property_value_name`) and any String-level reach. The deliverable is therefore ergonomics,
  not new data.
- *Two ordinal spaces disagree — a real gotcha.* The generated table has two East_Asian_Width
  accessors: `ucd_eaw` (`ucdtables_gen.hh:13183-13187`, used by the collapsed `eastasian_width()`,
  ordinal space **0=N 1=Na 2=W 3=F 4=A 5=H** per the comment at `ucdfunctions.cpp:87-89`, out-of-range
  default 0=N) and `ucd_ea` (`ucdtables_gen.hh:13351-13355`, used by `property(EAST_ASIAN_WIDTH)`,
  ordinal space matching the alphabetical name table `ucd_ea_names = {A,F,H,N,Na,W}`
  (`ucdtables_gen.hh:53938-53941`) — inferred **0=A 1=F 2=H 3=N 4=Na 5=W**, out-of-range default 3=N,
  consistent with UAX #11's "not listed ⇒ N"). `property_value_name` indexes the name table directly
  (`ucdtables_gen.hh:54086-54087`), so the two spaces are only self-consistent within their own
  accessor. **The probe (§6) pins the real ordering before the accessor is written**; the plan does
  not pre-commit the enum values.
- *Additive only.* The collapsed `eastasian_width()` stays — it is the deliberate cell-width model
  the tests assert (`test_unicode_functions.cpp:78-81`). The raw access lands beside it.
- *It unblocks A7.* `qor_text_plan_8a.md` A7-D1 deferred width-aware `BreakLines(maxWidthCells)`
  because "the only width source in-tree is the collapsed `eastasian_width()`"; recovering the raw
  property was named as **A11**. A11 removes that gate. The fitting itself (a cell-width model with
  no font metrics — a layout concern) remains a separate future item, not this round.

## 3. Shared machinery — one new exported driver TU in `qor_text`

Both features follow the link-closure rule A2, D-5, A6/A7 and A5 established
(`segmentation.md:179-191`, `systemPatterns.md` item 10): `qor_error` links `qor_text` but **not**
`qor_unicode` or `qor_textsegment`, and those links are not propagated to consumers. A header-inline
helper in `abstractstring.h` calling `ShapeBreaking` or `UCDFunctions` directly would force every
consumer calling the new methods to link those modules — an LNK2019 trap. Routing through exported
`qor_text` free functions keeps the requirement at `qor_text.lib`, which every consumer already
links; `qor_text.dll` itself links `qor_textsegment` and `qor_unicode`, so the drivers' calls
resolve.

**One new file pair**, `textproperties.h`/`textproperties.cpp` at the top level of `essentials/text`,
mirroring `normalize.h`/`titlecase.h`/`segmentation.h`. Both drivers live here — they are the same
concern (String-level text-property exposure) and sharing one TU means one `cmakebuild`
regeneration and one contract doc. (Name note: distinct from the engine-side
`segment/text_properties.cpp`, which is the guesser this driver consumes.)

```cpp
// textproperties.h
// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/textproperties.md

#ifndef QOR_PP_H_TEXT_TEXTPROPERTIES
#define QOR_PP_H_TEXT_TEXTPROPERTIES

#include "src/configuration/configuration.h"
#include "src/qor/essentials/text/unicode/scripts_ts.h"
#include "src/qor/essentials/text/unicode/func.h"
#include <vector>

namespace qor{

    //Base-direction guess result (A8). Mirrors qor::textsegment::TS_direction's
    //three values without pulling segment/definitions.h into the public header
    //(decision A8-D2). Contract: textproperties.md.
    enum class text_direction_t
    {
        DONT_KNOW,
        LTR,
        RTL
    };

    //Whole-string script and base-direction detection: the first strong script
    //and first strong direction the break engine reports, stopping once both are
    //known. DONT_KNOW when no strong script/direction is found (empty, digits-only,
    //punctuation-only). Mono-script/mono-direction caveat: textproperties.md.
    qor_pp_module_interface(QOR_TEXT) void GuessTextProperties(
        qor::unicode::TS_script& script,
        text_direction_t& direction,
        const std::vector<uint32_t>& in);

    //Per-codepoint raw East_Asian_Width (A11): the real six-value property, not
    //the collapsed 1/2-cell model. out[i] is the width of in[i]. Replacement
    //contract. Contract: textproperties.md.
    qor_pp_module_interface(QOR_TEXT) void EastAsianWidths(
        std::vector<qor::unicode::east_asian_width_t>& out,
        const std::vector<uint32_t>& in);

}//qor

#endif//QOR_PP_H_TEXT_TEXTPROPERTIES
```

`textproperties.cpp` includes `segment/interface/shape_breaking.h` (the guesser) and
`unicode/ucdfunctions.h` + `unicode/unicodeproperty.h` (the property table).

**`GuessTextProperties` driver.** Mirror the existing drivers' UTF-32 idiom
(`segmentation.cpp:29-35`): call `ShapeBreaking::GuessTextPropertiesUtf32` with
`reinterpret_cast<const int*>(in.data())` and `static_cast<int>(in.size())`, passing the two
out-params. Empty `in` → both results `DONT_KNOW`. The guesser early-exits at the first strong
script/direction (`segment/text_properties.cpp:49-51`), so the call is O(prefix), not O(n). Map the
engine's `TS_direction` to `qor::text_direction_t` (a three-value switch) if decision A8-D2 takes the
local-enum option; otherwise pass `TS_direction` through.

**`EastAsianWidths` driver.** For each codepoint, read `UCDFunctions::property(cp, EAST_ASIAN_WIDTH)`
(the same idiom `IsWordToken` uses — `segmentation.cpp:184-196`) and map the ordinal to
`qor::unicode::east_asian_width_t` per the probe-pinned ordering. `out` is assigned (replacement
contract, matching `NormalizeCodePoints`/`WordBreakPositions`); empty `in` → empty `out`. Cost: one
property lookup per codepoint; no caching.

**The enum (`east_asian_width_t`) lands in `qor_unicode`'s `func.h`** (decision A11-D2, recommended):
the property's value type belongs with the data, beside `unicode_property_t::EAST_ASIAN_WIDTH`
(`unicode/unicodeproperty.h:34`) and the other `func.h` value enums (`case_direction_t`,
`case_fold_mode_t`, `normalization_form_t` — `func.h:27-50`, modern `enum class` style). `func.h` is
already pulled into `abstractstring.h` via `fullcase.h` (`abstractstring.h:17` → `fullcase.h:11`), so
the String surface gets the enum with no new include. No new `qor_unicode` *method* is added:
`property(cp, EAST_ASIAN_WIDTH)` is already the raw per-codepoint accessor the A11 row names, and a
second accessor wrapping it would be redundant surface (the D-5 split — `qor_unicode` keeps
per-codepoint primitives, `qor_text` owns string-level drivers — is honored). The alternative
(a dedicated typed accessor on `UCDFunctions`, non-virtual like the collation accessors at
`ucdfunctions.h:50-56`) is flagged in §5.

**New TU.** `text/CMakeLists.txt`'s source list (`:11-17`) gains `textproperties.cpp`; regenerate
`cmakebuild` (`techContext.md:22-24`) — a stale tree surfaces as LNK2019.

## 4. The String surfaces

### 4.1 A8 — `Script()` / `Direction()` (and the combined guess)

Beside the segmentation methods (`abstractstring.h:625-703`); CRTP inheritance covers all
specialisations (UTF8/UTF16/UCS2/UCS4) from one implementation. Add
`#include "src/qor/essentials/text/textproperties.h"`.

```cpp
qor::unicode::TS_script Script() const
{
    const std::vector<uint32_t> codePoints = DecodedCodePoints();
    qor::unicode::TS_script script = qor::unicode::QOR_PP_TS_SCRIPT_DONT_KNOW;
    qor::text_direction_t direction = qor::text_direction_t::DONT_KNOW;
    qor::GuessTextProperties(script, direction, codePoints);
    return script;
}

qor::text_direction_t Direction() const
{
    const std::vector<uint32_t> codePoints = DecodedCodePoints();
    qor::unicode::TS_script script = qor::unicode::QOR_PP_TS_SCRIPT_DONT_KNOW;
    qor::text_direction_t direction = qor::text_direction_t::DONT_KNOW;
    qor::GuessTextProperties(script, direction, codePoints);
    return direction;
}
```

Each getter calls the driver and takes one value; the guesser's early exit makes each cheap. A caller
wanting both at once calls the exported driver directly (one pass). Optionally a combined
`void GuessTextProperties(qor::unicode::TS_script&, qor::text_direction_t&) const` method can be
added for the faithful one-pass shape (decision A8-D1).

**Type exposure (decision A8-D2).** `Script()` returns `TS_script` as-is — `scripts_ts.h` is
`qor_unicode`, and `abstractstring.h` already includes `qor_unicode` headers, so no new module's
vocabulary enters the header and no lossy mapping is introduced. `Direction()` returns the
`qor::text_direction_t` local enum (recommended) so the public header does **not** pull in
`qor_textsegment`'s `definitions.h` — honoring the recorded preference in `segmentation.md:174-177`
("a `qor_text`-local enum so the public header does not pull in `qor_textsegment` types"). The
alternative — exposing `TS_direction` as-is — reuses the existing direction vocabulary (no mirror) but
drags `segment/definitions.h` (437 lines of break/line/bidi vocabulary) into every consumer's header.
The three-value mirror is a small wart, consistent with the repo's accepted-wart stance (the two
script vocabularies already coexist). Owner confirms.

**`IsComplex()` is not exposed** — shaping-internal (`TS_ScriptIsComplex` reads `TSScriptProperties`),
and `qor_text` must not link `qor_textshaping`. Recorded in §2 and in the docs.

**Mono-script caveat (must be documented).** Mixed-script strings report only the first strong
script; all-digits/punctuation/empty strings report `DONT_KNOW`. This is the guesser's shipped
behaviour (`segment/api.h:43-44`), recorded not fixed.

### 4.2 A11 — `EastAsianWidths()`

```cpp
std::vector<qor::unicode::east_asian_width_t> EastAsianWidths() const
{
    const std::vector<uint32_t> codePoints = DecodedCodePoints();
    std::vector<qor::unicode::east_asian_width_t> widths;
    qor::EastAsianWidths(widths, codePoints);
    return widths;
}
```

Per-codepoint raw widths, no policy baked in: the caller derives cell width (W/F → 2 cells) or
context-aware resolution (UAX #11: A → W in East Asian context, N otherwise) itself. This is the raw
access the A11 row asks for, and the width source A7's future fitting consumes. Empty string → empty
vector. A `CellWidth()`/`DisplayWidth()` sum convenience is flagged in §5 (A11-D3) but **not**
recommended this round — it bakes in the collapse policy, which belongs with consumers and A7's
fitting.

**Connection to A7.** `qor_text_plan_8a.md` A7-D1 deferred width-aware `BreakLines(maxWidthCells)`
gated on A11; `segmentation.md:165-177` and `abstractstring.md:141-143` record the gate. A11 lifts
it: the future fitting will sum/consult `EastAsianWidths()` (or a dedicated cell-width helper built
on it) to fill lines to a target width. The fitting remains a separate item — a cell-width model is a
monospace approximation with no font metrics, a layout concern.

## 5. Decisions to confirm before implementing

- **A8-D1 — surface shape.** (a) Recommended: `Script()` + `Direction()` getters backed by one
  driver that fills both (early exit makes each getter cheap); optional combined
  `GuessTextProperties(script, direction)` method for the one-pass shape. (b) Combined method only.
  (c) Both. Recommended: (a).
- **A8-D2 — direction type exposure.** (a) Recommended: `qor::text_direction_t` local enum (DONT_KNOW/
  LTR/RTL), mapped in the driver — keeps `segment/definitions.h` out of the public header per
  `segmentation.md:174-177`; small three-value mirror. (b) Expose `TS_direction` as-is — reuses the
  existing vocabulary, no mirror, but pulls segment vocabulary into every consumer's header.
  Recommended: (a). `Script()` exposes `TS_script` as-is either way (178 values make a local mirror
  impractical; `qor_unicode` is already a header dependency).
- **A8-D3 — `IsComplex()`.** Not exposed (shaping-internal; `qor_text` must not link
  `qor_textshaping`). Recorded, not a task. Confirm the exclusion stands.
- **A11-D1 — raw access vs context-aware overload.** (a) Recommended: raw typed access now (the
  faithful gap-closer; the collapse loses information, the raw accessor restores it). (b) Context-aware
  overload (UAX #11 A → W/N) now. Recommended: (a) — context resolution is a consumer policy (it
  depends on the text's East Asian context), not a string-library primitive; it can be built on the
  raw accessor later.
- **A11-D2 — placement of the raw access.** (a) Recommended: `east_asian_width_t` enum in `qor_unicode`
  `func.h` (with the data; free via `fullcase.h` → `func.h`); **no new `qor_unicode` method** —
  `property(cp, EAST_ASIAN_WIDTH)` is already the raw accessor; the `qor_text` driver maps ordinal →
  enum. (b) A dedicated typed accessor on `UCDFunctions` (non-virtual, like the collation accessors at
  `ucdfunctions.h:50-56`) producing the enum, driver consumes it. (c) Zero `qor_unicode` change — a
  `qor_text`-local enum, driver maps. Recommended: (a); (b) if the owner wants a typed accessor in
  `qor_unicode` itself.
- **A11-D3 (optional) — `CellWidth()`/`DisplayWidth()` sum now vs later.** Recommended: later (bakes
  in the collapse policy; A7's fitting will define its own width policy; keep the raw surface clean).

## 6. Probes (before writing the drivers)

Two empirical unknowns, settled by probe before the drivers are written. A scratch app (or temporary
test) under `tmp/` (git-ignored, deleted once verified — `techContext.md:34-36`).

**A8 — guesser behaviour** (run `ShapeBreaking::GuessTextPropertiesUtf32` over each; `test_shape_breaking.cpp:18-40`
already covers Latin → LATIN/LTR and Arabic → ARABIC/RTL):

- `"Hello"` → expect LATIN / LTR (baseline, known).
- Arabic `"مرحبا"` → expect ARABIC / RTL (known).
- Hebrew, Greek `"ΑΣ"`, Hangul `"한글"` → record script + direction.
- CJK `"日本語"` → **record**: what script (CJK_IDEOGRAPHIC?) and what direction (LTR or DONT_KNOW?
  the KBTS bidi table maps CJK to NI, so the direction guess is not obvious).
- `"42"` (digits only) → expect DONT_KNOW / DONT_KNOW (digits are script-neutral —
  `definitions.h:50-51` notes digits produce no script breaks).
- `"..."` (punctuation only) → expect DONT_KNOW / DONT_KNOW.
- `""` → DONT_KNOW / DONT_KNOW.
- Mixed `"Hello مرحبا"` and `"مرحبا Hello"` → **record** the first-strong-script behaviour (the
  mono-script caveat evidence): expect LATIN/LTR and ARABIC/RTL respectively, i.e. only the first
  strong glyph is reported.
- Confirm the UTF-32 entry idiom (`reinterpret_cast<const int*>(in.data())`) works as
  `segmentation.cpp:33` does.

**A11 — ordinal space** (pin the mapping before the enum is written):

- `property(0x4E00, EAST_ASIAN_WIDTH)` vs `eastasian_width(0x4E00)` — CJK ideograph, W. Expect the
  two accessors to disagree numerically (ucd_ea vs ucd_eaw spaces); record both.
- `property(0x61, ...)` ('a', Na), `property(0xFF21, ...)` (fullwidth A, F), `property(0xFF61, ...)`
  (halfwidth, H), `property(0x00A1, ...)` (Ambiguous, A), `property(0x20, ...)` (Narrow, Na),
  `property(0x0000, ...)` (Neutral, N).
- Confirm `property_value_name(EAST_ASIAN_WIDTH, property(cp, EAST_ASIAN_WIDTH))` round-trips to the
  expected name for each — this pins the `ucd_ea` ordinal ordering (inferred 0=A 1=F 2=H 3=N 4=Na 5=W
  from the name table `ucdtables_gen.hh:53938-53941` and default 3=N).
- An unassigned in-range codepoint (e.g. `0x2E80`) → record the default (N per UAX #11).
- Confirm `eastasian_width()` still returns 2 for W/F and 1 otherwise (the collapse is unchanged —
  `test_unicode_functions.cpp:78-81`).

Record whatever the probes show; the drivers and tests encode the observed behaviour, with a comment
noting the engine/table behaviour. If a probe shows the guesser diverging from expectation on Latin
text, that is an engine gap — report and defer, do not fix here.

## 7. Tests (`test_utf8string.cpp`, no new files)

No conformance oracle exists for either feature (the guesser is a heuristic; East_Asian_Width has no
in-tree test file beyond the codepoint asserts in `test_unicode_functions.cpp:78-81`), so hand-written
cases per the A2/8a/8b precedent. `test/CMakeLists.txt` is unchanged (`test_utf8string.cpp` already
listed, `:78`; `QORTest` already links `qor_textsegment` and `qor_unicode`, `:118-125`). Cases in the
style of the existing grapheme tests (`test_utf8string.cpp:1193-1276`), camelCase names:

**A8 — script / direction**

| Case | Input | Expected | Why |
|---|---|---|---|
| `canGuessLatinScriptAndDirection` | `"Hello"` | LATIN / LTR | baseline (known from `test_shape_breaking.cpp:18-28`) |
| `canGuessArabicScriptAndDirection` | Arabic | ARABIC / RTL | baseline (known, `:30-40`) |
| `canGuessEmptyAndDigitOnlyStrings` | `""`, `"42"` | DONT_KNOW / DONT_KNOW | no strong script/direction (confirm via §6) |
| `canGuessFirstStrongScriptInMixedStrings` | `"Hello مرحبا"`, `"مرحبا Hello"` | first strong (per §6) | mono-script caveat evidence |
| `canGuessCJKScript` | `"日本語"` | per §6 probe | record the engine's CJK script/direction |
| `canGuessPropertiesAcrossStringCodecs` | UTF16 vs UTF8 | equal `Script()`/`Direction()` | codec round-trip through the shared CRTP impl |

**A11 — East_Asian_Width**

| Case | Input | Expected | Why |
|---|---|---|---|
| `canReportEastAsianWidthsInUTF8String` | `"日本語"` | `{W, W, W}` | CJK ideographs are Wide |
| | `"Ａ"` (U+FF21) | `{F}` | fullwidth |
| | `"｡"` (U+FF61) | `{H}` | halfwidth |
| | `"¡"` (U+00A1) | `{A}` | Ambiguous — the raw accessor distinguishes it from N/Na |
| | `"a"`, `" "` | `{Na}`, `{Na}` | Narrow |
| | control / unassigned | `{N}` | Neutral |
| | `""` | `{}` | empty |
| `canReportEastAsianWidthsAcrossStringCodecs` | UTF16 vs UTF8 | equal vectors | codec round-trip |

Expectations marked "per §6" are **not** pre-committed: encode what the probe shows. Every assertion
chains a proposition (`qor_pp_assert_that(expr).isTrue()` — `codingConventions.md:79`).

## 8. Steps

1. **Probe** (§6): scratch app for the guesser behaviour and the EAW ordinal space; record the
   conventions; delete the scratch.
2. **Enum**: add `east_asian_width_t` to `qor_unicode`'s `func.h` (values per the §6 probe); update
   `func.md` / `unicodeproperty.md` notes.
3. **Driver**: new `textproperties.h`/`textproperties.cpp` + the `text/CMakeLists.txt` source list
   (`:11-17` gains `textproperties.cpp`); regenerate `cmakebuild` (new TU — `techContext.md:22-24`).
4. **A8 surface**: `Script()`/`Direction()` (+ optional combined method) + include in
   `abstractstring.h`; build the string specialisations.
5. **A11 surface**: `EastAsianWidths()` + include in `abstractstring.h`.
6. **Tests**: the §7 tables in `test_utf8string.cpp`; run the `QORTest` target from its own build
   directory (`techContext.md:26-28`).
7. **Docs + status**: §9.
8. Full build + full test run; confirm no LNK2019 (regeneration covered in step 3).

Steps 4 and 5 are independent of each other and of the probes' outcome beyond the recorded
conventions; A8 and A11 can land in either order. Step 2 precedes step 3 (the driver's signature uses
the enum).

## 9. Documentation

- `docs/src/qor/essentials/text/textproperties.md` (new): the driver contract for both drivers —
  replacement contract, the guesser's early exit and **mono-script/mono-direction caveat**
  (`segment/api.h:43-44`), DONT_KNOW semantics (empty/digits/punctuation), the `Direction()`-is-not-
  UAX #9 distinction (qor_bidi owns resolution), the **IsComplex exclusion** (shaping-internal), the
  EAW ordinal mapping + the §6 probe table, the `ucd_ea`/`ucd_eaw` ordinal-space gotcha, the enum home
  (`func.h`), and the link-closure rationale. Mirror `segmentation.md`'s shape.
- `docs/src/qor/essentials/text/abstractstring.md`: `Script()`/`Direction()`/`EastAsianWidths()`
  entries beside the segmentation entries (`:121-158`); update the "still **not** provided" paragraph
  (`:210-215`) to record what landed (whole-string detection + bulk raw width) and what remains
  (per-codepoint `IsUpper`/`IsLower`/`IsLetter`/`IsSpace`/`ScriptOf`/`CombiningClass`/`EastAsianWidth`
  queries — a separate D173-family surface, not this round).
- `docs/src/qor/essentials/text/unicode/func.md`: the `east_asian_width_t` enum entry (and
  `unicodeproperty.md` if the typed enum is noted there).
- `src/qor/essentials/text/status.md`: note the A8/A11 addition beside the strings line (`:7-19`);
  the `:15` "width-aware line fitting deferred (A11)" note becomes "unblocked by A11, fitting
  deferred".
- `docs/qor_text_opportunities.md`: mark §3 **A8** and **A11** delivered; note in §7 that A8/A11 are
  the next Group A work (the numbered sequence does not carry them); note **A7's width-aware fitting
  is unblocked** (A7-D1's A11 gate lifted); record the IsComplex exclusion and the deferred
  vocabulary consolidation.

Source files touched carry their `// doc:` lines already (`abstractstring.h`); the new
`textproperties.h`/`textproperties.cpp` carry
`// doc: docs/src/qor/essentials/text/textproperties.md`.

## 10. Verification

- `cmakebuild` regeneration after step 3 (new TU `textproperties.cpp`).
- Build all targets; existing segmentation, case-mapping and guesser tests (`test_shape_breaking.cpp`,
  `test_unicode_functions.cpp`) stay green — the change is additive.
- New tests green (§7).
- Hand spot-checks: `Script("Hello")` → LATIN; `Direction(arabic)` → RTL;
  `EastAsianWidths("日本語")` → `{W, W, W}`; `EastAsianWidths("¡")` → `{A}` (distinguished from N/Na —
  the raw-access proof).
- No LNK2019: the drivers are exported from `qor_text`; regeneration done in step 3.

## 11. Risks and notes

- **Two empirical unknowns**, both settled by the §6 probe before the drivers are written: the
  guesser's behaviour on CJK/digit/punctuation/empty/mixed input, and the EAW ordinal space
  (`ucd_ea` vs `ucd_eaw` disagree — a real gotcha, `ucdtables_gen.hh:13183` vs `:13351`). Everything
  else is archaeology-confirmed.
- **The decisions in §5 are the design choices**; confirm before implementing. Recommendations are
  grounded in the recorded preferences (`segmentation.md:174-177`, D-5) and the link-closure
  precedent, but the direction-type exposure (A8-D2) and the enum placement (A11-D2) are policy
  choices the owner may want to weigh.
- **`IsComplex()` is excluded by a hard constraint**, not deferred: `qor_text` must never link
  `qor_textshaping` (§1 line 54), and `TS_ScriptIsComplex` reads a shaping-internal table
  (`shaping/engine/script_shaper.cpp:57-67`). It stays a shaping concern.
- **The guesser is a guess**: mono-script/mono-direction only, first-strong-script wins, DONT_KNOW for
  scriptless input. Documented, not fixed (the engine was delivered and tested under item 3).
- **`Direction()` is not UAX #9**: it is the break engine's base-direction guess; `qor_bidi` owns
  bidirectional resolution (`systemPatterns.md` item 9) and `qor_text` does not link it. Documented so
  the two are not confused.
- **The two script vocabularies coexist** (Q-1, §8 lines 298-300): A8 exposes `TS_script` (the
  guesser's native); consolidation with `qor::unicode::script` stays deferred until test data exists.
  The per-codepoint `ScriptOf` query is a separate surface, not this round.
- **Additive only**: the collapsed `eastasian_width()` (tested, `test_unicode_functions.cpp:78-81`)
  and the existing operators/methods are unchanged; nothing downstream changes behaviour.
- **New-TU rebuild**: forgetting `cmakebuild` regeneration after adding `textproperties.cpp` surfaces
  as LNK2019 at link (`techContext.md:22-24`).
- **Performance**: the guesser early-exits (O(prefix)); `EastAsianWidths` is O(n) property lookups;
  no caching introduced. Acceptable for a string-level API.
- **A11 unblocks A7**: the deferred width-aware `BreakLines(maxWidthCells)` (A7-D1) can now consume
  the raw property; the fitting itself remains a separate future item (a cell-width model with no font
  metrics is a layout concern).
- **Out of scope**: A9 (codepage completeness), A10 (transcode best-fit), A12 (character-name lookup),
  A13 (variation sequences) — explicitly deferred, not touched here.