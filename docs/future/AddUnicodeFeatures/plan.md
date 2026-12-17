---
Type: Plan
Title: "Add Unicode features"
Parent:
Level: 0
Cursor: 5
Items:
  - Title: Normalization
    Status: Refined
    Content: ./Normalization/plan.md
  - Title: Compatibility decomposition
    Status: Refined
    Content: ./CompatDecomposition/plan.md
  - Title: String-level case folding
    Status: Refined
    Content: ./StringLevelCaseFolding/plan.md
  - Title: Collation
    Status: Refined
    Content: ./Collation/plan.md
  - Title: Decimal API
    Status: Refined
    Content: ./DecimalAPI/plan.md
  - Title: Variation sequence application
    Status: Deferred
    Content:
  - Title: Runtime UCD version reporting
    Status: Refined
    Content: ./UCDVersionReporting/plan.md
---

## Goal

Add the qor_unicode functionality the review marked "Yes" - normalization, compatibility decomposition, string-level case folding, collation, decimal API and runtime UCD version reporting - closing the review's Missing functionality section except what the user deferred. Variation-sequence application was deferred by the user 17 Dec 2026 (no shaping yet); the review's verdict was updated to match.

## Resume

`Cursor: 5` - charted 17 Dec 2026. Items 1 (Normalization), 2 (Compatibility decomposition), 3 (String-level case folding), 4 (Collation), 5 (Decimal API) and 7 (Runtime UCD version reporting) are refined and fully executed (all leaves complete). Item 6 (Variation sequence application) is Deferred by the user 17 Dec 2026 - no shaping yet - and the review's verdict was updated to "(Defer - needs shaping)"; it is the only item not executed, so the Cursor points at it and nothing remains to run. The tree is TERMINAL: every item is Refined or Deferred, and every in-scope item is complete. See Handoff for the current state.

## Context

