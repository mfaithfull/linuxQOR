---
Type: Plan
Title: "Search and inspection"
Parent: "../plan.md"
Level: 2
Cursor: 4
Items:
  - Title: Add the search and inspection methods to abstractstring.h
    Status: Atomic
    Content:
  - Title: Update the abstractstring doc mirror
    Status: Atomic
    Content:
  - Title: Add search tests
    Status: Atomic
    Content:
  - Title: Run the QORTest gate
    Status: Atomic
    Content:
---

## Goal

Add the search/inspection surface review Section C reports missing: Find/Index/rfind, Contains, StartsWith/EndsWith, Count, Split/Join, line iteration and tokenization - operating on code points so multibyte content is indexed correctly.

## Context

Inherited from AddMissingStringAPI (Level 1), which inherits the root plan (15 Dec 2026):

- Root goal: fix the qor_text review defects in the section E priority order, then add the missing string API surface (section C). This is the last item, so it assumes the sibling fixes have landed.
- Locked decisions: verification is D3 (compiler as judge), D8 (no ctest), D78 (cmakebuild only), D17 (x64 only). The gate is `QORTest`; the string tests are already wired (test/CMakeLists.txt:76-79) - no CMake change for these tests.
- Sibling capability groups: Comparison; Mutation; Case and Unicode; Numeric conversion; Interop and conversion; Registry lookup.
- Dependency: search returns character indices and must decode through the codec, so it relies on the sibling "Fix the unit-count confusion" (A2) - `operator[]` (utf8string.h:126-145) currently misdecodes multibyte characters, and a character-indexed Find would inherit that defect until A2 lands.

Evidence (docs/text_review.md section C, re-read 15 Dec 2026; code re-read 16 Dec 2026):

- "Search/inspection: no Find/Index/rfind/Contains/StartsWith/EndsWith/Count/Split/Join/line iteration/tokenization."
- The iterator families step one code point per increment (abstractstring.md:28-29), so a code-point-indexed search can walk `cbegin()`/`cend()` and decode each step - the same path `WriteRemaining`/`WriteUpToCount` use.
- The repo's container idiom is `std::vector` (codepage.h:40 `std::vector<std::string> m_aliases`; shaping/textshaping.cpp:13,19), so `std::vector` is the chosen container for Split/line iteration.

Build, run and test facts (so no research is needed at the gate):

- **Build**: `cmake -S . -B cmakebuild -DCMAKE_BUILD_TYPE=Debug`, then `cmake --build cmakebuild --target QORTest --config Debug`. Re-run the configure step after any CMakeLists.txt change (D78); this plan changes no CMakeLists.txt. `cmakebuild` is the only CMake tree; `build/` holds IDE project files and is never configured or built.
- **Run**: from the exe's own output directory - `cmakebuild\test\Debug\QORTest.exe`. Green = `[OK](n/n)` in the output **and** shell exit code 0 (D8: no ctest, no `add_test`).
- **The gate is the whole suite**: `QORTest` is one executable over the entire test tree (test/CMakeLists.txt:5-81). A failure in any other area fails this gate - read the failing case name before assuming your edit caused it.
- **Constructing a test case**: a case is `qor_pp_test_case(name) { ... }` from `src/qor/tdd/tdd.h`; the macro auto-registers through `AutoReg` (src/qor/tdd/test/testmacros.h:7-10), so there is no registration list to edit. Case names are camelCase; every assertion chains a proposition (`qor_pp_assert_that(expr).isEqualTo(...)`); assert on observable API state, not internals.
- **No new test file is needed here**: `test/text/test_utf8string.cpp` (:78) and `test/text/test_ucs2string.cpp` (:77) are already wired, so this item edits existing files and needs no CMake change.

## Decisions

- **Index basis**: Find/Index/rfind return character (code-point) indices, consistent with `operator[]` being character-indexed (review B "At vs operator[]"). A not-found result returns a sentinel (`npos`, a `static constexpr size_t` maximum) rather than throwing, matching std::string convention.
- **Predicate helpers**: `Contains`, `StartsWith`, `EndsWith` are boolean predicates over code points; `Count` counts non-overlapping occurrences of a code-point subsequence.
- **Split/Join container (settled 16 Dec 2026)**: `Split(separator)` returns `std::vector<ImplT>` - a vector of same-type qor strings - and line iteration yields `std::vector<ImplT>` of lines split on the newline sequences (U+000A, U+000D, U+2028, U+2029). `Join` is the inverse, taking a `std::vector<ImplT>` (or any range of `ImplT`) and concatenating with a separator. `std::vector` is the repo's container idiom (codepage.h:40). This keeps the qor string API self-consistent; conversion to std strings is the Interop group's job. abstractstring.h gains `#include <vector>`.
- **Tokenization**: a delimiter-split convenience over `Split` (drops empty fields); `Split` itself keeps the fields between separators.
- **Placement**: abstractstring.h (CRTP base), reusing the codec decode path.
- **Out of scope**: regex/general search algorithms (substring search only); case-insensitive search (rides the Case and Unicode group); a tokenizer with a pluggable predicate (delimiter split only).

## Add the search and inspection methods to abstractstring.h

