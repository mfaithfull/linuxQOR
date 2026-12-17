---
Type: Plan
Title: "Compatibility decomposition"
Parent: ../plan.md
Level: 1
Cursor: 4
Items:
  - Title: Generate compatibility decomposition tables
    Status: Atomic
    Content:
  - Title: Implement decompose_compatibility
    Status: Atomic
    Content:
  - Title: Pin compatibility decomposition with tests
    Status: Atomic
    Content:
  - Title: Document the decompose_compatibility contract
    Status: Atomic
    Content:
---

## Goal

Generate compatibility decomposition data and implement `decompose_compatibility` (the stub returning 0), so the module can produce compatibility decompositions - required for NFK* normalization (root item 1) and compatibility-based folding.

## Resume

`Cursor: 4` - charted 17 Dec 2026 as the refinement of root item 2. All four leaves executed 17 Dec 2026: leaf 1 (generate data) added `build_compatibility_decomposition` to the generator, emitting 3901 entries with max length 18; leaf 2 (implement) replaced the stub with a binary search over the sparse sorted-key table; leaf 3 (tests) pinned U+FB01, U+2166, U+2460, none, and out-of-range; leaf 4 (docs) replaced the stub disclosure with the real contract. `qor_unicode` builds, `QORTest` runs `[OK](888/888)` exit 0. The item is complete.

## Context

Inherited from the root `../plan.md`: the review (`docs/qor_unicode_review.md`) Missing functionality section with the user's verdicts; the seven "Yes" items; East_Asian_Width already wired (f8338873); the module state after the review fixes (HEAD 61cbfa0e) - virtual destructors, the honest `decompose_compatibility` stub, 79 properties (20 enumerated incl. `EAST_ASIAN_WIDTH`), `ucd_enum_value_count`, `compose`/`decompose` (dm1/dm2), `compose_hangul`/`decompose_hangul`, the four Quick-Check properties, `FULL_COMPOSITION_EXCLUSION`, `DEFAULT_IGNORABLE_CODE_POINT`; `QORTest` 878/878. Normalization's NFKC/NFKD leaves (root item 1) are blocked on this item.

Compatibility-specific state: the generator's `build_decomposition` (gen_ucd_tables.py:411) parses `UnicodeData.txt` field 5 and skips tagged decompositions at lines 431-433 ("Compatibility decompositions carry a '<...>' tag; skip them."). It builds canonical dm1/dm2 (1-2 targets, Hangul syllables excluded) and composition exclusions. Compatibility decompositions can have any target count (1, 2, 3, ...), so a new variable-length table is required. `decompose_compatibility` (ucdfunctions.cpp:187-190) is the stub `return 0;`. Data: `UnicodeData.txt` field 5 entries carrying a `<...>` tag (~700 codepoints per the review); `extracted/DerivedDecompositionType.txt` cross-checks the compatibility type. Hangul syllables are algorithmic and excluded. In-tree ground truth: `UnicodeData.txt` field 5, `DerivedDecompositionType.txt`.

## Decisions

Inherited from the root, linked not restated: D3, D8, D17, D78, D177; the root's Test and verification state (build/test commands) and its fault/hang/exception debugging bullet (Decisions) are inherited too. Locked here:

- Data source: `UnicodeData.txt` field 5 entries starting with `<` (compatibility decompositions, any target count). `extracted/DerivedDecompositionType.txt` is an optional cross-check. Correction: `Jamo.txt` defines `Jamo_Short_Name` for algorithmic Hangul naming, not decompositions - the root's earlier "Jamo.txt for Hangul compatibility decomposition" note is superseded by this.
- Table shape: a per-codepoint variable-length compatibility decomposition sequence - a flat sequence array plus per-codepoint start/count, mirroring the existing `ucd_scx` / `ucd_nfkc_cf` patterns - emitted by the generator, never hand-edited.
- API: keep the existing `unsigned int decompose_compatibility(codepoint_t u, codepoint_t* decomposed)` signature (out-param, returns the count written; 0 = none). Document the maximum compatibility decomposition length so callers can size their buffer. The unsized out-param is a known API limitation (flagged for future hardening); the signature is not changed in this item.
- A 0 return now genuinely means "no compatibility decomposition" - the review's "cannot distinguish none from not implemented" is resolved by the implementation.
- This item fulfils FixQORUnicodeReview's deferral; leaf 4 removes the stub disclosure from func.md and ucdfunctions.md.
- Plan format: deep-planning tree per `docs/future/PLAN-FORMAT.md`.

## Generate compatibility decomposition tables

Units: `tools/ucd-tables/gen_ucd_tables.py`, regenerated `src/qor/essentials/text/unicode/ucdtables_gen.hh`.

- In `build_decomposition` (or a sibling builder), collect the `UnicodeData.txt` field 5 entries starting with `<` (compatibility decompositions, any target count); stop skipping them for the compatibility table. The canonical dm1/dm2 path keeps skipping tagged entries.
- Emit a per-codepoint variable-length compatibility decomposition table: a flat sequence array plus per-codepoint start/count (mirroring `ucd_scx` / `ucd_nfkc_cf`), plus a report line for the compatibility count. Hangul syllables stay algorithmically excluded.
- Regenerate `ucdtables_gen.hh`; the `// doc:` line survives; every prior count line is unchanged vs a captured baseline.
- Stop: regeneration exits 0; the compatibility table is emitted with its count (~700, exact from the generator); every prior count line unchanged; the `// doc:` line survives; doc-link check passes.

## Implement decompose_compatibility

Units: `src/qor/essentials/text/unicode/ucdfunctions.cpp`.

- Replace the stub: look up `u` in the generated compatibility table; write the decomposition sequence into `decomposed`; return the count written; 0 = no compatibility decomposition.
- Determine the maximum compatibility decomposition length from the generated table and document it (the buffer contract for callers).
- Totality: out-of-range `u` returns 0 with no read outside the table.
- Stop: `qor_unicode` builds; `QORTest` runs `[OK](n/n)` exit 0; verified against the compatibility table (cite rows - e.g. U+FB01 -> U+0066 U+0069, U+2166 -> U+0056 U+0049 U+0049); the maximum length is documented; no out-of-range table reads.

## Pin compatibility decomposition with tests

Units: `test/text/test_unicode_functions.cpp` (the codepoint API extends the existing file).

- Cases pinning compatibility decompositions on verified codepoints: U+FB01 (fi ligature) -> f+i, U+2166 (VII) -> V+I+I, a multi-target compatibility decomposition, a tagged non-`<compat>` one (e.g. `<circle>`/`<square>`), a "none" codepoint returning 0, and out-of-range totality.
- Ground truth (D177): every asserted sequence verified against the `UnicodeData.txt` field 5 tagged rows (cross-checked with `DerivedDecompositionType.txt`) before the assertion is written; cite the rows.
- Stop: `QORTest` runs `[OK](n/n)` exit 0 (current suite 878; record the new value); every case's ground truth is cited; out-of-range totality pinned.

## Document the decompose_compatibility contract

Units: `docs/src/qor/essentials/text/unicode/ucdfunctions.md`, `docs/src/qor/essentials/text/unicode/func.md`.

- Replace the stub disclosure ("unimplemented by decision, returns 0") with the real contract: returns the count of compatibility decomposition codepoints written; 0 = none; the maximum sequence length (buffer contract); out-of-range totality.
- func.md: update the `decompose_compatibility` disclosure to match.
- Stop: doc-link check passes; the docs match the implementation; no "unimplemented" disclosure remains for `decompose_compatibility`; no references to removed symbols.