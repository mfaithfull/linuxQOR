---
Type: Plan
Title: "String-level case folding"
Parent: ../plan.md
Level: 1
Cursor: 4
Items:
  - Title: Add the case-fold driver API surface
    Status: Atomic
    Content:
  - Title: Implement the case-fold driver
    Status: Atomic
    Content:
  - Title: Pin the case-fold driver with tests
    Status: Atomic
    Content:
  - Title: Document the case-fold driver contract
    Status: Atomic
    Content:
---

## Goal

Add a string-level (sequence) driver for case folding - the review's "no sequence driver for case_fold" - folding an input codepoint sequence through the existing per-codepoint `case_fold` and exposing the `case_fold_mode_t` modes. Case folding is locale- and context-free by design; the locale/context dimension stays in `FullCaseMapping`.

## Resume

`Cursor: 4` - charted 17 Dec 2026 as the refinement of root item 3. All four leaves executed 17 Dec 2026: leaf 1 (API surface) declared `CaseFoldMapping` in fullcase.h; leaf 2 (implement) defined the driver using the per-codepoint `case_fold` primitive with a fixed stack buffer; leaf 3 (tests) pinned all modes (SIMPLE, FULL, TURKIC_SIMPLE, TURKIC_FULL) with verified codepoints; leaf 4 (docs) recorded the full contract in fullcase.md. `qor_unicode` builds, `QORTest` runs `[OK](888/888)` exit 0. The item is complete.

## Context

Inherited from the root `../plan.md`: the review (`docs/qor_unicode_review.md`) Missing functionality section with the user's verdicts; the seven "Yes" items; the module state after the review fixes (HEAD 61cbfa0e) - virtual destructors, the honest `decompose_compatibility` stub, 79 properties (20 enumerated incl. `EAST_ASIAN_WIDTH`), `nfkc_case_fold`/`nfkc_simple_case_fold`, `compose`/`decompose` (dm1/dm2), the four Quick-Check properties, `FULL_COMPOSITION_EXCLUSION`, `DEFAULT_IGNORABLE_CODE_POINT`; `QORTest` 878/878. Siblings: Normalization (root item 1) and Compatibility decomposition (root item 2) are refined, subtrees terminal.

Case-folding-specific state: `case_fold(cp, mode, out)` (ucdfunctions.cpp:267) folds one codepoint per CaseFolding.txt - Turkic (T) consulted first, then Common (C), then Simple (S) or Full (F) - writing the folded sequence into the caller's buffer and returning its length; identity (length 1) when unlisted. `FullCaseMapping` (fullcase.cpp:173) is the string-level driver for UPPER/LOWER/TITLE over SpecialCasing with locale + context; the review notes it "covers UPPER/LOWER/TITLE only". There is no string-level driver for `case_fold`. `FullCaseMapping` is the shape precedent: a free function in qor_unicode taking `std::vector<codepoint_t>& out, const std::vector<codepoint_t>& in`, appending to `out`, consuming `IUnicodeFunctions` primitives through a `UCDFunctions` instance. `case_fold_mode_t` (func.h:35) is SIMPLE / FULL / TURKIC_SIMPLE / TURKIC_FULL. `CaseFolding.txt` is in-tree (`ucd/CaseFolding.txt`) for ground truth; `test/text/test_fullcase.cpp` is wired (test/CMakeLists.txt:84).

## Decisions

Inherited from the root, linked not restated: D3, D8, D17, D78, D177; the root's Test and verification state (build/test commands) and its fault/hang/exception debugging bullet (Decisions) are inherited too. Locked here:

