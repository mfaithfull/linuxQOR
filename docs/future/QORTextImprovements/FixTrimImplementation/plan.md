---
Type: Plan
Title: "Fix the Trim implementation"
Parent: "../plan.md"
Level: 1
Cursor: 5
Items:
  - Title: Rework the Trim family
    Status: Atomic
    Content:
  - Title: Add Trim regression tests, smart iterator
    Status: Atomic
    Content:
  - Title: Add Trim regression tests, raw iterator
    Status: Atomic
    Content:
  - Title: Update the abstractstring doc mirror
    Status: Atomic
    Content:
  - Title: Run the QORTest gate
    Status: Atomic
    Content:
---

## Goal

`Trim`/`TrimLeft`/`TrimRight` compile and behave correctly across both iterator families (raw and smart) and classify Unicode whitespace, not just space and tab (review A13 + B51).

## Context

Inherited from the parent plan (15 Dec 2026):

- Parent goal: fix the qor_text review defects (docs/text_review.md sections A-D) in the section E priority order; this is the sixth item - the Trim family cannot compile for smart-iterator strings and its blank test misses Unicode whitespace.
- Locked decisions: verification is D3 (compiler as judge), D8 (no ctest), D78 (cmakebuild only), D17 (Windows x64 only; the tree also builds on Linux). The gate is `QORTest`; `test/text/test_utf8string.cpp` (test/CMakeLists.txt:78) and `test/text/test_localstring.cpp` (:73) are already wired - no CMake change is needed for the tests. No D-entry exists for this effort yet; the fix-shape decisions below are recorded here and graduate to `docs/agent/DECISIONS.md` when the item executes.
- Sibling root items: Fix the Insert(0) crash (Refined); Fix the unit-count confusion (Refined); Fix the conversion surface (Refined); Fix the move and length defects (Refined); Fix the codec value defects (Refined); Add the missing string API.

Evidence (docs/text_review.md A13/B51, code re-read 15 Dec 2026):

- A13 - `Trim` (abstractstring.h:218-231) and `TrimRight` (:246-258) test emptiness with `end.getPtr() - start.getPtr() < 0` (:225, :252). For smart-iterator strings `getPtr()` (iterator.h:194) returns the underlying raw iterator, not a pointer; `rawreverseiterator` is implicitly constructible from `rawiterator` (rawiterators.h:84) and both decay via `operator dataT*()` (rawiterators.h:64), so the subtraction is ambiguous - `UTF8String::Trim()` fails with C2593 (MSVC 19.50 proof). `TrimLeft` (:233-244) already uses the kind-agnostic `start == cend()` (:238), which compiles for both families (smart `Iterator::operator==` iterator.h:82-85; raw `rawiterator::operator==` rawiterators.h:40) - the fix aligns Trim/TrimRight to that pattern.
- A13 residual - `WriteUpTo` (:343-353) loops `while(in.getPtr() <= end.getPtr())`, a raw-pointer comparison between a forward iterator's underlying pointer and a reverse iterator's. It compiles for smart iterators via double decay (iterator.h:80 -> rawiterators.h:64) but is pointer-based and incompatible with the Iterator abstraction. `WriteUpTo`'s only callers are `Trim` (:229) and `TrimRight` (:256) - safe to rework without affecting anything else.
- B51 - `WhileBlank` (:66-75) tests `std::isblank<CharT>(c, locale)` on the raw storage unit `*it`; the predicate is driven by the `OffsetIterator` overload (:324-332), which builds `std::locale("")` per call (:327). Three defects: (1) `std::isblank` classifies only space/tab, so Unicode whitespace (U+00A0, U+2000-200A, U+3000, U+2028/2029) is never trimmed; (2) `std::isblank` for char8_t/char16_t/char32_t is not guaranteed by the standard (ctype is specified only for char/wchar_t) - it compiles on MSVC 19.50 but is a portability risk; (3) testing the raw unit rather than the decoded code point is wrong for multibyte content.
- Test-coverage gap - the only Trim tests are in `test/text/test_localstring.cpp:77-109` (LocalString, the raw-iterator family). No smart-iterator string (UTF8String/UTF16String) instantiates Trim, which is why the C2593 shipped unnoticed.
- Iterator families - UTF8String/UTF16String use smart iterators; SimpleString/LocalString/CodeString use raw iterators (`rawiterator`/`rawreverseiterator`).
- Doc mirror - `docs/src/qor/essentials/text/abstractstring.md:40-45` records "skip blanks using `std::locale("")`" and "The emptiness test compares the raw forward and reverse pointer positions"; both contracts change.

## Decisions

