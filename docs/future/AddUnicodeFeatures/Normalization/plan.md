---
Type: Plan
Title: "Normalization"
Parent: ../plan.md
Level: 1
Cursor: 5
Items:
  - Title: Add the normalize API surface
    Status: Atomic
    Content:
  - Title: Implement NFD and NFC
    Status: Atomic
    Content:
  - Title: Implement NFKC and NFKD
    Status: Atomic
    Content:
  - Title: Pin normalization with tests
    Status: Atomic
    Content:
  - Title: Document the Normalize contract
    Status: Atomic
    Content:
---

## Goal

Add a `Normalize()` entry point for NFC/NFD/NFKC/NFKD, built from the module's existing decomposition, composition, Hangul and Quick-Check data - the review's "biggest gap... there is simply no Normalize() entry point. Everything needed is already in the module."

## Resume

`Cursor: 5` - charted 17 Dec 2026 as the refinement of root item 1. All five leaves executed 17 Dec 2026: leaf 1 (API surface) added `normalization_form_t` and the pure-virtual `normalize` to the interface; leaf 2 (NFD/NFC) implemented canonical decomposition + canonical ordering + greedy recomposition; leaf 3 (NFKC/NFKD) implemented compatibility decomposition + canonical decomposition + canonical ordering + greedy recomposition; leaf 4 (tests) pinned all four forms with verified codepoints; leaf 5 (docs) recorded the full contract. `qor_unicode` builds, `QORTest` runs `[OK](888/888)` exit 0. The item is complete.

## Context

Inherited from the root `../plan.md`: the review (`docs/qor_unicode_review.md`) Missing functionality section with the user's verdicts; the seven "Yes" items; East_Asian_Width already wired (f8338873); the module state after the review fixes (HEAD 61cbfa0e) - virtual destructors, honest `decompose_compatibility` stub, 79 properties (20 enumerated incl. `EAST_ASIAN_WIDTH`), `ucd_enum_value_count`, `nfkc_case_fold`/`nfkc_simple_case_fold`, `compose`/`decompose` (dm1/dm2), `compose_hangul`/`decompose_hangul`, NFC_QC/NFD_QC/NFKC_QC/NFKD_QC, `FULL_COMPOSITION_EXCLUSION`, `DEFAULT_IGNORABLE_CODE_POINT`; `QORTest` 878/878.

Normalization-specific state: no `Normalize()` entry point exists. NFD/NFC are implementable now from the canonical decomposition tables (`decompose`, dm1/dm2) + canonical composition (`compose`) + Hangul arithmetic (`compose_hangul`/`decompose_hangul`) + `FULL_COMPOSITION_EXCLUSION`/`DEFAULT_IGNORABLE_CODE_POINT`. NFKC/NFKD additionally need compatibility decomposition, which the generator skips (gen_ucd_tables.py:427) and `decompose_compatibility` stubs - they are blocked on root item 2 (Compatibility decomposition) landing. In-tree UCD for ground truth: `UnicodeData.txt` (field 5 decompositions), `CompositionExclusions.txt`, `DerivedNormalizationProps.txt` (QC), `NormalizationCorrections.txt`, `Jamo.txt`, `HangulSyllableType.txt`, `extracted/DerivedDecompositionType.txt`. `NormalizationTest.txt` (the official normalization test suite) is NOT in-tree.

## Decisions

Inherited from the root, linked not restated: D3, D8, D17, D78, D177; the root's Test and verification state (build/test commands) and its fault/hang/exception debugging bullet (Decisions) are inherited too. Locked here:

- API shape: a per-codepoint out-param method matching the existing `case_fold`/`nfkc_case_fold` style - `virtual unsigned int normalize(codepoint_t _unicode, normalization_form_t form, codepoint_t* out) = 0;` returning the written length, with `enum class normalization_form_t { NFC, NFD, NFKC, NFKD };`. Pure virtual, consistent with the interface's all-pure-virtual style; `UCDFunctions` is the only in-tree implementer, so adding the method breaks nothing in-tree.
- Scope: per-codepoint normalization only. String-level/sequence normalization (canonical ordering and composition across a whole string) is out of scope for this item - a possible future extension, pairable with the root's string-level case-folding driver (item 3). Recorded so the boundary is explicit, not silent.
- Ground truth (D177): verified against the in-tree UCD (`UnicodeData.txt` field 5, `CompositionExclusions.txt`, `DerivedNormalizationProps.txt`, `NormalizationCorrections.txt`). `NormalizationTest.txt` is not in-tree; the official suite would have to be added under `ucd/` to be used - flagged as an optional follow-up, not a dependency. In-tree tables are the ground truth for this item's tests.
- NFKC/NFKD are blocked on root item 2 (Compatibility decomposition); the NFD/NFC leaf proceeds without it.
- Plan format: deep-planning tree per `docs/future/PLAN-FORMAT.md`.

