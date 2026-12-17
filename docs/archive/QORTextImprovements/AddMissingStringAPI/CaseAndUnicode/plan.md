---
Type: Plan
Title: "Case and Unicode"
Parent: "../plan.md"
Level: 2
Cursor: 4
Items:
  - Title: Add ASCII case conversion and code-point property queries to abstractstring.h
    Status: Atomic
    Content:
  - Title: Update the abstractstring doc mirror
    Status: Atomic
    Content:
  - Title: Add case and Unicode tests
    Status: Atomic
    Content:
  - Title: Run the QORTest gate
    Status: Atomic
    Content:
---

## Goal

Add the case and Unicode surface review Section C reports missing: ToUpper/ToLower and code-point property queries on strings, connecting the string layer to the `unicode/` headers it currently does not use.

## Context

Inherited from AddMissingStringAPI (Level 1), which inherits the root plan (15 Dec 2026):

- Root goal: fix the qor_text review defects in the section E priority order, then add the missing string API surface (section C). This is the last item, so it assumes the sibling fixes have landed.
- Locked decisions: verification is D3 (compiler as judge), D8 (no ctest), D78 (cmakebuild only), D17 (x64 only). The gate is `QORTest`; the string tests are already wired (test/CMakeLists.txt:76-79) - no CMake change for these tests.
- Sibling capability groups: Comparison; Mutation; Search and inspection; Numeric conversion; Interop and conversion; Registry lookup.
- Dependency: case conversion and property queries decode code points through the codec, relying on the sibling "Fix the unit-count confusion" (A2).

Evidence (docs/text_review.md section C, re-read 15 Dec 2026; code re-read 16 Dec 2026):

- "Case and Unicode: no ToUpper/ToLower (locale-aware), no normalization (NFC/NFD), no code-point property queries on strings - the unicode/ headers (scripts, general category, combining class) exist but the string layer uses none of them."
- What `unicode/` actually provides (re-read 16 Dec 2026): `IUnicodeFunctions`/`UCDFunctions` (unicode/ucdfunctions.h:12-82, unicode/func.h:17-28) expose `combining_class`, `eastasian_width`, `general_category`, `mirroring`, `script`, and pair `compose`/`decompose` (Hangul-centric, ucdfunctions.h:37-80). `general_category_t` (unicode/generalcategory.h:11-43) includes UPPERCASE_LETTER (Lu), LOWERCASE_LETTER (Ll), TITLECASE_LETTER (Lt), SPACE_SEPARATOR (Zs), etc. `script` (unicode/scripts.h:29+) is a full script enum. `UCDFunctions` is a concrete class with .cpp implementations (unicode/ucdfunctions.cpp:27-131); there is no in-tree singleton, so the string layer holds a function-local static instance.
- What `unicode/` does NOT provide: any Unicode case-mapping table (no ToUpper/ToLower data) and any canonical decomposition/composition tables beyond the Hangul pair compose/decompose. So full NFC/NFD normalization and Unicode case mapping have no data source in-tree.

Build, run and test facts (so no research is needed at the gate):

- **Build**: `cmake -S . -B cmakebuild -DCMAKE_BUILD_TYPE=Debug`, then `cmake --build cmakebuild --target QORTest --config Debug`. Re-run the configure step after any CMakeLists.txt change (D78); this plan changes no CMakeLists.txt. `cmakebuild` is the only CMake tree; `build/` holds IDE project files and is never configured or built.
- **Run**: from the exe's own output directory - `cmakebuild\test\Debug\QORTest.exe`. Green = `[OK](n/n)` in the output **and** shell exit code 0 (D8: no ctest, no `add_test`).
- **The gate is the whole suite**: `QORTest` is one executable over the entire test tree (test/CMakeLists.txt:5-81). A failure in any other area fails this gate - read the failing case name before assuming your edit caused it.
- **Constructing a test case**: a case is `qor_pp_test_case(name) { ... }` from `src/qor/tdd/tdd.h`; the macro auto-registers through `AutoReg` (src/qor/tdd/test/testmacros.h:7-10), so there is no registration list to edit. Case names are camelCase; every assertion chains a proposition (`qor_pp_assert_that(expr).isEqualTo(...)`); assert on observable API state, not internals.
- **No new test file is needed here**: `test/text/test_utf8string.cpp` (:78) is already wired, so this item edits an existing file and needs no CMake change.

## Decisions

