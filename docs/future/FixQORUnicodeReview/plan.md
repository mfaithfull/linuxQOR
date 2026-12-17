---
Type: Plan
Title: "Fix the qor_unicode review"
Parent:
Level: 0
Cursor: 7
Items:
  - Title: Rebuild the func.h contract
    Status: Atomic
    Content:
  - Title: Fix the UCDFunctions contract
    Status: Atomic
    Content:
  - Title: Delete the dead HarfBuzz ccc block
    Status: Atomic
    Content:
  - Title: Move the remaining long comments into docs
    Status: Atomic
    Content:
  - Title: Clean up orphaned and missing module docs
    Status: Atomic
    Content:
  - Title: Wire the raw East_Asian_Width property
    Status: Atomic
    Content:
  - Title: Close the test gaps
    Status: Refined
    Content: ./CloseTheTestGaps/plan.md
---

## Goal

Close every correctness defect, convention violation and test gap the qor_unicode review confirmed (docs/qor_unicode_review.md), with all missing functionality deferred to its own plan.

## Resume

`Cursor: 7` - executed (17 Dec 2026): all seven items closed. Items 1-6 were atomic leaves; item 7's whole subtree (`./CloseTheTestGaps/plan.md` and its CoverEveryProperty child) is terminal and executed. The tree is complete.

## Context

Origin: user request 17 Dec 2026 - the review of the qor_unicode change set landed as `docs/qor_unicode_review.md` (Correctness, Convention compliance, Missing tests, Missing functionality). The user scoped this plan to the first three sections; Missing functionality (Normalization, Compatibility decomposition, string-level case folding, Collation, Decimal API, variation-sequence application, runtime UCD version reporting) is deferred to a separate plan.

State of the tree at charting (17 Dec 2026), verified against HEAD `9f7fe4db` "Initial qor_unicode review fixes":

- Already fixed by HEAD: the legacy `unicode_funcs_t` function-pointer struct (including the commented-out `//qb::object_header_t header;` at old func.h:176), the hardcoded Unicode-14.0 `is_default_ignorable` (old func.h:264-303), `range.h`, and `UNICODE_MAX` from codepoint.h. The review's func.h line numbers refer to the pre-commit state.
- Review claims re-verified this session and found stale: "FullCaseMapping has zero tests" is wrong - `test/text/test_utf8string.cpp:465-595` covers Final_Sigma, tr/az, lt, Not_Before_Dot, empty-mapped removal and simple-case fallback through the string surface; the real gap is direct unit coverage of `FullCaseMapping` itself. "19 enumerated properties have no name-resolution coverage" is wrong - 13 of 19 are covered; the 7 uncovered are GRAPHENE_CLUSTER_BREAK, SENTENCE_BREAK, WORD_BREAK, JOINING_GROUP, INDIC_SYLLABIC_CATEGORY, INDIC_POSITIONAL_CATEGORY, VERTICAL_ORIENTATION. Property coverage stands at ~21 of 78 touched, not ~12.
- Doc debt beyond the review: HEAD left `func.md` documenting the entire removed struct and helpers (full rewrite needed), `codepoint.md` documenting the removed `UNICODE_MAX`, `range.md` orphaned by the range.h deletion, and `combiningclass.md` referencing the removed `modified_combining_class`.
- `decompose_compatibility` (ucdfunctions.cpp:187-190) is still a stub returning 0; the generator explicitly skips compatibility decompositions (gen_ucd_tables.py:427). Decision: defer the implementation, keep the stub honest (see Decisions).
- Raw East_Asian_Width: `ucd_eaw` exists in the generated tables but `unicode_property_t` has no entry and `eastasian_width()` folds the property to a cell count. Decision: wire it up in this plan.
- Dead code: `combiningclass.h`'s HarfBuzz-derived `HB_MODIFIED_COMBINING_CLASS_*` macros and `_hb_modified_combining_class` table (~190 lines incl. the review-flagged 80-line comment block) lost their only consumer (`modified_combining_class`, removed by HEAD); all 73 in-tree references are inside combiningclass.h itself. Decision: delete the block.

Test and verification state: the unicode tests build into `QORTest` (`test/CMakeLists.txt:84`, wired on both Linux and Windows link lines); the suite's gate is `[OK](n/n)` plus exit 0 run from the build directory. `cmakebuild` is the only CMake tree (D78). Every leaf below states its build/test stop condition; ground-truth values for new test assertions are verified against the raw UCD files under `src/qor/essentials/text/unicode/ucd/` at authoring time, per the D177 practice.

## Decisions

Locked at charting (17 Dec 2026), recorded here rather than restated in full:

- Missing functionality is deferred to a separate plan (user instruction). One exception, confirmed by the user: raw East_Asian_Width is wired up here, because the review files it under Correctness ("callers cannot recover the property") and the data is already generated.
- `decompose_compatibility` stays a stub; the docs disclose it plainly as unimplemented (a disclosure, not a data claim), and no test pins wrong values for it. Implementation belongs to the deferred compatibility-decomposition plan.
- The dead HarfBuzz combining-class block in combiningclass.h is deleted, not kept; HarfBuzz provenance is noted in combiningclass.md.
- Plan format: deep-planning tree per `docs/future/PLAN-FORMAT.md` (this tree).
- Verification for every item: build via `cmakebuild` and run `QORTest` to `[OK](n/n)` exit 0 - D3 (compiler as judge), D8 (no ctest), D78 (cmakebuild only), D17 (x64 only).
- Inherited, linked not restated: D3, D8, D17, D78, D177 (case-mapping ground truth and test practice).

## Rebuild the func.h contract

Units: `src/qor/essentials/text/unicode/func.h`, `docs/src/qor/essentials/text/unicode/func.md`.

- func.h: add `virtual ~IUnicodeFunctions() = default;` (review Correctness: no virtual destructor; the interface is exported for other modules to implement, so polymorphic deletion is a latent trap).
- func.h: move every comment longer than 2 lines into func.md - the `numeric_value_t`/`case_direction_t`/`case_fold_mode_t`/`special_casing_mapping_t` blocks (lines 20-59), the `shaping_environment_t`/`standardized_variant_t` blocks (lines 61-80), and the interface comments (lines 93-152). Review Convention compliance flags func.h:28-82; the surviving interface comments are the same violation class.
- func.md: full rewrite. Drop every section describing removed code: `unicode_funcs_t`, `is_default_ignorable`, `space_fallback_type`, `vertical_char_for`, `modified_combining_class`, the shaping-folder dependency. Fix the "pure virtuals are declared in the class's private section" claim (func.md:17-19) - they are public. Record the destructor, the moved comments, and the honest `decompose_compatibility` stub contract (returns 0; unimplemented by decision, see Decisions).
- Stop: `qor_unicode` builds; doc-link check passes; grep shows no comment longer than 2 lines in func.h; func.md references none of the removed symbols.

## Fix the UCDFunctions contract

Units: `src/qor/essentials/text/unicode/ucdfunctions.h`, `docs/src/qor/essentials/text/unicode/ucdfunctions.md`.

- ucdfunctions.h: add `~UCDFunctions() override = default;` (review Correctness names both classes).
- ucdfunctions.md: fix the `decompose_compatability` typo (line 32); delete the "ucdtable.h ... remains in the tree" claim (lines 131-132 - the file does not exist, verified); replace the `decompose_compatability` paragraph with the honest stub disclosure (unimplemented by decision, returns 0, not a data claim); drop the four `unicode_funcs_t` references (lines 54, 61, 71, 82 - the struct was removed by HEAD).
- Stop: `qor_unicode` builds; doc-link check passes; grep shows ucdfunctions.md references neither `unicode_funcs_t` nor `ucdtable.h`.

## Delete the dead HarfBuzz ccc block

Units: `src/qor/essentials/text/unicode/combiningclass.h`, `docs/src/qor/essentials/text/unicode/combiningclass.md`.

- combiningclass.h: delete the HarfBuzz-derived block - the provenance comment (lines 90-102), the `HB_MODIFIED_COMBINING_CLASS_*` macros (lines 103-171) and the `_hb_modified_combining_class` table (lines 174-283). Verified dead: every reference in the tree is inside this file, and the only consumer (`modified_combining_class`) was removed by HEAD. The review flagged the 80-line comment block; the whole block goes because it is orphaned code, not just over-commented code.
- combiningclass.md: rewrite to the enum-only contract; note that the HarfBuzz modified-ccc table was removed as dead code and where its provenance rationale now lives (this doc).
- Stop: `qor_unicode` builds; grep shows zero references to `HB_MODIFIED_COMBINING_CLASS` or `_hb_modified_combining_class` outside the deleted block; doc-link check passes.

## Move the remaining long comments into docs

Units: `src/qor/essentials/text/unicode/fullcase.h`, `src/qor/essentials/text/unicode/fullcase.cpp`, `src/qor/essentials/text/unicode/unicodeproperty.h`, `docs/src/qor/essentials/text/unicode/fullcase.md`, `docs/src/qor/essentials/text/unicode/unicodeproperty.md`.

- fullcase.h: trim the 30-line block (lines 15-43) to at most 2 lines. fullcase.md already records the semantics (Default Case Algorithms, condition classification, most-specific-wins, context scans); verify and update only if the trim loses contract.
- fullcase.cpp: trim the six helper comment blocks (TagEquals, PrimaryLanguageSubtag, IsCasingContextToken, FinalSigmaContext, CccBoundaryBackward/CccBoundaryForward, ContextConditionMatches) to at most 2 lines each; fullcase.md already covers their semantics.
- unicodeproperty.h: trim the 7-line block (lines 10-16) to at most 2 lines; unicodeproperty.md already records the shape, provenance and drift control.
- Stop: `qor_unicode` builds; grep shows no comment longer than 2 lines in the three sources; doc-link check passes.