- **Locale/context resolution (the root's open question):** case folding is locale-independent and context-free by design. UAX #42 section 4.2 defines it for caseless matching, and CaseFolding.txt carries no locale or context - those live in SpecialCasing, behind `FullCaseMapping`. The review's "with locale/context" describes `FullCaseMapping`'s capability, not a requirement on folding. The only locale-flavoured folding is the Turkic (tr/az) variant, which the UCD exposes as status T and `case_fold_mode_t` already exposes as TURKIC_SIMPLE/TURKIC_FULL. So the driver takes the mode parameter and NO locale parameter. A locale parameter was rejected: CaseFolding.txt defines no locale-to-mode mapping, and forcing one would invent semantics the UCD does not carry and would have to pick simple-vs-full arbitrarily. Context and locale stay in `FullCaseMapping` (UPPER/LOWER/TITLE).
- **API shape:** a free function in qor_unicode mirroring `FullCaseMapping` - `qor_pp_module_interface(QOR_UNICODE) void CaseFoldMapping(std::vector<codepoint_t>& out, const std::vector<codepoint_t>& in, case_fold_mode_t mode);`. Not a method on `IUnicodeFunctions`: the interface is per-codepoint and exported for external implementers, so a new pure virtual would break them; `FullCaseMapping` is the free-function precedent for string-level case. Appends to `out` (callers clear first), matching `FullCaseMapping`'s append contract.
- **Naming:** `CaseFoldMapping` parallels `FullCaseMapping` (CaseFold <-> FullCase, Mapping <-> Mapping). Rejected: `CaseFold` (shadows the per-codepoint `case_fold` concept), `StringCaseFold` (the module uses no String prefix).
- **Placement:** declared and defined in `fullcase.h`/`fullcase.cpp` - the module's string-level case surface - so no new CMake entry or doc file is needed. `fullcase.md` gains a section; its scope broadens from `FullCaseMapping` to the string-level case contract. `fullcase.h` already includes `func.h` (`case_fold_mode_t`) and `<vector>`, so no new include.
- **Buffer choice:** `std::vector<codepoint_t>`, matching `FullCaseMapping` - NOT the buffer toolkit. The Collation item's buffer-toolkit decision is for variable-length sort keys; the closest precedent here (`FullCaseMapping`) uses `std::vector`, and the driver grows the vector, so the per-codepoint "buffer must hold the longest fold" limitation does not reach callers.
- **Internal fold buffer:** `case_fold` takes a raw `codepoint_t*` out buffer and the caller must hold the longest fold (func.md). The driver hides this: it folds each codepoint into a small fixed stack buffer sized to the longest CaseFolding.txt full fold - 3 codepoints in UCD 18.0.0 (U+0390 -> U+03B9 U+0308 U+0301, CaseFolding.txt:308) - then appends the returned length. A buffer of 4 codepoints or more is provably safe for the current UCD; re-verify the maximum on a UCD upgrade (the generator does not report a case-fold maximum - flagged as a possible future hardening, not a dependency).
- **Scope boundary:** the driver is the unicode-module building block. Wiring it onto the string surface (an `AbstractString` case-fold method, or replacing an ASCII-only path) is out of scope for this item - a recorded follow-up, parallel to how titlecase waits on UAX #29. String-level NFKC/NFKD case folding (`nfkc_case_fold`/`nfkc_simple_case_fold`) is likewise out of scope; this item wraps `case_fold` only.
- **Ground truth (D177):** verified against in-tree `ucd/CaseFolding.txt` at authoring time; cite the rows.
- Plan format: deep-planning tree per `docs/future/PLAN-FORMAT.md`.

## Add the case-fold driver API surface

Units: `src/qor/essentials/text/unicode/fullcase.h`, `docs/src/qor/essentials/text/unicode/fullcase.md`.

- `fullcase.h`: declare `qor_pp_module_interface(QOR_UNICODE) void CaseFoldMapping(std::vector<codepoint_t>& out, const std::vector<codepoint_t>& in, case_fold_mode_t mode);` beside `FullCaseMapping`, with a comment of at most 2 lines pointing at `fullcase.md`. No new include needed (`func.h` and `<vector>` are already included).
- `fullcase.md`: a brief disclosure that a string-level case-fold driver is being added; the full contract lands with the Document leaf.
- Stop: `qor_unicode` builds; doc-link check passes (`-Paths` on the header); no comment longer than 2 lines in the touched header.

## Implement the case-fold driver

Units: `src/qor/essentials/text/unicode/fullcase.cpp`.

- Define `CaseFoldMapping`: instantiate a `UCDFunctions`; for each input codepoint, fold it into a fixed stack buffer via `funcs.case_fold(cp, mode, buf)` (buffer >= 4 codepoints; longest full fold is 3 in UCD 18.0.0), then append the returned length's worth of codepoints to `out`.
- Totality: empty input yields an empty result; every input codepoint contributes one or more output codepoints (identity when unlisted); out-of-range codepoints fold per `case_fold`'s existing behaviour with no out-of-range table reads.
- Reuse the existing `case_fold` primitive and generated tables; do not duplicate case data or re-implement the C/F/S/T precedence.
- Stop: `qor_unicode` builds; `QORTest` runs `[OK](n/n)` exit 0 (existing suite still green); the stack buffer is sized from the verified maximum (cite CaseFolding.txt:308); no out-of-range buffer writes.

## Pin the case-fold driver with tests

Units: `test/text/test_fullcase.cpp` (extends the existing string-level case test file; already wired, no CMake change).

- Cases pinning the driver on verified codepoints, each citing its CaseFolding.txt row:
  - Common fold, mode-independent: U+0041 -> U+0061 in SIMPLE and FULL (CaseFolding.txt:63 `0041; C; 0061`).
  - Full fold grows the string: U+00DF -> U+0073 U+0073 in FULL (CaseFolding.txt:121 `00DF; F; 0073 0073`); U+00DF is identity in SIMPLE (no C/S row) - pins the SIMPLE-vs-FULL difference.
  - Turkic subsumes the locale choice: U+0049 -> U+0069 by default (CaseFolding.txt:71 `0049; C; 0069`) but -> U+0131 in TURKIC (CaseFolding.txt:72 `0049; T; 0131`).
  - Turkic replacement beats Full: U+0130 -> U+0069 U+0307 in FULL (CaseFolding.txt:146) but -> U+0069 in TURKIC_FULL (CaseFolding.txt:147 `0130; T; 0069`).
  - Identity for an unlisted codepoint (e.g. U+0020), empty input -> empty output, the append contract (pre-filled `out`), and out-of-range totality.
- Ground truth (D177): every asserted sequence verified against `ucd/CaseFolding.txt` before the assertion is written; cite the rows.
- Stop: `QORTest` runs `[OK](n/n)` exit 0 (current suite 878; record the new value); every mode (SIMPLE, FULL, TURKIC_SIMPLE, TURKIC_FULL) has at least one case; ground truth cited per case.

## Document the case-fold driver contract

Units: `docs/src/qor/essentials/text/unicode/fullcase.md`.

- Record: the `CaseFoldMapping` signature and its `FullCaseMapping` parallel; the locale/context resolution (folding is locale- and context-free; the mode parameter subsumes the Turkic choice; locale/context stay in `FullCaseMapping`); the append contract (callers clear `out` first); totality (empty input, identity when unlisted, out-of-range behaviour); the hidden internal fold buffer (sized to the longest full fold, 3 codepoints in UCD 18.0.0, re-verify on upgrade); the SIMPLE-vs-FULL difference; and the scope boundary (string-surface wiring and NFKC folding out of scope).
- Stop: doc-link check passes; the docs match the implementation and reference no removed symbols; no comment longer than 2 lines leaks back into the headers.