- **ToUpper/ToLower scope**: ASCII-only case mapping (a-z <-> A-Z) for now. Unicode full case mapping is deferred - there is no case-conversion data in `unicode/`, and adding it is a new-data effort outside this item. The item states the ASCII scope explicitly so the gap is not silent. Each returns a new string with the mapped case, encoded through the codec.
- **Normalization scope**: full NFC/NFD is deferred - the canonical decomposition and composition-exclusion tables are not in-tree. What exists is the Hangul pair `compose`/`decompose` (unicode/ucdfunctions.h:37-80); this item does not expose a Hangul convenience and does not claim NFC/NFD - recorded as a deferred data gap.
- **Code-point property queries**: expose the existing `unicode/` functions as string-level queries over decoded code points - `IsUpper`/`IsLower`/`IsLetter`/`IsSpace` via `general_category` (UPPERCASE_LETTER/LOWERCASE_LETTER/TITLECASE_LETTER/SPACE_SEPARATOR), `ScriptOf`, `CombiningClass`, `EastAsianWidth`. These delegate to `qor::unicode::UCDFunctions` through a function-local static instance (no in-tree singleton exists); no new data is needed.
- **Placement**: the string-level methods go in abstractstring.h; abstractstring.h includes the `unicode/` headers (ucdfunctions.h).
- **Out of scope**: Unicode case mapping (no data); NFC/NFD normalization (no data); locale-aware case (the review's "locale-aware" phrasing is not achievable without case data - ASCII is the delivered scope); caseless matching; a Hangul compose/decompose convenience.

## Add ASCII case conversion and code-point property queries to abstractstring.h

Edit abstractstring.h only (include `src/qor/essentials/text/unicode/ucdfunctions.h`), in one coherent change, adding these enumerated members: `ToUpper()`/`ToLower()` returning a new string with ASCII case mapped (a-z <-> A-Z), encoded through the codec; and code-point property queries over the decoded sequence - `IsUpper`, `IsLower`, `IsLetter`, `IsSpace` (via `general_category`), `ScriptOf`, `CombiningClass`, `EastAsianWidth` - delegating to a function-local static `qor::unicode::UCDFunctions` instance. Nine units of one kind over one named artifact - within the leaf budget. Stop condition: `QORTest` builds via cmakebuild (D78) - the methods instantiate for UTF8String and call into the unicode layer.

## Update the abstractstring doc mirror

Edit `docs/src/qor/essentials/text/abstractstring.md` to record the new surface: ToUpper/ToLower are ASCII-only (Unicode case mapping deferred for lack of in-tree data); property queries delegate to `qor::unicode::UCDFunctions`; NFC/NFD normalization is not provided (deferred data gap). Stop condition: re-read of the mirror reflects the additions and the stated gaps.

## Add case and Unicode tests

Add test cases to `test/text/test_utf8string.cpp` (test/CMakeLists.txt:78): ToUpper/ToLower on ASCII (and a multibyte character passes through unchanged, documenting the ASCII scope); IsUpper/IsLower/IsLetter/IsSpace on ASCII and a multibyte letter; ScriptOf distinguishes Latin vs Cyrillic vs Greek; CombiningClass/EastAsianWidth return plausible values for known code points. Stop condition: `QORTest` builds with the new fixtures listed.

## Run the QORTest gate

Build `QORTest` via cmakebuild (D78) and run the executable (D8: no ctest). Stop condition: exit 0 with the case/Unicode fixtures included.

## Resume

`Cursor: 4` - all four items are executed, but item 1 landed **reduced in scope by user decision**: only `ToUpper`/`ToLower` shipped. The code-point property queries are deferred, not done. The deferral and its reasons graduated to `docs/agent/decisions/D173.md`.

- **Add ASCII case conversion and code-point property queries to abstractstring.h**: `ToUpper()`/`ToLower()` landed with a private `CaseMapped(bool toUpper)` helper. ASCII-only (`a-z` <-> `A-Z`, a 32 offset); each code point is decoded through the codec and re-encoded into a fresh buffer, so a multi-unit code point survives the round trip and the character count is preserved. Non-ASCII passes through unchanged. **The property queries (`IsUpper`/`IsLower`/`IsLetter`/`IsSpace`, `ScriptOf`, `CombiningClass`, `EastAsianWidth`) were NOT implemented** - see the blocker below.
- **Update the abstractstring doc mirror**: Operations records the ASCII scope, the codec round-trip, and the property-query deferral with its data/link reasons.
- **Add case and Unicode tests**: three fixtures in `test/text/test_utf8string.cpp` (ASCII mapping with idempotence and length; non-ASCII pass-through on `a€Bć`; empty string). No CMake change.
- **Run the QORTest gate**: `[OK](796/796)`, exit 0, all three fixtures passing individually.

### The blocker that reduced the scope

The plan's approach - delegate the property queries to a function-local static `qor::unicode::UCDFunctions` instance - is not buildable, and the plan forbids a CMakeLists change. Three verified facts:

1. `qor_unicode` is not linked into anything on this path: `qor_text` links only `qor_module qor_host qor_reporting`, and `QORTest`'s Windows link line has `qor_text` but not `qor_unicode`. No `qor_unicode.lib` import library exists in `cmakebuild` - `CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS` is OFF and nothing is `dllexport`'d, so the DLL exports nothing.
2. Verified by probe rather than reading: a TU instantiating `UCDFunctions` compiles (`CL_EXIT=0`) but fails to link with `LNK2001` x 8 / `LNK1120`. The failure is at link time, exactly where the no-CMakeLists constraint bites.
3. `combining_class` and `eastasian_width` are commented out in `ucdfunctions.cpp:26-35`, and `EastAsianWidth` has no data table at all (`ucdtable.h` provides only `ucd_gc`, `ucd_ccc`, `ucd_bmg`, `ucd_sc`, `ucd_dm`; the commented stub returned `1` unconditionally). So the plan's "no new data is needed" was wrong for `EastAsianWidth`.

Three ways forward are recorded in D173 for whoever picks this up: uncomment and link (changes the module dependency graph, contradicts the plan's constraint); bypass `UCDFunctions` by including `ucdtable.h` directly (no linking, but a 205 KB generated header in every TU that includes `abstractstring.h`, and `EastAsianWidth` still impossible); or ship case only - what this decision took.

Deferred, unchanged: Unicode case mapping and NFC/NFD normalization (no in-tree data); locale-aware case; caseless matching.