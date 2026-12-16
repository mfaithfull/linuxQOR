---
Type: Plan
Title: "Numeric conversion"
Parent: "../plan.md"
Level: 2
Cursor: 0
Items:
  - Title: Add the numeric parse members to abstractstring.h
    Status: Atomic
    Content:
  - Title: Add the numeric format helpers and their doc mirror in a new header
    Status: Atomic
    Content:
  - Title: Update the abstractstring doc mirror
    Status: Atomic
    Content:
  - Title: Add numeric conversion tests
    Status: Atomic
    Content:
  - Title: Run the QORTest gate
    Status: Atomic
    Content:
---

## Goal

Add the numeric conversion surface review Section C reports missing: converting a string to and from integer and floating-point values. Parsing is a member on the string classes; formatting is a free `qor::` helper in a new header so it works for any string type without per-type boilerplate.

## Context

Inherited from AddMissingStringAPI (Level 1), which inherits the root plan (15 Dec 2026):

- Root goal: fix the qor_text review defects in the section E priority order, then add the missing string API surface (section C). This is the last item, so it assumes the sibling fixes have landed.
- Locked decisions: verification is D3 (compiler as judge), D8 (no ctest), D78 (cmakebuild only), D17 (x64 only). The gate is `QORTest`; the string tests are already wired (test/CMakeLists.txt:76-79) - no CMake change for the test files. The new `numeric.h` is header-only, so it needs no CMake entry either.
- Sibling capability groups: Comparison; Mutation; Search and inspection; Case and Unicode; Interop and conversion; Registry lookup.

Evidence (docs/text_review.md section C, re-read 15 Dec 2026; code re-read 16 Dec 2026):

- "Numeric conversion: none (to/from integer/float)."
- The string layer has no parse/format path at all; the codec decode gives code points, so parsing walks decoded code points and formatting encodes digits through the codec.
- The library already throws std exceptions on bad input (`std::logic_error` at abstractstring.h:293, `std::out_of_range` at utf8string.h:143 and utf16string.h:134), so `std::invalid_argument` for malformed numeric input is consistent.
- Coding conventions prefer standard-library facilities such as `std::to_chars` when they meet format requirements (memory-bank/codingConventions.md ## Working preferences), so the format helpers use `std::to_chars` internally.

Build, run and test facts (so no research is needed at the gate):

- **Build**: `cmake -S . -B cmakebuild -DCMAKE_BUILD_TYPE=Debug`, then `cmake --build cmakebuild --target QORTest --config Debug`. Re-run the configure step after any CMakeLists.txt change (D78); this plan changes no CMakeLists.txt (the new header is header-only). `cmakebuild` is the only CMake tree; `build/` holds IDE project files and is never configured or built.
- **Run**: from the exe's own output directory - `cmakebuild\test\Debug\QORTest.exe`. Green = `[OK](n/n)` in the output **and** shell exit code 0 (D8: no ctest, no `add_test`).
- **The gate is the whole suite**: `QORTest` is one executable over the entire test tree (test/CMakeLists.txt:5-81). A failure in any other area fails this gate - read the failing case name before assuming your edit caused it.
- **Constructing a test case**: a case is `qor_pp_test_case(name) { ... }` from `src/qor/tdd/tdd.h`; the macro auto-registers through `AutoReg` (src/qor/tdd/test/testmacros.h:7-10), so there is no registration list to edit. Case names are camelCase; every assertion chains a proposition (`qor_pp_assert_that(expr).isEqualTo(...)`); assert on observable API state, not internals.
- **No new test file is needed here**: `test/text/test_utf8string.cpp` (:78) and `test/text/test_ucs2string.cpp` (:77) are already wired, so this item edits existing files and needs no CMake change.

## Decisions

- **Parse (to numeric)**: `ToInteger`/`ToDouble` members on abstractstring.h decode the string's code points, accept an optional sign and ASCII digits, and return the value. Invalid input throws `std::invalid_argument` (consistent with the library's existing `std::out_of_range`/`std::logic_error` use), not a silent zero.
- **Format (from numeric) - settled 16 Dec 2026**: free `qor::` helper functions in a new header `src/qor/essentials/text/numeric.h`, templated on the caller's string type so one helper serves every string class via its codec - no per-type boilerplate. They format an integer or floating-point value into the string's encoding using `std::to_chars` internally; ASCII digits and `.` decimal point only. Header-only (templates), so no `.cpp` and no CMake entry. The new header carries a `// doc:` link and gets its mirror `docs/src/qor/essentials/text/numeric.md` created in the same change. The exact signature is the implementer's choice within this contract.
- **Locale**: ASCII digits and `.` decimal point only; locale-aware formatting is out of scope (no locale data plumbed).
- **Out of scope**: locale-aware number formatting; arbitrary-precision; hexadecimal/scientific parsing beyond what the integer/double forms need.

## Add the numeric parse members to abstractstring.h

Edit abstractstring.h only, in one coherent change, adding these enumerated members: `ToInteger()` (decode code points, optional sign, ASCII digits, return the integer, throw `std::invalid_argument` on malformed input) and `ToDouble()` (same, returning the floating-point value). Two units of one kind over one named artifact - within the leaf budget. Stop condition: `QORTest` builds via cmakebuild (D78) - the members instantiate for UTF8String and UCS2String.

## Add the numeric format helpers and their doc mirror in a new header

Create `src/qor/essentials/text/numeric.h` (header-only) with the free `qor::` format helpers per the format Decision - templated on the caller's string type, formatting an integer and a floating-point value into the string's encoding via `std::to_chars`, ASCII digits and `.` decimal - and carry the `// doc:` link comment after the license header. Create its mirror `docs/src/qor/essentials/text/numeric.md` recording the contract (free helpers, any string type, ASCII-only locale, `std::to_chars`). Two units of one kind (one new header, one new mirror) - within the leaf budget. Stop condition: `QORTest` builds via cmakebuild (D78) with `numeric.h` included by a test, and the mirror re-read reflects the contract.

## Update the abstractstring doc mirror

Edit `docs/src/qor/essentials/text/abstractstring.md` to record the parse surface: `ToInteger`/`ToDouble` parse ASCII digits with an optional sign and throw `std::invalid_argument` on malformed input; point to `numeric.h` for the format helpers. Stop condition: re-read of the mirror reflects the additions.

## Add numeric conversion tests

Add test cases to `test/text/test_utf8string.cpp` (test/CMakeLists.txt:78) and `test/text/test_ucs2string.cpp` (:77): ToInteger on positive/negative/zero and leading-sign forms; ToDouble on a decimal; malformed input ("12abc", "") throws `std::invalid_argument`; round-trip format (via `numeric.h`) then parse for an integer and a double. Stop condition: `QORTest` builds with the new fixtures listed.

## Run the QORTest gate

Build `QORTest` via cmakebuild (D78) and run the executable (D8: no ctest). Stop condition: exit 0 with the numeric-conversion fixtures included.