---
Type: Plan
Title: "Decimal API"
Parent: ../plan.md
Level: 1
Cursor: 0
Items:
  - Title: Add the digit_value API surface
    Status: Atomic
    Content:
  - Title: Implement digit_value
    Status: Atomic
    Content:
  - Title: Add and implement the ParseDecimal driver
    Status: Atomic
    Content:
  - Title: Pin digit_value with tests
    Status: Atomic
    Content:
  - Title: Pin ParseDecimal with tests
    Status: Atomic
    Content:
  - Title: Document the decimal contracts
    Status: Atomic
    Content:
---

## Goal

Add the Decimal API the review marked missing - digit conversion (a codepoint's decimal digit value) and number parsing (a Unicode digit string to its value) - on top of the existing `numeric_value` rational accessor. The review: "numeric_value gives the rational, but no digit conversion or number parsing."

## Resume

`Cursor: 0` - charted 17 Dec 2026 as the refinement of root item 5; the test leaf was split into two Atomic leaves on review (17 Dec 2026) because its 17 cases exceeded the 10-unit leaf budget. All six items are Atomic leaves; the subtree is terminal and the plan is execution-ready. Order matters: leaf 1 (digit_value surface) before leaf 2 (its definition); leaf 3 (the ParseDecimal driver) after leaf 1 (the driver consumes `digit_value`); leaves 4-5 (the two test leaves) after leaves 2-3; leaf 6 (docs) last. No new UCD data is needed - both halves derive from the generated `general_category` (gc) and `numeric_value` tables. The root's open question on this item - the API shape (digit value of a codepoint; parse a numeric string) - is resolved in Decisions below.

## Context

Inherited from the root `../plan.md`: the review (`docs/qor_unicode_review.md`) Missing functionality section with the user's verdicts; the seven "Yes" items; the module state after the review fixes (HEAD 61cbfa0e) - virtual destructors, the honest `decompose_compatibility` stub, 79 properties, the `numeric_value` accessor, `FULL_COMPOSITION_EXCLUSION`, `DEFAULT_IGNORABLE_CODE_POINT`; `QORTest` 878/878. Siblings: Normalization (root item 1), Compatibility decomposition (root item 2), String-level case folding (root item 3) and Collation (root item 4) are refined, subtrees terminal.

Decimal-specific state: `numeric_value(cp)` (func.h:90, ucdfunctions.cpp:213) returns `std::optional<numeric_value_t>` - the exact rational from UnicodeData.txt field 8 via the sparse sorted-key tables `ucd_nv_keys`/`ucd_nv_num`/`ucd_nv_den`. `general_category(cp)` returns `general_category_t`, whose `DECIMAL_NUMBER` member is Nd (generalcategory.h:26). There is no digit-value accessor and no number-parsing entry point. In-tree UCD for ground truth: `UnicodeData.txt` (field 3 gc, field 8 numeric value), `extracted/DerivedNumericValues.txt`, `extracted/DerivedNumericType.txt`. The generator emits `numeric_value` as a sparse rational table (`tools/ucd-tables/gen_ucd_tables.py:500` `build_numeric_value`) and emits no digit-value table - none is needed. `UCDFunctions` (ucdfunctions.h:12) is the only in-tree implementer of `IUnicodeFunctions`. String-level drivers are free functions in qor_unicode (`FullCaseMapping`, fullcase.h:17); the module's CMake lists sources explicitly (`src/qor/essentials/text/unicode/CMakeLists.txt:3-6`), so a new TU needs a CMake entry (D78 reconfigure).

## Decisions

Inherited from the root, linked not restated: D3, D8, D17, D78, D177; the root's Test and verification state (build/test commands) and its fault/hang/exception debugging bullet (Decisions) are inherited too. Locked here:

- **Digit value definition:** a codepoint's decimal digit value is defined exactly when its General_Category is Nd, and equals its Numeric_Value - an integer 0-9 (every Nd codepoint carries UnicodeData.txt field 8 as 0-9; UAX #44 §4). Roman numerals (Nl), vulgar fractions (No) and other numerics carry a Numeric_Value but are NOT decimal digits, so they yield no digit value. No new data: derived from the generated `general_category` + `numeric_value` tables.
- **digit_value API shape:** a per-codepoint pure virtual on `IUnicodeFunctions`, matching the `numeric_value`/`case_fold` primitive style - `virtual std::optional<uint8_t> digit_value(codepoint_t _unicode) = 0;` returning `std::nullopt` when the codepoint is not a decimal digit. Pure virtual, consistent with the interface's all-pure-virtual style; `UCDFunctions` is the only in-tree implementer, so adding the method breaks nothing in-tree (the Normalization precedent). Rejected: a sentinel return (the module uses `std::optional` for "none" - `numeric_value`, `standardized_variant`); `std::optional<numeric_value_t>` (a redundant rational for an integer 0-9).
- **Number-parsing API shape:** a free function in qor_unicode mirroring `FullCaseMapping` - `qor_pp_module_interface(QOR_UNICODE) std::optional<int64_t> ParseDecimal(std::span<const codepoint_t> digits);`. Input-only (no out-param, so no append contract to mirror); `std::span` rather than `std::vector` because there is nothing to grow. Returns `std::nullopt` on empty input, on any non-Nd codepoint, or on overflow past int64; otherwise the base-10 positional value (each digit contributes `digit_value * 10^position-from-right`). Not a method on `IUnicodeFunctions`: the interface is per-codepoint; string-level drivers are free functions (the StringLevelCaseFolding/Collation precedent).
- **Naming:** `ParseDecimal` - verb-object, says what it does. Rejected: `ParseNumber` (implies sign/exponent/locale the UCD does not define), `DecimalValue` (a noun that collides conceptually with `numeric_value`), `ParseUnicodeDecimal` (the namespace is already `qor::unicode`; no prefix needed).
- **Scope boundary:** digits only - no sign, no grouping separators, no locale, no exponent, no whitespace. The UCD defines the numeric value of a digit string positionally; sign/locale/grouping are presentation concerns. Wiring `ParseDecimal` onto the string surface (`AbstractString`) or reconciling it with qor_text's ASCII `ToInteger`/`ToDouble` (D174) is out of scope for this item - a recorded follow-up, parallel to how `CaseFoldMapping` waits on string-surface wiring.
- **Placement:** `digit_value` lands on the interface (`func.h` + `ucdfunctions.h`/`.cpp`); `ParseDecimal` gets a new TU pair `decimal.h`/`decimal.cpp` + `docs/src/qor/essentials/text/unicode/decimal.md`, and `decimal.cpp` is added to the qor_unicode source list (`src/qor/essentials/text/unicode/CMakeLists.txt`) with a reconfigure per D78. The new file pair is the driver's clean home, mirroring `fullcase.h`/`fullcase.cpp` as the module's string-level surface.
- **Ground truth (D177):** verified against in-tree `UnicodeData.txt` at authoring time; cite the rows (e.g. 0030/0031 Nd 0/1 at UnicodeData.txt:49-50, 0660-0665 Arabic-Indic Nd at :1600-1605, 0966/0967 Devanagari Nd at :2339-2340, FF10 fullwidth Nd at :16791, and the non-digit numerics 09F4 No 1/16 at :2450 and 2160 Nl 1 at :7729).
- Plan format: deep-planning tree per `docs/future/PLAN-FORMAT.md`.

## Add the digit_value API surface

Units: `src/qor/essentials/text/unicode/func.h`, `src/qor/essentials/text/unicode/ucdfunctions.h`, `docs/src/qor/essentials/text/unicode/func.md`.

- func.h: add `virtual std::optional<uint8_t> digit_value(codepoint_t _unicode) = 0;` to `IUnicodeFunctions`, beside `numeric_value`, with a comment of at most 2 lines pointing at func.md (the decimal digit value 0-9; `nullopt` when the codepoint is not a decimal digit).
- ucdfunctions.h: declare the `override`.
- func.md: record the API shape and the Nd-only totality (a disclosure now; the full contract lands with the Document leaf).
- Stop: `qor_unicode` builds; doc-link check passes (`-Paths` on both headers); no comment longer than 2 lines in the touched headers.

## Implement digit_value

Units: `src/qor/essentials/text/unicode/ucdfunctions.cpp`.

- Define `UCDFunctions::digit_value`: return `std::nullopt` unless `general_category(cp) == general_category_t::DECIMAL_NUMBER`; otherwise read `numeric_value(cp)` and return its numerator as `uint8_t` (Nd numerators are 0-9 with denominator 1; guard `denominator == 1` defensively). Reuse the existing `general_category` and `numeric_value` primitives and generated tables; do not duplicate data or re-derive gc.
- Totality: out-of-range codepoints return `nullopt` with no out-of-range table reads (matching `numeric_value`'s existing behaviour).
- Stop: `qor_unicode` builds; `QORTest` runs `[OK](n/n)` exit 0 (existing suite still green); digit values spot-verified against `UnicodeData.txt` field 8 for Nd codepoints across scripts (cite rows); no out-of-range table reads.

## Add and implement the ParseDecimal driver

Units: `src/qor/essentials/text/unicode/decimal.h`, `src/qor/essentials/text/unicode/decimal.cpp`, `src/qor/essentials/text/unicode/CMakeLists.txt`, `docs/src/qor/essentials/text/unicode/decimal.md`.

- Create `decimal.h`: declare `qor_pp_module_interface(QOR_UNICODE) std::optional<int64_t> ParseDecimal(std::span<const codepoint_t> digits);` with a 2-line comment pointing at decimal.md; include `func.h` plus `<span>`, `<optional>`, `<cstdint>` as needed.
- Create `decimal.cpp`: instantiate a `UCDFunctions`; for each input codepoint call `funcs.digit_value(cp)` - `nullopt` on any non-digit codepoint; accumulate `value = value * 10 + d` with an overflow guard (`value > (INT64_MAX - d) / 10` -> `nullopt`); empty input -> `nullopt`.
- Add `decimal.cpp` to the qor_unicode source list in `src/qor/essentials/text/unicode/CMakeLists.txt` and reconfigure per D78.
- decimal.md: a brief disclosure that the decimal driver is being added; the full contract lands with the Document leaf.
- Stop: `qor_unicode` builds after the reconfigure; `QORTest` runs `[OK](n/n)` exit 0; the overflow and non-digit paths return `nullopt` (no wrap-around); doc-link check passes (`-Paths` on decimal.h).

## Pin digit_value with tests

Units: `test/text/test_unicode_functions.cpp` (the codepoint API extends the existing file, per the CloseTheTestGaps precedent; already wired, no CMake change).

- Cases (8, each citing its `UnicodeData.txt` row): ASCII 0-9 (U+0030-U+0039 -> 0-9, :49-50), Arabic-Indic (U+0660-U+0669 -> 0-9, :1600-1605), Devanagari (U+0966 -> 0, :2339), fullwidth (U+FF10 -> 0, :16791); non-digits return `nullopt` - Roman numeral U+2160 (Nl, :7729), Bengali currency numerator U+09F4 (No, 1/16, :2450), letters, and out-of-range codepoints.
- Ground truth (D177): every asserted value verified against `UnicodeData.txt` field 8 / field 3 before the assertion is written; cite the rows.
- Stop: `QORTest` runs `[OK](n/n)` exit 0 (record the new value); digit_value has cases across scripts and the `nullopt` paths; ground truth cited per case.

## Pin ParseDecimal with tests

Units: `test/text/test_unicode_functions.cpp` (the same existing file; already wired, no CMake change).

- Cases (9, each citing its `UnicodeData.txt` row): "123" -> 123; Arabic-Indic U+0660 U+0661 U+0662 -> 12 (:1600-1602); mixed-script (U+0660 U+0031 -> 1); leading zeros "007" -> 7; single digit "5" -> 5; empty -> `nullopt`; a letter inside -> `nullopt`; a Roman numeral inside -> `nullopt` (U+2160, :7729); overflow (nineteen 9s) -> `nullopt`.
- Ground truth (D177): every asserted value verified against `UnicodeData.txt` field 8 / field 3 before the assertion is written; cite the rows.
- Stop: `QORTest` runs `[OK](n/n)` exit 0 (record the new value); ParseDecimal has cases across scripts and the `nullopt` paths (empty, non-digit, overflow); ground truth cited per case.

## Document the decimal contracts

Units: `docs/src/qor/essentials/text/unicode/func.md`, `docs/src/qor/essentials/text/unicode/ucdfunctions.md`, `docs/src/qor/essentials/text/unicode/decimal.md`.

- Record: the `digit_value()` API shape and its Nd-only totality (`nullopt` for non-digits, out-of-range behaviour); the `ParseDecimal` signature and its `FullCaseMapping` parallel; the positional base-10 accumulation; the `nullopt` conditions (empty, non-Nd codepoint, overflow past int64); the digits-only scope boundary (no sign/grouping/locale/exponent/whitespace); and the string-surface wiring follow-up.
- Stop: doc-link check passes; the docs match the implementation and reference no removed symbols; no comment longer than 2 lines leaks back into the headers.