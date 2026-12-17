---
Type: Plan
Title: "Close the test gaps"
Parent: ../plan.md
Level: 1
Cursor: 6
Items:
  - Title: Test FullCaseMapping directly
    Status: Atomic
    Content:
  - Title: Pin out-of-range totality
    Status: Atomic
    Content:
  - Title: Pin property corner cases
    Status: Atomic
    Content:
  - Title: Pin compose and decompose table paths
    Status: Atomic
    Content:
  - Title: Pin numeric_value extremes
    Status: Atomic
    Content:
  - Title: Cover every property and value set
    Status: Refined
    Content: ./CoverEveryProperty/plan.md
---

## Goal

Close the qor_unicode review's Missing tests section (re-scoped against the verified tree state): direct FullCaseMapping coverage, out-of-range totality, property corner cases, compose/decompose table paths, numeric_value extremes, and full property coverage with enumerated value-set round-trip.

## Resume

`Cursor: 6` - executed (17 Dec 2026): items 1-5 closed (item 1 added `test/text/test_fullcase.cpp`; the rest extend `test/text/test_unicode_functions.cpp`); item 6's whole subtree (`./CoverEveryProperty/plan.md`) is terminal and executed.

## Context

Inherited from the root `../plan.md`: the review landed as `docs/qor_unicode_review.md`; Missing functionality is deferred; the review's test claims were re-verified at charting - "FullCaseMapping has zero tests" is stale (test_utf8string.cpp:465-595 covers the string surface), "19 enumerated properties have no name-resolution coverage" is stale (7 of 19 uncovered), property coverage stands at ~21 of 78.

Test state: unicode tests build into `QORTest` (`test/CMakeLists.txt:84`); gate is `[OK](n/n)` exit 0 from the build directory; every new assertion's ground truth is verified against the raw UCD files under `src/qor/essentials/text/unicode/ucd/` at authoring time (D177 practice). New cases mirror `src/`: the string-level function gets its own file (`test_fullcase.cpp`), the codepoint API extends the existing file. `decompose_compatibility` gets no test pinning wrong values - it is a deferred stub (root Decisions).

## Decisions

Inherited from the root plan, linked not restated: D3, D8, D17, D78, D177. Locked here: test file placement mirrors src (new `test/text/test_fullcase.cpp` registered in `test/CMakeLists.txt`; everything else extends `test/text/test_unicode_functions.cpp`); every case's values are verified against the raw UCD before the assertion is written.

## Test FullCaseMapping directly

Units: 8 cases in the new `test/text/test_fullcase.cpp` + 1 registration edit in `test/CMakeLists.txt`.

- canMapAnEmptySequence: empty input yields an empty result (fullcase.md:45-46 totality).
- canAppendCandidateSequence: a multi-codepoint candidate (U+00DF TITLE -> S+s) appends to a pre-filled `out`, per the append contract.
- canFallBackToSimpleCase: a codepoint with no applicable candidate takes its simple mapping, or itself when unmapped.
- canLetMostSpecificRowWinTies: equal condition counts keep file order (fullcase.md:27); a conditioned row overrides the unconditional one (U+0130 in tr).
- canRejectUnknownContext: a candidate carrying an unknown context token is rejected rather than misapplied, degrading to the simple mapping.
- canBoundContextScansAtEdges: single-codepoint and edge-position inputs keep the context scans in bounds (Final_Sigma with no neighbours; More_Above at sequence end).
- canTreatUnderscoreLocaleSeparatorEquivalently: `tr-Latn` and `tr_Latn` match the same as `tr` (PrimaryLanguageSubtag treats `-`/`_` equivalently).
- canMatchConditionsCaseInsensitively: condition tokens and locale subtags match without significant case (TagEquals).
- Stop: `QORTest` runs `[OK](n/n)` exit 0 with the new file registered at `test/CMakeLists.txt`.

## Pin out-of-range totality

Units: 6 cases in `test/text/test_unicode_functions.cpp`, each over 0x110000, 0xFFFFFFFE, 0xFFFFFFFF.

