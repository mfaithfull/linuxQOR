---
Type: Plan
Title: "Runtime UCD version reporting"
Parent: ../plan.md
Level: 1
Cursor: 0
Items:
  - Title: Emit the UCD version constant in the generator
    Status: Atomic
    Content:
  - Title: Add the UcdVersion accessor
    Status: Atomic
    Content:
  - Title: Pin the version reporting with tests
    Status: Atomic
    Content:
  - Title: Document the version reporting contract
    Status: Atomic
    Content:
---

## Goal

Make the module report its UCD version - the review's "tables are pinned to 18.0.0 but the module cannot report it." Emit the version the generator already reads into the generated tables and expose it through a public accessor.

## Resume

`Cursor: 0` - charted 17 Dec 2026 as the refinement of root item 7. All four items are Atomic leaves; the subtree is terminal and the plan is execution-ready. Order matters: leaf 1 (the generator emits the constant and the header is regenerated) before leaf 2 (the accessor reads the constant); leaf 3 (tests) after leaf 2; leaf 4 (docs) last. This is the smallest item in the tree - no new UCD data, one generated constant, one free function.

## Context

Inherited from the root `../plan.md`: the review (`docs/qor_unicode_review.md`) Missing functionality section with the user's verdicts; the module state after the review fixes (HEAD 61cbfa0e); `QORTest` 878/878. Siblings: Normalization, Compatibility decomposition, String-level case folding, Collation and Decimal API are refined, subtrees terminal; Variation sequence application is deferred (needs shaping).

Version-reporting-specific state: the generator reads the UCD version from `ucd/ReadMe.txt` via `read_ucd_version` (`tools/ucd-tables/gen_ucd_tables.py:203-212`, regex `version\s+([0-9.]+)` -> "18.0.0"), called once in `generate()` (`:1109`). It is currently used only as a comment line in the generated header (`:1231`, "Source: UCD 18.0.0.") and printed to stdout (`:1591`) - never as a machine-readable constant. `ucdtables_gen.hh` is namespace `qor::unicode`, already includes `<string_view>`, and uses `static const` arrays for its tables; it is included by exactly one qor_unicode TU (`ucdfunctions.cpp`) and by the test TU (`test/text/test_unicode_functions.cpp`, for `ucd_enum_value_count`). `IUnicodeFunctions` is per-codepoint and all-pure-virtual, exported for external implementers. `ucd/ReadMe.txt:6` carries "version 18.0.0".

## Decisions

Inherited from the root, linked not restated: D3, D8, D17, D78, D177; the root's Test and verification state (build/test commands) and its fault/hang/exception debugging bullet (Decisions) are inherited too. Locked here:

- **Version source:** the generator already reads it (`read_ucd_version`, gen_ucd_tables.py:203). This item emits that same value as a constant instead of only a comment; no new parsing and no second source of truth.
- **Constant form:** `static constexpr std::string_view ucd_version = "18.0.0";` in namespace `qor::unicode` in the generated header `ucdtables_gen.hh`, near the top of the namespace body. `static constexpr` matches the generator's `static const` array style and gives internal linkage, so it is safe across the TUs that include the header. The existing "Source: UCD" comment stays.
- **Accessor shape:** a free function `qor::unicode::UcdVersion()` returning `std::string_view`, NOT a method on `IUnicodeFunctions`. The version is a module-level fact, not a per-codepoint property; the interface is all-pure-virtual and exported for external implementers, so a non-codepoint pure virtual would be inconsistent and break them. Free functions are the module's established module/string-level surface (`FullCaseMapping`, `CaseFoldMapping`, `ParseDecimal`). Declared in `ucdfunctions.h`, defined in `ucdfunctions.cpp` - the one TU that includes `ucdtables_gen.hh`, so the definition reads the constant without duplicating the version literal (no drift). `func.h` was considered and rejected: it is the pure per-codepoint interface, not the place for a module-level accessor.
- **Naming:** `UcdVersion` - PascalCase free function, parallels `FullCaseMapping`/`CaseFoldMapping`. Rejected: `ucd_version` (shadows the generated constant), `GetUcdVersion` (the module uses no Get prefix), an interface method (not per-codepoint).
- **Return type:** `std::string_view` - the version label as the generator holds it. Structured major/minor/patch parsing is out of scope for this item (a follow-up if a caller needs numeric comparison); the module's value types already use `std::string_view` (`special_casing_mapping_t::description`, `standardized_variant_t::description`).
- **Ground truth (D177):** the version is verified against `ucd/ReadMe.txt` ("version 18.0.0", ucd/ReadMe.txt:6) at authoring time; the test pins "18.0.0". A UCD upgrade updates the generated constant and the test assertion together - the pin is the upgrade alarm.
- Plan format: deep-planning tree per `docs/future/PLAN-FORMAT.md`.