## Add the normalize API surface

Units: `src/qor/essentials/text/unicode/func.h`, `src/qor/essentials/text/unicode/ucdfunctions.h`, `docs/src/qor/essentials/text/unicode/func.md`, `docs/src/qor/essentials/text/unicode/ucdfunctions.md`.

- func.h: add `enum class normalization_form_t { NFC, NFD, NFKC, NFKD };` and `virtual unsigned int normalize(codepoint_t _unicode, normalization_form_t form, codepoint_t* out) = 0;` to `IUnicodeFunctions` (out-param style; returns the written length; totality - every codepoint and form yields a sequence, out-of-range follows the established sentinel/identity pattern).
- ucdfunctions.h: declare the `override`.
- Docs: record the API shape, the four forms, and totality (a disclosure now; the implementation contracts land with the Document leaf).
- Stop: `qor_unicode` builds; doc-link check passes (`-Paths` on both headers); no comment longer than 2 lines in the touched headers.

## Implement NFD and NFC

Units: `src/qor/essentials/text/unicode/ucdfunctions.cpp`.

- NFD: canonical decomposition - recursively walk `decompose` (dm1/dm2) plus `decompose_hangul` for syllables, writing the canonical decomposition sequence into `out`, ordered by combining class (canonical ordering).
- NFC: decompose to canonical form, then recompose greedily with `compose`/`compose_hangul`, skipping any codepoint in `FULL_COMPOSITION_EXCLUSION`; canonical ordering of the result.
- Reuse the existing tables and helpers; do not duplicate data. Not blocked - the canonical tables are present.
- Stop: `qor_unicode` builds; `QORTest` runs `[OK](n/n)` exit 0 (existing suite still green); NFD/NFC spot-verified against `UnicodeData.txt` decompositions and `CompositionExclusions.txt` (cite the rows); no out-of-range table reads.

## Implement NFKC and NFKD

Units: `src/qor/essentials/text/unicode/ucdfunctions.cpp`.

- NFKD: compatibility decomposition walk - `decompose_compatibility` (once root item 2 lands and returns real data) combined with canonical decomposition, canonically ordered.
- NFKC: NFKD, then canonical composition (same recompose path as NFC).
- BLOCKED: depends on root item 2 (Compatibility decomposition) - `decompose_compatibility` must return real compatibility data first. Do not implement against the stub.
- Stop: `QORTest` runs `[OK](n/n)` exit 0; NFK* verified against the compatibility decomposition table once item 2 lands (cite rows); no out-of-range table reads.

## Pin normalization with tests

Units: `test/text/test_unicode_functions.cpp` (the codepoint API extends the existing file, per the CloseTheTestGaps precedent).

- Cases pinning all four forms on verified codepoints: canonical decomposition (e.g. U+00C0 -> U+0041 U+0300), composition round-trip, Hangul LVT composition/decomposition, a `CompositionExclusions` codepoint (e.g. U+2126 OHM SIGN), Quick-Check interactions, out-of-range totality, and identity for already-normalized codepoints.
- Ground truth (D177): every asserted sequence verified against `UnicodeData.txt` field 5, `CompositionExclusions.txt`, `DerivedNormalizationProps.txt` and `NormalizationCorrections.txt` before the assertion is written; cite the rows. `NormalizationTest.txt` is not in-tree - in-tree tables are the ground truth (see Decisions).
- Stop: `QORTest` runs `[OK](n/n)` exit 0 (current suite 878; record the new value); every form has at least one case; ground truth cited per case.

## Document the Normalize contract

Units: `docs/src/qor/essentials/text/unicode/func.md`, `docs/src/qor/essentials/text/unicode/ucdfunctions.md`.

- Record: the `normalize()` API shape and `normalization_form_t`; the four forms; totality (out-of-range behaviour); NFD/NFC built from the canonical tables; NFKC/NFKD's dependency on compatibility decomposition; canonical ordering; `FULL_COMPOSITION_EXCLUSION` handling; and the per-codepoint scope boundary (string-level normalization out of scope).
- Stop: doc-link check passes; the docs match the implementation and reference no removed symbols; no comment longer than 2 lines leaks back into the headers.