- **A13 - emptiness comparison**: replace `end.getPtr() - start.getPtr() < 0` with iterator equality against the end-stop - `start == cend()` in `Trim`, `end == crend()` in `TrimRight` - matching `TrimLeft`'s existing `start == cend()` (:238). Kind-agnostic for both iterator families; removes the C2593.
- **A13 - write path**: rework the Trim family so the write loop is driven by a character count, not a raw-pointer `<=` across iterator kinds. `WriteUpTo` (only callers Trim/TrimRight) is replaced by a count-bounded write that decodes one code point per step using the correct remaining-units convention landed by the sibling item (Fix the unit-count confusion). The trailing-blank scan stays a reverse-iterator scan; its multibyte correctness is gated on B49 (reverse UTF-8/UTF-16 iteration lands mid-character), which is out of scope here.
- **B51 - blank detection**: replace `std::isblank<CharT>` and the per-call `std::locale("")` with a decode-aware test of the code point at the iterator against a bounded blank set: ASCII space (U+0020) and tab (U+0009), plus Unicode whitespace U+00A0, U+2000-200A, U+3000, U+2028, U+2029. The predicate plumbing (`OffsetIterator` overload :324-332 and `WhileBlank` :66-75) passes the string's codec instead of the locale, so the test decodes rather than reads the raw unit - correct for char8_t/char16_t/char32_t and removes the std::ctype portability risk. A general-category (Zs/Zl/Zp) approach via the `unicode/` headers is a future extension, out of scope.
- **Test placement**: extend `test/text/test_utf8string.cpp` (smart-iterator family - the gap that let A13 ship) and `test/text/test_localstring.cpp` (raw-iterator family - Unicode whitespace); both already wired (test/CMakeLists.txt:78, :73).
- **Doc mirror**: update `docs/src/qor/essentials/text/abstractstring.md:40-45` in the same change - it records the locale and the pointer-position emptiness, both replaced.
- **Out of scope**: B49 (reverse iteration lands mid-character) - the trailing-blank scan's multibyte correctness; the `WriteUpToCount`/`TranscodeCount` unit-count fix (sibling item); blank sets beyond the documented ranges.
- **Atomicity note on "Rework the Trim family"**: this item edits abstractstring.h in five interdependent spots (`WhileBlank`, the `OffsetIterator` predicate overload, `Trim`, `TrimRight`, `WriteUpTo`, with `TrimLeft` picking up the new predicate). They stay as one item because the edits are coupled - `Trim`/`TrimRight` need the decode-aware blank predicate and the count-bounded write, and `WriteUpTo`'s replacement is only safe once its callers are reworked - so landing them separately would leave the tree uncompilable. One file, one landing, one stop condition.
- **Atomicity note on the doc-mirror item**: "Update the abstractstring doc mirror" is tracked as its own Atomic item (one file, one edit), but per codingConventions.md a recorded contract is updated in the same change as the code that changes it - so it commits alongside "Rework the Trim family", not as a later, separate landing. The split is for tracking granularity, not to defer the doc.

Build, run and test facts (so no research is needed at the gate):