Edit abstractstring.h only (add `#include <vector>`), in one coherent change, adding these enumerated members: `Find`/`Index` (forward, character index, `npos` on miss); `rfind` (backward); `Contains`; `StartsWith`; `EndsWith`; `Count` (non-overlapping); `Split(separator)` returning `std::vector<ImplT>`; `Join` (inverse of Split); line iteration returning `std::vector<ImplT>` over U+000A/U+000D/U+2028/U+2029; and a delimiter `tokenize` over `Split`. All code-point-based, decoding through the codec. Ten units of one kind over one named artifact - at the leaf budget. Stop condition: `QORTest` builds via cmakebuild (D78) - the methods instantiate for UTF8String (smart iterators) and LocalString (raw iterators).

## Update the abstractstring doc mirror

Edit `docs/src/qor/essentials/text/abstractstring.md` to record the new surface: search/inspection methods are code-point-indexed; Find returns a `npos` sentinel on miss; Split/line-iteration return `std::vector<ImplT>`; Join/`tokenize` semantics (tokenize drops empty fields, Split keeps them). Stop condition: re-read of the mirror reflects the additions.

## Add search tests

Add test cases to `test/text/test_utf8string.cpp` (test/CMakeLists.txt:78) and `test/text/test_ucs2string.cpp` (:77) - both wired: Find/Index forward and backward on ASCII and multibyte content (a multibyte needle and haystack, exercising the A2-dependent decode); Contains/StartsWith/EndsWith; Count non-overlapping; Split/Join round-trip (`std::vector<ImplT>`); line iteration over U+000A and U+2028; tokenize on a delimiter; Find miss returns `npos`. Stop condition: `QORTest` builds with the new fixtures listed.

## Run the QORTest gate

Build `QORTest` via cmakebuild (D78) and run the executable (D8: no ctest). Stop condition: exit 0 with the search fixtures included.

## Resume

`Cursor: 4` - all four items are executed and the gate is green. Landed 16 Dec 2026; the shape decision graduated to `docs/agent/decisions/D172.md`.

- **Add the search and inspection methods to abstractstring.h**: `Find`/`Index`, `rfind`, `Contains`, `StartsWith`, `EndsWith`, `Count`, `Split`, `Join`, `Lines` and `Tokenize` landed over `cbegin()`/`cend()` with a private `CodePointsMatchAt` that walks both sides through their own codecs, so every index is a code-point index. `npos` is a `static constexpr size_t` maximum on the base; `Index` aliases `Find`. `Count` is non-overlapping and returns 0 for an empty needle. `Split` keeps empty fields, `Tokenize` drops them. `Join` is a static member template over any range, building through a default-constructed result and `Append`. `Lines` splits on U+000A/U+000D/U+2028/U+2029, counts CRLF as one terminator by peeking at the next code point, and follows getline convention. Split and line building reset the accumulator by move-assigning a fresh `BufferT` rather than `Reset()`, which collapses a shared allocation to zero capacity.
- **Update the abstractstring doc mirror**: the Operations section records the search surface, the code-point basis, the `npos` sentinel, the non-overlapping `Count`, the Split/Tokenize empty-field difference, the static `Join`, and the `Lines` terminator set with its trailing behaviour.
- **Add search tests**: six fixtures in `test/text/test_utf8string.cpp` and two in `test/text/test_ucs2string.cpp`; no CMake change, both files are wired.
- **Run the QORTest gate**: `[OK](793/793)`, exit 0, with all eight fixtures passing individually via `QORTest.exe <name>`.

Two findings changed the shape mid-flight, both recorded in D172:

1. **The plan's "abstractstring.h only" scope forced a deviation.** The first gate run crashed with 0xC0000005, outside the file. `MutableBuffer::end()`/`cend()` computed `m_p + InternalLen()`, and `InternalLen()` dereferences a null header when `m_p` is null. An empty buffer holds no allocation at all (`MutableBuffer(T(&)[N])` copies only when `N > 1`, so `UTF8String(u8"")` leaves `m_p` null), so the constructor's own `UpdateLength()` crashed before any search method ran; `Split` on `"a,,b"` reached the same crash through its empty field. `end()`/`cend()` now return a null iterator like `begin()`/`cbegin()`. `UTF8String().Lines()` cannot be made to work from `abstractstring.h` alone. Reverse iterators still dereference a null header on an empty buffer; nothing here exercises them and reverse multibyte correctness is the out-of-scope B49, so they are left alone.
2. **`UCS2String` is not a code-point string.** It is `SimpleString<char16_t>`, with raw iterators and a unit-based `Length()`. An astral fixture cannot assert code-point indexing on that type (`u"\U0001F600abc"` is 5 units and raw `++` steps one unit). The astral assertions moved to `UTF8String`, which has smart iterators and a cached code-point `Length()`; the UCS2 fixtures cover BMP content where a unit is a character.

One assertion failure was a test bug caught by the gate: `Index(u8"bc")` on `"a€b€c"` expected 2, but `b`, `€` and `c` are not contiguous, so the needle became the contiguous `u8"b€"` - still multibyte and still discriminating between unit and character indices.

Out of scope, unchanged: regex and general search algorithms; case-insensitive search (Case and Unicode group); a tokenizer with a pluggable predicate.