Origin: user request 17 Dec 2026 - the qor_unicode review (`docs/qor_unicode_review.md`) Missing functionality section, annotated with the user's verdicts in brackets marking which items to plan now. The seven "Yes" items become this plan's items. The rest are deferred by verdict: string-level titlecasing (needs UAX #29, D177), grapheme clustering, word segmentation, line breaking and the bidirectional algorithm (wait to integrate with an OpenType shaping implementation), and block enumeration / character-name lookup (deferred unless required by these items - none of the seven require character names).

The review's "Raw East_Asian_Width property. (Yes. Wire this up)" is already satisfied: FixQORUnicodeReview item 6 wired `EAST_ASIAN_WIDTH` through the generated tables and tests (committed f8338873; HEAD is now 61cbfa0e). It is therefore not an item here.

State of the module after the review fixes (verified this session against HEAD 61cbfa0e): `IUnicodeFunctions`/`UCDFunctions` have virtual destructors; `decompose_compatibility` is an honest stub returning 0 (disclosed in ucdfunctions.md, unimplemented by decision); the generated tables carry 79 properties (20 enumerated including `EAST_ASIAN_WIDTH`, 59 binary) with per-property name tables and `ucd_enum_value_count`; `nfkc_case_fold`/`nfkc_simple_case_fold` folds exist; `compose`/`decompose` (canonical dm1/dm2 tables), `compose_hangul`/`decompose_hangul`, the four Quick-Check properties (NFC_QC/NFD_QC/NFKC_QC/NFKD_QC), `FULL_COMPOSITION_EXCLUSION` and `DEFAULT_IGNORABLE_CODE_POINT` are all present. Test suite: `QORTest` 878/878 exit 0. There is no `Normalize()` entry point; compatibility-decomposition data is not generated (the generator skips tagged decompositions in `build_decomposition`, gen_ucd_tables.py:431-433); no collation data is in-tree; `NormalizationTest.txt` is not in-tree (present: `UnicodeData.txt`, `NormalizationCorrections.txt`, `DerivedNormalizationProps.txt`, `CompositionExclusions.txt`, `Jamo.txt`, `HangulSyllableType.txt`, and `extracted/DerivedDecompositionType.txt`).

Dependencies: Normalization's NFKC/NFKD need Compatibility decomposition (item 2) to land first; NFC/NFD need only the canonical tables (present). Collation is independent but the largest (user: "may need it's own plan"). Decimal API and UCD version reporting are independent. Variation-sequence application is deferred (no shaping yet), so it carries no dependencies here.

Open questions: all resolved as each item was refined. Normalization API shape - resolved in `./Normalization/plan.md` (per-codepoint out-param; string-level normalization out of scope). String-level case-folding driver semantics - resolved in `./StringLevelCaseFolding/plan.md` (locale/context-free; mode parameter). Collation design - resolved 17 Dec 2026 in `./Collation/plan.md` (UCA root vs CLDR, weight levels, locale data source). Decimal API shape - resolved in `./DecimalAPI/plan.md` (`digit_value` + `ParseDecimal`). The variation "apply" semantics question is moot: the item is deferred (no shaping yet).

Test and verification state: unicode tests build into `QORTest` (`test/CMakeLists.txt:84`, wired on both Linux and Windows link lines); the suite's gate is `[OK](n/n)` plus exit 0 run from the build directory; `cmakebuild` is the only CMake tree (D78). Ground-truth values for new assertions are verified against the raw UCD files under `src/qor/essentials/text/unicode/ucd/` at authoring time, per the D177 practice.

## Decisions

Locked at charting (17 Dec 2026), recorded here rather than restated in full:

- Scope: the review's "Yes" items, less those the user deferred. Variation-sequence application was deferred 17 Dec 2026 (no shaping yet; review verdict updated to "(Defer - needs shaping)"). The originally-deferred items (titlecasing, grapheme clustering, word segmentation, line breaking, bidi algorithm, block enumeration, character-name lookup) are excluded by user verdict; they wait for the OpenType shaping integration or more user knowledge. Six items are planned: Normalization, Compatibility decomposition, String-level case folding, Collation, Decimal API, Runtime UCD version reporting.
- East_Asian_Width is not an item - already wired by FixQORUnicodeReview (f8338873).
- Collation gets its own child plan (user: "may need it's own plan"); it is the largest item. Its scope is locked 17 Dec 2026 - UCA root (DUCET 18.0.0) now at Tertiary strength, sort keys via the buffer toolkit, normalize-internal, CLDR tailoring deferred - recorded in the Collation item section. Refined 17 Dec 2026 into `./Collation/plan.md` (seven Atomic leaves after the test leaf was split on review); the buffer-toolkit wording is corrected there with evidence - the toolkit compiles into qor_text, which links qor_unicode (link cycle), so the decision's fallback `qor::pipeline::PODBuffer<uint16_t>` applies; variable weighting locked Non-ignorable at Tertiary (shifted needs the fourth level CLDR defers).
- Refinement is incremental: items stay `Planning` until refined; Resume takes the first `Planning`/`Drafted` item. Item 1 (Normalization) is refined first; the rest follow in document order or as the user directs.
- Verification for every item: build via `cmakebuild` and run `QORTest` to `[OK](n/n)` exit 0 - D3 (compiler as judge), D8 (no ctest), D78 (cmakebuild only), D17 (x64 only). Full commands in `memory-bank/techContext.md` and `docs/agent/verification.md`: `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug` to reconfigure (always after a `CMakeLists.txt` change; `build/` holds IDE project files only and is never configured or built - a stale tree fails with invisible `LNK2019`), one target per `cmake --build cmakebuild --target <name>`, and run the test exe from its own build directory because tests address `test/data` with relative paths; capture stdout and stderr (failure summaries can be on stderr).
- Fault, hang and exception debugging (inherited by every item): the test harness catches every exception per case and logs it ('unknown exception' for anything not a `qor::test::failure`), so a throw inside a case is a `[FAIL]` line and the suite still runs to exit 1 - not a crash (`src/qor/tdd/test/factory.h:123-140`); QOR error reports escalate - `qor::serious`/`continuable` raise Issues that throw on `Escalate` when no `IssueHandler` is registered (`src/qor/flyers/error/serious.cpp:36-39`), and the reporting fallback escalates continuable/serious to a throw and fatal terminates (`docs/src/qor/essentials/reporting/errorreporting.md`); a mis-sized buffer throws `BufferOverrunError` through `IErrorReporting().serious()` and the crash moves to teardown (`docs/agent/decisions/D164.md`) - why the Collation PODBuffer sizing-before-write and the Normalization out-param buffers are correctness points; a hang means the driver looped (recursive decomposition walk, binary search, PODBuffer wrap) - the stop condition is exit 0, so interrupt and inspect; grep large logs for `FAIL`, `OK(` and the case name.
- Inherited, linked not restated: D3, D8, D17, D78, D177 (case-mapping ground truth and test practice).
- Plan format: deep-planning tree per `docs/future/PLAN-FORMAT.md` (this tree).

## Normalization

Scope: a `Normalize()` entry point for NFC/NFD/NFKC/NFKD. The review calls it "the biggest gap... there is simply no Normalize() entry point. Everything needed is already in the module."

Known state: canonical decomposition (`decompose`, dm1/dm2 tables), canonical composition (`compose`), Hangul (`compose_hangul`/`decompose_hangul`), the four Quick-Check properties, `FULL_COMPOSITION_EXCLUSION`, `DEFAULT_IGNORABLE_CODE_POINT`, and `nfkc_case_fold`/`nfkc_simple_case_fold` (folds only, not normalization). NFD/NFC are implementable from the canonical tables + Hangul now. NFKC/NFKD need compatibility decomposition - they depend on the Compatibility decomposition item (item 2) and are blocked until it lands.

Refined into `./Normalization/plan.md` (atomic leaves). The API-shape question is resolved there: a per-codepoint out-param `normalize()` matching the existing `case_fold`/`nfkc_case_fold` style; string-level/sequence normalization is recorded as out of scope for this item (a possible future extension, pairable with the string-level case-folding driver).

## Compatibility decomposition

Scope: generate the compatibility decomposition table (the generator currently skips tagged decompositions in `build_decomposition`, gen_ucd_tables.py:431-433) and implement `decompose_compatibility` (the stub returning 0). Required for NFK* (Normalization, item 1) and compatibility-based folding. The review: ~700 codepoints have compatibility decompositions; the API cannot distinguish "none" from "not implemented" - implementing it makes a 0 return genuinely mean "none".

Data: `UnicodeData.txt` field 5 entries carrying a `<...>` tag (compatibility decompositions, any target count); `extracted/DerivedDecompositionType.txt` cross-checks the compatibility type. Hangul syllables are algorithmic and excluded. This item is a prerequisite for Normalization's NFKC/NFKD leaves.

Refined into `./CompatDecomposition/plan.md` (atomic leaves: generate data, implement, test, document - order matters).

## String-level case folding

Scope: a sequence driver for case folding. `FullCaseMapping` covers UPPER/LOWER/TITLE (special casing with locale/context); `case_fold(cp, mode, out)` folds per codepoint (CaseFolding.txt common/full/simple/Turkic). The review: "no sequence driver for case_fold with locale/context."

The open question is resolved in the child plan: case folding is locale- and context-free by design (UAX #42 section 4.2; CaseFolding.txt carries no locale/context - those live in SpecialCasing, behind `FullCaseMapping`). The driver takes the existing `case_fold_mode_t` (SIMPLE/FULL/TURKIC_*), which subsumes the only locale-flavoured folding (Turkic tr/az); no locale parameter. It is a free function in qor_unicode mirroring `FullCaseMapping`, appending to `out` and consuming the per-codepoint `case_fold` primitive.

Refined into `./StringLevelCaseFolding/plan.md` (atomic leaves: API surface, implement, test, document).

## Collation

Scope: collation comparison and sort keys. The review: "no comparison or sort keys; case- and locale-aware comparison is a basic expectation." User: "This is the big one, may need it's own plan."

Known state: no collation data in-tree (no UCA/CLDR files under `ucd/`). Needs DUCET weight data and a sort-key API.

Decisions locked 17 Dec 2026 (user), applied by the refinement the same day:

- **Model:** UCA root (DUCET) now; CLDR locale tailoring deferred to a follow-up.
- **Strength:** expose Tertiary (primary + secondary + tertiary). Reminder note: when CLDR lands, upgrade to Quaternary with CLDR-driven Alternate (shifted/non-shifted) handling.
- **API:** sort keys. The variable-length key buffer is handled by the existing toolkit - qor::MutableBuffer / qor::ConstBuffer / qor::EncodedBuffer (src/qor/essentials/text/buffers/), falling back to qor::pipeline::PODBuffer<T> (src/framework/data/pipeline/podbuffer.h) - not a raw unsized out-param. Correction recorded in the child plan: the toolkit compiles into qor_text, which links qor_unicode (src/qor/essentials/text/CMakeLists.txt:32), so qor_unicode cannot use it (link cycle; header-only use also fails - instantiated write paths reference qor_text's exports); the fallback `qor::pipeline::PODBuffer<uint16_t>` applies (qor_pipeline is cycle-free). Second correction at execution (17 Dec 2026): `qor_pipeline` is NOT cycle-free for this module - linking it closes `qor_unicode -> qor_pipeline -> qor_error -> qor_text -> qor_unicode`, because `src/qor/flyers/error` links `qor_text` and genuinely needs it - so CMake refuses the generate step and the key is a `std::vector<uint16_t>`, the `FullCaseMapping` precedent. Evidence in `./Collation/plan.md` Resume and `docs/src/qor/essentials/text/unicode/collation.md`.
- **Data:** DUCET pinned to UCA 18.0.0 (parallel to UCD 18.0.0); added under `ucd/` and emitted by the generator. Verified 17 Dec 2026: UCA 18.0.0 has no versioned directory (latest numbered is 16.0.0); `https://www.unicode.org/Public/UCA/latest/` IS the official 18.0.0 release (ReadMe.txt: "version 18.0.0 of UTS #10"; allkeys.txt dated 2026-08-25).
- **Normalization:** normalize-internal - collation normalizes its input before weighting (externally sourced input cannot be assumed normalized). Applied as UTS #10 §7.1 S1.1 prescribes: NFD (required by the spec) + canonical ordering (UAX #15), internal to the collation driver - no dependency on item 1 landing.

Refined into `./Collation/plan.md` (atomic leaves: DUCET data file, generate weight tables, API surface, implement sort key + comparison, pin the sort key with tests, pin the comparison with tests, document - the test leaf was split into two on review because its cases exceeded the 10-unit leaf budget). Child-plan additions beyond the locks above: variable weighting locked Non-ignorable at Tertiary (§4 option 1 - shifted requires the fourth level the root defers to CLDR; Blanked is "equivalent to the Shifted option used with strength=tertiary"); API is free functions `CollationSortKey`/`CollationCompare` (FullCaseMapping precedent - not interface methods); CE lookup exposed as non-virtual UCDFunctions methods (one-TU rule for ucdtables_gen.hh); Hangul syllables absent from the DUCET (§10.1.6 - derived weights now, tailoring deferred alongside CLDR); derived weights per §10.1.3 Table 16; CollationTest.zip is optional ground truth, not in-tree (like NormalizationTest.txt), with an identical-level caveat.

## Decimal API

Scope: digit conversion and number parsing. `numeric_value` gives the exact rational (UnicodeData.txt field 8); the review: "no digit conversion or number parsing."

Known state: the `numeric_value` accessor plus `ucd_nv_keys`/`ucd_nv_num`/`ucd_nv_den` tables; `extracted/DerivedNumericValues.txt`; `UnicodeData.txt` field 8. Digit values for decimal digits (Nd) and number parsing (string -> value) are missing.

Open question resolved at refinement: a per-codepoint `digit_value` on the interface (Nd-only, 0-9, `std::optional<uint8_t>`, nullopt for non-digits) plus a free-function `ParseDecimal` driver in a new `decimal.h`/`decimal.cpp` TU pair (`std::span<const codepoint_t>` in, `std::optional<int64_t>` out, nullopt on empty/non-Nd codepoint/overflow past int64), digits only - no sign/grouping/locale/exponent/whitespace. No new UCD data is required: both halves derive from the generated `general_category` + `numeric_value` tables. Ground truth (D177): in-tree `UnicodeData.txt` fields 3 and 8, rows cited in the child plan.

Refined into `./DecimalAPI/plan.md` (atomic leaves: digit_value API surface, implement digit_value, add+implement the ParseDecimal driver with its CMake entry, pin digit_value with tests, pin ParseDecimal with tests, document - the test leaf was split into two on review because its 17 cases exceeded the 10-unit leaf budget).

## Variation sequence application

Scope: resolve and apply standardized variation sequences. `standardized_variant(base, selector)` returns a description and shaping environments; the review: "no way to resolve or apply a variant."

Known state: `StandardizedVariants.txt` is generated (`ucd_sv_keys`/`ucd_sv_rows`); Ideographic (UTS #37) and emoji (UTS #51) variation sequences are deliberately excluded by the generator.

Open question: what "apply" means without shaping/rendering (produce the variant's replacement sequence? resolve to a glyph?).

Deferred 17 Dec 2026 by the user - there is no shaping implementation yet, so "apply" has nothing to apply to. The review's verdict was updated to "(Defer - needs shaping)". This item returns when a shaping/rendering integration lands; `standardized_variant` (the pair lookup) remains available in the meantime. No child plan.

## Runtime UCD version reporting

Scope: the module cannot report its UCD version. Tables are pinned to 18.0.0; the generator prints the version but exposes no in-API constant.

Known state: the generator reads the UCD version from `ucd/ReadMe.txt` (`read_ucd_version`, gen_ucd_tables.py:203) but emits it only as a header comment and to stdout - never as a machine-readable constant. No version constant is exposed.

Refined 17 Dec 2026 into `./UCDVersionReporting/plan.md` (atomic leaves: emit the version constant in the generator, add the `UcdVersion` accessor, tests, document). The accessor lands as a free function `qor::unicode::UcdVersion()` returning `std::string_view` - NOT an interface method, correcting the "accessor on IUnicodeFunctions/UCDFunctions" sketch above: the version is a module-level fact, not a per-codepoint property, and the interface is all-pure-virtual and exported for external implementers. The generator emits `static constexpr std::string_view ucd_version` into `ucdtables_gen.hh`; the accessor reads it (single source of truth, no duplicated literal). Ground truth (D177): `ucd/ReadMe.txt:6` ("version 18.0.0").

## Handoff

The tree is terminal - every item is Refined or Deferred - and every in-scope item is fully executed. Items 1 (Normalization), 2 (Compatibility decomposition), 3 (String-level case folding), 4 (Collation), 5 (Decimal API) and 7 (Runtime UCD version reporting) are complete (all leaves). Item 6 (Variation sequence application) is Deferred by the user - no shaping yet - and returns when a shaping/rendering integration lands.

There is no further execution work in this tree. The recorded follow-ups live in the child plans and their contract docs: CLDR locale tailoring with the shifted/non-shifted Alternate and Quaternary weighting, proper Hangul collation, `AbstractString` wiring for collation and case folding, merged sort keys, and the optional conformance suites (`NormalizationTest.txt`, `CollationTest.zip`).

Completed items and their child plans:

- Normalization -> `./Normalization/plan.md` (all 5 leaves complete: API surface, NFD/NFC, NFKC/NFKD, tests, docs)
- Compatibility decomposition -> `./CompatDecomposition/plan.md` (all 4 leaves complete: generate data, implement, tests, docs)
- String-level case folding -> `./StringLevelCaseFolding/plan.md` (all 4 leaves complete: API surface, implement, tests, docs)
- Decimal API -> `./DecimalAPI/plan.md` (all 6 leaves complete: digit_value surface, implement digit_value, ParseDecimal driver, digit_value tests, ParseDecimal tests, docs)
- Runtime UCD version reporting -> `./UCDVersionReporting/plan.md` (all 4 leaves complete: emit constant, accessor, tests, docs)
- Collation -> `./Collation/plan.md` (all 7 leaves complete: DUCET data file, generate weight tables, API surface, implement sort key + comparison, sort-key tests, comparison tests, docs)
- Variation sequence application -> Deferred (needs shaping); no plan.

Test suite status: `[OK](901/901)` exit 0 after all implemented items.