- **Build**: `cmake -S . -B cmakebuild -DCMAKE_BUILD_TYPE=Debug`, then `cmake --build cmakebuild --target QORTest --config Debug`. Re-run the configure step after any CMakeLists.txt change (D78); this plan changes no CMakeLists.txt. `cmakebuild` is the only CMake tree; `build/` holds IDE project files and is never configured or built.
- **Run**: from the exe's own output directory - `cmakebuild\test\Debug\QORTest.exe`. Green = `[OK](n/n)` in the output **and** shell exit code 0 (D8: no ctest, no `add_test`).
- **The gate is the whole suite**: `QORTest` is one executable over the entire test tree (test/CMakeLists.txt:5-81), not just the text tests. A failure in any other area fails this gate - read the failing case name before assuming your edit caused it.
- **Constructing a test case**: a case is `qor_pp_test_case(name) { ... }` from `src/qor/tdd/tdd.h`; the macro auto-registers through `AutoReg` (src/qor/tdd/test/testmacros.h:7-10), so there is no registration list to edit. Case names are camelCase; every assertion chains a proposition (`qor_pp_assert_that(expr).isEqualTo(...)`); assert on observable API state, not internals. Conventions: `memory-bank/codingConventions.md` (## Tests).
- **No new test file is needed here**: `test/text/test_utf8string.cpp` (:78, smart iterator) and `test/text/test_localstring.cpp` (:73, raw iterator) are already wired, so both test items edit existing files and need no CMake change.
- **Iterator-family fixtures**: UTF8String/UTF16String use smart iterators; SimpleString/LocalString/CodeString use raw iterators. The A13 C2593 only manifests on the smart-iterator family, so the compile-gap fixture must be a UTF8String/UTF16String `Trim`; the raw-iterator fixtures (LocalString) prove the existing path does not regress. Unicode-whitespace fixtures use U+00A0 / U+3000 code points, not the ASCII space/tab that `std::isblank` already handled.

## Rework the Trim family

Edit abstractstring.h per the Decisions, in one coherent change so the tree stays compilable:

- `WhileBlank` (:66-75): take the codec instead of the locale; decode the code point at the iterator and test it against the bounded blank set (space, tab, U+00A0, U+2000-200A, U+3000, U+2028, U+2029). Drop `std::isblank` and `std::locale`.
- `OffsetIterator` predicate overload (:324-332): pass the codec to the predicate instead of building `std::locale("")` (:327).
- `Trim` (:218-231) and `TrimRight` (:246-258): emptiness via `start == cend()` / `end == crend()`; write path count-driven, no raw-pointer `<=`.
- `WriteUpTo` (:343-353): replaced by the count-bounded write (its only callers are Trim/TrimRight).
- `TrimLeft` (:233-244): unchanged in shape (already uses `start == cend()`), but picks up the new decode-aware blank predicate.

Stop condition: `QORTest` builds via cmakebuild (D78) - `UTF8String::Trim()` compiles (C2593 gone) and an ASCII smart-iterator Trim test passes.

## Add Trim regression tests, smart iterator

Add test cases to `test/text/test_utf8string.cpp` (smart-iterator family, wired at test/CMakeLists.txt:78) - no CMake change:

- UTF8String `Trim`/`TrimLeft`/`TrimRight` with leading/trailing ASCII blanks (the case that never compiled - the A13 gap, C2593).
- All-blank string yields empty; a string of only blanks on both sides.
- Multibyte boundary pinned: a code point adjacent to the trim edge is not cut (forward direction; the reverse direction is B49, out of scope).

Stop condition: `QORTest` builds with the new fixtures listed.

## Add Trim regression tests, raw iterator

Add test cases to `test/text/test_localstring.cpp` (raw-iterator family, wired at test/CMakeLists.txt:73) - no CMake change:

- LocalString `Trim`/`TrimLeft`/`TrimRight` with Unicode whitespace at the edges: U+00A0 and U+3000 (the B51 case, currently never trimmed because `std::isblank` only sees space/tab).
- The existing LocalString Trim fixtures (:77-109) keep passing - the raw-iterator path must not regress.

Stop condition: `QORTest` builds with the new fixtures listed.

## Update the abstractstring doc mirror

Edit `docs/src/qor/essentials/text/abstractstring.md:40-45` to record the new contract: blanks are detected by decoding the code point against the Unicode blank set (no `std::locale`, no `std::isblank`), and the emptiness test compares iterators against the end-stop (`cend()`/`crend()`) rather than raw pointer positions. Stop condition: re-read of the mirror reflects the fix.

## Run the QORTest gate

Build `QORTest` via cmakebuild (D78) and run the executable (D8: no ctest). Stop condition: exit 0 with the Trim fixtures (smart-iterator compile case, Unicode whitespace, multibyte boundary) included.

## Resume

`Cursor: 5` - all five items are executed; this plan is complete and its parent advances to item 7. Landed 16 Dec 2026, decision graduated to `docs/agent/decisions/D169.md`.

- Item 1, "Rework the Trim family": `Trim`/`TrimRight` now take their bounds from one forward scan (`ScanTrimBounds`) and write a counted range through `WriteUpToCount`; `WriteUpTo` is deleted. `WhileBlank` takes the codec and the end-stop and decodes the code point; `IsBlankCodePoint` holds the bounded blank set. `std::isblank`, `std::locale` and `#include <locale>` are gone from the header. `TrimLeft` kept its shape and picked up the new predicate.
- Item 2, smart-iterator tests: five fixtures in `test/text/test_utf8string.cpp` - the plain Trim, TrimLeft/TrimRight, all-blank, Unicode whitespace (U+3000 and U+00A0) and the multibyte trim edge.
- Item 3, raw-iterator tests: `canTrimUnicodeWhitespaceFromAnISOLatin1String` in `test/text/test_localstring.cpp`; the five existing LocalString Trim fixtures still pass.
- Item 4, doc mirror: abstractstring.md's Trim bullet records the decoded blank set, the end-stop-bounded scan, iterator-equality emptiness and the counted write.
- Item 5, gate: `[OK](765/765)`, exit 0.

Three things a resuming session should know. First, the plan's reverse trailing scan was **dropped** in favour of a forward scan: its multibyte correctness depends on the out-of-scope B49, nothing in the tree exercises reverse `available` against `crend()`, and the forward scan removes the cross-kind pointer arithmetic outright. The plan's U+3000 raw-iterator fixture moved to the UTF-8 fixtures because a single-byte code page cannot represent U+3000; the raw-iterator fixture uses U+00A0 instead. Second, `WhileBlank`'s end-stop is taken **by value** - `rawiterator::operator-` is a non-const member, so a const reference would not compile for the raw-iterator family. Third, RED was observed per defect: narrowing the blank set to space/tab gave `[FAIL](2/765)` exit 2, and a probe reproducing the old `end.getPtr() - start.getPtr()` still failed with C2593.