## Emit the UCD version constant in the generator

Units: `tools/ucd-tables/gen_ucd_tables.py`, `src/qor/essentials/text/unicode/ucdtables_gen.hh` (regenerated).

- In `generate()`, append `static constexpr std::string_view ucd_version = "<version>";` (namespace `qor::unicode`) near the top of the generated header's namespace body, using the `version` value `read_ucd_version` already returns. Keep the existing "Source: UCD" comment.
- Regenerate: `python tools/ucd-tables/gen_ucd_tables.py --ucd-dir src/qor/essentials/text/unicode/ucd --scripts-h src/qor/essentials/text/unicode/scripts.h --property-h src/qor/essentials/text/unicode/unicodeproperty.h --out src/qor/essentials/text/unicode/ucdtables_gen.hh`.
- Stop: the generator run exits 0; `ucdtables_gen.hh` carries `ucd_version` equal to the ReadMe version ("18.0.0"); `qor_unicode` still builds; no hand-edit of the generated header (the change lives in the generator, per ucdtables_gen.md "GENERATED FILE").

## Add the UcdVersion accessor

Units: `src/qor/essentials/text/unicode/ucdfunctions.h`, `src/qor/essentials/text/unicode/ucdfunctions.cpp`.

- ucdfunctions.h: declare `qor_pp_module_interface(QOR_UNICODE) std::string_view UcdVersion();` beside the `UCDFunctions` class, with a comment of at most 2 lines pointing at ucdfunctions.md.
- ucdfunctions.cpp: define `std::string_view UcdVersion() { return ucd_version; }` - reading the generated constant, never a duplicated literal.
- Stop: `qor_unicode` builds; `QORTest` runs `[OK](n/n)` exit 0 (existing suite still green); doc-link check passes (`-Paths` on ucdfunctions.h); no comment longer than 2 lines in the touched header.

## Pin the version reporting with tests

Units: `test/text/test_unicode_functions.cpp` (extends the existing file, per the CloseTheTestGaps precedent; already wired, no CMake change).

- Case: `UcdVersion()` returns "18.0.0" (the pinned UCD version), and is non-empty. Ground truth (D177): verified against `ucd/ReadMe.txt:6` ("version 18.0.0") before the assertion is written; cite the row. Note in the test that a UCD upgrade updates both the generated constant and this assertion together.
- Stop: `QORTest` runs `[OK](n/n)` exit 0 (current suite 878; record the new value); the version string is asserted, not just its emptiness; ground truth cited.

## Document the version reporting contract

Units: `docs/src/qor/essentials/text/unicode/ucdfunctions.md`, `docs/src/qor/essentials/text/unicode/ucdtables_gen.md`.

- Record: the `UcdVersion()` free function and its `FullCaseMapping` parallel (a module-level accessor, not an interface method); that the version is a module fact, not per-codepoint, so it is not on `IUnicodeFunctions`; the generated `ucd_version` constant and that it is the single source of truth (the accessor reads it, no duplicated literal); and that a UCD upgrade regenerates the constant and updates the test pin together.
- Stop: doc-link check passes; the docs match the implementation and reference no removed symbols; no comment longer than 2 lines leaks back into the headers.