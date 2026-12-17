---
Type: Plan
Title: "Comparison"
Parent: "../plan.md"
Level: 2
Cursor: 4
Items:
  - Title: Add the comparison operators and std::hash to abstractstring.h
    Status: Atomic
    Content:
  - Title: Update the abstractstring doc mirror
    Status: Atomic
    Content:
  - Title: Add comparison tests
    Status: Atomic
    Content:
  - Title: Run the QORTest gate
    Status: Atomic
    Content:
---

## Goal

Give the string classes the comparison surface review Section C reports missing: `operator!=`, the relational operators, cross-encoding comparison, comparison against `const CharT*`/std strings, and a `std::hash` specialization so strings can key unordered containers.

## Context

Inherited from AddMissingStringAPI (Level 1), which inherits the root plan (15 Dec 2026):

- Root goal: fix the qor_text review defects (docs/text_review.md sections A-D) in the section E priority order, then add the missing string API surface (section C). This is the last item, so it assumes the sibling fixes have landed.
- Locked decisions: verification is D3 (compiler as judge), D8 (no ctest), D78 (cmakebuild only), D17 (x64 only). The gate is `QORTest`; the string tests are already wired (test/CMakeLists.txt:76-79: test_ucs4string, test_ucs2string, test_utf8string, test_utf16string) - no CMake change for these tests.
- Sibling capability groups: Mutation; Search and inspection; Case and Unicode; Numeric conversion; Interop and conversion; Registry lookup.
- Dependency: cross-encoding comparison decodes through each string's codec, so it relies on the sibling "Fix the unit-count confusion" (A2) having landed - `Decode(chars, available)` must take remaining storage units and the counting loops must be correct, or a multibyte comparison misbehaves.

Evidence (docs/text_review.md section C, re-read 15 Dec 2026; code re-read 16 Dec 2026):

- Only `operator==` between same-type strings exists (abstractstring.h:114-117), and it compares `view()` - storage units/bytes. `docs/src/qor/essentials/text/abstractstring.md:49-50` records this: "operator== compares views, i.e. storage units: equality across different encodings compares bytes, not characters."
- No `operator!=`, no relational operators (`<`, `<=`, `>`, `>=`), no cross-encoding comparison (UTF8String vs UCS2String), no comparison against `const CharT*`, `std::string`, or any std string type.
- No `std::hash` specialization, so `std::unordered_map<String, T>` / `std::unordered_set<String>` cannot key on a qor string.
- The base's `operator==` takes `const AbstractString&` (abstractstring.h:114) - the current instantiation, so it binds only same-type strings; a cross-encoding path must be a template over the other string type, decoding both through their codecs (`GetCodec`, `cbegin`/`cend`, codec `Decode`).

Build, run and test facts (so no research is needed at the gate):

- **Build**: `cmake -S . -B cmakebuild -DCMAKE_BUILD_TYPE=Debug`, then `cmake --build cmakebuild --target QORTest --config Debug`. Re-run the configure step after any CMakeLists.txt change (D78); this plan changes no CMakeLists.txt. `cmakebuild` is the only CMake tree; `build/` holds IDE project files and is never configured or built.
- **Run**: from the exe's own output directory - `cmakebuild\test\Debug\QORTest.exe`. Green = `[OK](n/n)` in the output **and** shell exit code 0 (D8: no ctest, no `add_test`).
- **The gate is the whole suite**: `QORTest` is one executable over the entire test tree (test/CMakeLists.txt:5-81), not just the text tests. A failure in any other area fails this gate - read the failing case name before assuming your edit caused it.
- **Constructing a test case**: a case is `qor_pp_test_case(name) { ... }` from `src/qor/tdd/tdd.h`; the macro auto-registers through `AutoReg` (src/qor/tdd/test/testmacros.h:7-10), so there is no registration list to edit. Case names are camelCase; every assertion chains a proposition (`qor_pp_assert_that(expr).isEqualTo(...)`); assert on observable API state, not internals.
- **No new test file is needed here**: `test/text/test_utf8string.cpp` (:78) and `test/text/test_ucs2string.cpp` (:77) are already wired, so this item edits existing files and needs no CMake change.

## Decisions