- canQueryOutOfRangeCategoriesAndScripts: general_category, script, combining_class, mirroring, eastasian_width return their sentinels (ucdfunctions.md:91-93 totality claim; verified sentinel per accessor against the generated bounds).
- canQueryOutOfRangeCaseTables: simple_case identity, case_fold folds to itself, nfkc folds to itself, special_casing empty span.
- canQueryOutOfRangePropertyDispatch: property returns the sentinel ordinal / 0, property_value_name returns nullptr.
- canQueryOutOfRangeNumericAndVariants: numeric_value nullopt, standardized_variant nullopt, script_extensions single-script span.
- canQueryOutOfRangeComposeDecompose: compose false, decompose false, decompose_compatibility 0 (stub total, not a data claim).
- canQueryOutOfRangeHangulHelpers: compose_hangul/decompose_hangul reject out-of-range syllables.
- Stop: `QORTest` runs `[OK](n/n)` exit 0; no lookup reads outside the tables (bounds verified per accessor).

## Pin property corner cases

Units: 3 cases in `test/text/test_unicode_functions.cpp`.

- canQueryGeneralCategorySpecialClasses: UNASSIGNED, SURROGATE, PRIVATE_USE, FORMAT general categories, with codepoints verified against UnicodeData.txt (the review's gap; note the out-of-range gc sentinel equals the UNASSIGNED ordinal).
- canQueryEastAsianWidthNarrowAmbiguousHalfwidth: `eastasian_width` cell counts for Na, A and H (all report 1; W/F pinned already) - the review's gap that only W/F/1 are pinned, so the ordinal mapping could regress silently.
- canQueryMirroringNonBmpAndIdentity: mirroring for non-BMP codepoints (identity unless BidiMirroring.txt lists them - verified against the file) and for codepoints whose mirror is themselves.
- Stop: `QORTest` runs `[OK](n/n)` exit 0.

## Pin compose and decompose table paths

Units: 4 cases in `test/text/test_unicode_functions.cpp`.

- canComposeVia64BitTable: a (base >= U+0800, mark) pair resolving through the 64-bit composition table (the compact 32-bit path is pinned by the existing U+0041+U+0300 case); pair verified against CompositionExclusions/UCD.
- canComposeAndDecomposeHangulLVT: three-part Hangul - compose(L, V) then compose(LV, T) yields the LVT syllable; decompose walks back to (LV, T) then (L, V) (the existing case covers only the two-step L+V path).
- canDecomposeCompositionExcludedCodepoint: U+2126 OHM SIGN decomposes canonically to U+03A9 despite being in CompositionExclusions.txt (the property is already pinned; this pins the decomposition side).
- canRejectCompositionOfExcludedPair: compose never yields a CompositionExclusions codepoint from its decomposed parts (verified against CompositionExclusions.txt).
- Stop: `QORTest` runs `[OK](n/n)` exit 0.

## Pin numeric_value extremes

Units: 3 cases in `test/text/test_unicode_functions.cpp`.

- canQueryLargeMagnitudeNumericValues: numerators reaching 10^12 (unicodeproperty/func docs claim int64 is required for the magnitude; codepoints verified against UnicodeData.txt field 8).
- canQueryRomanNumeralNumericValues: Roman-numeral values (e.g. U+2160 -> 1, U+216D range verified against the file).
- canQueryNumericValueOfUnlistedCodepoints: a codepoint absent from the sparse tables yields nullopt at the table boundaries (first/last key neighbourhood).
- Stop: `QORTest` runs `[OK](n/n)` exit 0.

## Cover every property and value set

Child plan: `./CoverEveryProperty/plan.md`. The review's property gap, re-scoped: ~21 of 78 properties touched; the 7 uncovered enumerated properties (GRAPHENE_CLUSTER_BREAK, SENTENCE_BREAK, WORD_BREAK, JOINING_GROUP, INDIC_SYLLABIC_CATEGORY, INDIC_POSITIONAL_CATEGORY, VERTICAL_ORIENTATION) have no name-resolution coverage; no round-trip test that property_value_name covers every enumerated property's full value set. The child slices the 57 uncovered properties into six leaves of at most 10, plus one round-trip leaf (generator emits per-property value counts; the test iterates all 19 enumerated value sets). DEFAULT_IGNORABLE_CODE_POINT lands in a slice, closing the review's is_default_ignorable drift item with a test.