## Clean up orphaned and missing module docs

Units: `docs/src/qor/essentials/text/unicode/codepoint.md`, `docs/src/qor/essentials/text/unicode/range.md`, `docs/src/qor/essentials/text/unicode/ucdtables_gen.md`.

- codepoint.md: rewrite - `UNICODE_MAX` was removed by HEAD; the header is now just the `codepoint_t` typedef. Move the totality/sentinel statement to where it belongs (the accessor contract, recorded in ucdtables_gen.md).
- range.md: delete - `range.h` was removed by HEAD and no source remains; verified nothing includes it.
- ucdtables_gen.md: create - the generated file's contract, which ucdtables_gen.hh:3 has linked to since before the review: what tables it carries, the regeneration command (`tools/ucd-tables/gen_ucd_tables.py`, UCD 18.0.0), the GENERATED-FILE warning, and the invariants (per-accessor bounds and sentinels, CASE_UNMAPPED, the enum-validation contract with unicodeproperty.h).
- Stop: doc-link check passes (ucdtables_gen.hh:3 resolves); grep shows no `docs/src` reference to `range.h` or `UNICODE_MAX`.

## Wire the raw East_Asian_Width property

Units: `tools/ucd-tables/gen_ucd_tables.py`, `src/qor/essentials/text/unicode/unicodeproperty.h`, `src/qor/essentials/text/unicode/ucdtables_gen.hh` (regenerated), `test/text/test_unicode_functions.cpp`.

- gen_ucd_tables.py: add East_Asian_Width to the enumerated property set - the file is already parsed for `ucd_eaw`; add it to the property build, dispatch and value names (N/Na/W/F/A/H from PropertyValueAliases.txt). `--print-enum` re-emits the enum list.
- unicodeproperty.h: add `EAST_ASIAN_WIDTH` to the enum at the position `--print-enum` emits (the generator validates the enum against the generated set; ordinals are table-internal per unicodeproperty.md).
- Regenerate ucdtables_gen.hh: exit 0, property count 78 -> 79, every prior count unchanged.
- test_unicode_functions.cpp: cases pinning `property()` ordinals and `property_value_name` for N/Na/W/F/A/H, with codepoints verified against EastAsianWidth.txt (Na: e.g. U+0020; A: e.g. U+0041; H: e.g. a halfwidth form; W/F already pinned via `eastasian_width`). `eastasian_width()` cell-count mapping is unchanged.
- Stop: regeneration exits 0 with the property-count line at 79; `QORTest` runs `[OK](n/n)` exit 0.

## Close the test gaps

Child plan: `./CloseTheTestGaps/plan.md`. The review's Missing tests section, re-scoped against the verified state above: direct FullCaseMapping coverage (the "zero tests" claim is stale - the string surface is covered), out-of-range totality, general_category special classes, eastasian_width Na/A/H, mirroring non-BMP and identity, compose/decompose 64-bit path + three-part Hangul LVT + CompositionExclusions, full property coverage with the 7 uncovered enumerated name resolutions and the value-set round-trip, and numeric_value extremes (10^12 magnitudes, Roman numerals). `decompose_compatibility` gets no test pinning wrong values (deferred stub, see Decisions).

## Handoff

The root tree is terminal - all seven items are closed. Items 1-6 are Atomic leaves naming their artifacts, units and stop conditions; item 7 is Refined into a fully atomic subtree: `./CloseTheTestGaps/plan.md` (5 atomic test leaves + `./CloseTheTestGaps/CoverEveryProperty/plan.md`, six property slices and the value-set round-trip). The work itself is run from these plans with `/implement` or `/to-tickets`.

Deepest complete plan per item (pick one and run `/implement` or `/to-tickets` against it):

- Rebuild the func.h contract -> root item (atomic: destructor, comment move, func.md rewrite)
- Fix the UCDFunctions contract -> root item (atomic: destructor, doc fixes, stub disclosure)
- Delete the dead HarfBuzz ccc block -> root item (atomic: block deletion, combiningclass.md rewrite)
- Move the remaining long comments into docs -> root item (atomic: fullcase.h/.cpp, unicodeproperty.h trims)
- Clean up orphaned and missing module docs -> root item (atomic: codepoint.md, range.md deletion, ucdtables_gen.md creation)
- Wire the raw East_Asian_Width property -> root item (atomic: generator, enum, regeneration, tests)
- Close the test gaps -> `./CloseTheTestGaps/plan.md`, refined into atomic leaves: Test FullCaseMapping directly, Pin out-of-range totality, Pin property corner cases, Pin compose and decompose table paths, Pin numeric_value extremes, and Cover every property and value set (six property slices + the enumerated value-set round-trip).

Order matters: items 1-5 are independent. Land item 6 (East_Asian_Width) before `CoverEveryProperty`, so the enum and generator settle before the coverage leaves enumerate - after item 6 the enumerated set is 20, EAST_ASIAN_WIDTH joins the round-trip, and the coverage counts in the child plans read one higher.