- **Comparison basis**: the new relational operators and the cross-encoding comparison decode code points through each string's codec and compare code-point sequences lexicographically - this is what makes UTF8String vs UCS2String comparison meaningful (same characters compare equal regardless of encoding). The existing byte-based `operator==` (abstractstring.h:114-117) is left unchanged here; changing it to code-point equality is a separate consistency concern (review B, "three length semantics") and out of scope for this item.
- **Placement**: the operators and the `std::hash` specialization go in abstractstring.h (the CRTP base), so every string type inherits them. The cross-encoding path is a template over the other string type (the base `operator==` binds only same-type strings via `const AbstractString&`), reusing the base's existing machinery (`GetCodec`, `cbegin`/`cend`, the codec `Decode`).
- **std::hash consistency**: `std::hash` must agree with the equality used for container lookup. Since `operator==` stays byte-based while the relational operators are code-point-based, the hash is defined over the code-point sequence (the same basis as the new operators) and the item notes that `operator==`-based lookup keeps its byte semantics - a follow-up consistency decision, not this item's.
- **Out of scope**: changing `operator==`'s byte-comparison semantics; locale/collation-aware ordering; case-insensitive comparison (rides the Case and Unicode group).

## Add the comparison operators and std::hash to abstractstring.h

Edit abstractstring.h only, in one coherent change, adding these enumerated members: `operator!=` (the complement of `==`); the four relational operators `<`, `<=`, `>`, `>=` as code-point lexicographic comparison; a cross-encoding comparison path (template over the other string type, decoding both through their codecs); comparison against `const CharT*`; comparison against `std::basic_string<typename std_string_char_for<std::remove_cv_t<CharT>>::type>`; and a `std::hash` specialization over the code-point sequence. Nine units of one kind (member additions) over one named artifact - within the leaf budget. Stop condition: `QORTest` builds via cmakebuild (D78) - the new operators instantiate for UTF8String and UCS2String and the cross-encoding comparison compiles.

## Update the abstractstring doc mirror

Edit `docs/src/qor/essentials/text/abstractstring.md` (the "Operations" section, around :49-50) to record the new surface: relational operators and cross-encoding comparison are code-point-based (decode through codec); comparison against `const CharT*`/std strings; `std::hash` is available over the code-point sequence. State explicitly that `operator==` remains byte-based (unchanged). Stop condition: re-read of the mirror reflects the additions.

## Add comparison tests

Add test cases to `test/text/test_utf8string.cpp` (test/CMakeLists.txt:78) and `test/text/test_ucs2string.cpp` (:77) - both wired, no CMake change: `!=` agrees with `==`; relational ordering on ASCII and on multibyte content; cross-encoding equality/ordering (UTF8String vs UCS2String holding the same characters compare equal, and ordering matches the code-point sequence); comparison against `const CharT*` and std strings; `std::hash` keying an `std::unordered_map`/`std::unordered_set`. Stop condition: `QORTest` builds with the new fixtures listed.

## Run the QORTest gate

Build `QORTest` via cmakebuild (D78) and run the executable (D8: no ctest). Stop condition: exit 0 with the comparison fixtures included.

## Resume

`Cursor: 4` - all four items are executed; this plan is complete and its parent (AddMissingStringAPI) advances to "Mutation". Landed 16 Dec 2026, decision graduated to `docs/agent/decisions/D170.md`.

- Item 1, operators and `std::hash`: `operator!=`, the four relational operators, `CodePointCompare` plus six constrained cross-encoding operators, `operator==`/`!=` against `const CharT*` and `StdStringT`, and `std::hash` over the code-point sequence. `abstractstring.h` holds the operators and `qor::HashCodePoints`; the `std::hash` specializations had to go in `strings.h` because `abstractstring.h` is included by the string headers, so those types are not declared there yet.
- Item 2, doc mirror: abstractstring.md's Operations section records the new surface and states that `operator==` stays byte-based.
- Item 3, tests: five fixtures in `test/text/test_utf8string.cpp` and four in `test/text/test_ucs2string.cpp`; no CMake change.
- Item 4, gate: `[OK](774/774)`, exit 0.

Three things a resuming session should know. First, MSVC 19.50 hits `fatal error C1001` in `<xutility>` on `requires`-clause member operator templates - use a SFINAE default template argument (`typename = decltype(std::declval<const OtherT&>().GetCodec())`) instead. Second, two ordering assertions were written inverted on the first run ("abc" > "abd"); the implementation was correct and the assertions were fixed, so do not "fix" the operators if a comparison fixture fails. Third, RED was taken by swapping `CodePointCompare` for a unit-count comparison (`[FAIL](4/774)`), which confirms the relational and cross-encoding fixtures depend on code-point semantics.