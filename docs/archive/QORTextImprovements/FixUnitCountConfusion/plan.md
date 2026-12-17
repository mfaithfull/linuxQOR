---
Type: Plan
Title: "Fix the unit-count confusion"
Parent: "../plan.md"
Level: 1
Cursor: 6
Items:
  - Title: Fix the count helpers in abstractstring.h
    Status: Atomic
    Content:
  - Title: Fix UTF8String::operator[]
    Status: Atomic
    Content:
  - Title: Fix UTF16String::operator[]
    Status: Atomic
    Content:
  - Title: Add UTF-8 multibyte tests
    Status: Atomic
    Content:
  - Title: Add UTF-16 multibyte tests
    Status: Atomic
    Content:
  - Title: Run the QORTest gate
    Status: Atomic
    Content:
---

## Goal

The library's headline multibyte operations decode correctly (review A2): `WriteUpToCount`, `TranscodeCount`, `UTF8String::operator[]` and `UTF16String::operator[]` pass remaining storage units to `Decode` and count characters separately, so Left/Right/Mid/Erase/Transcode/indexing no longer corrupt text when a multibyte character sits near the cut point.

## Resume

EXECUTED 16 Dec 2026. `Cursor: 6` equals the item count - all six Atomic items closed. The four
call sites now measure `available` as the remaining storage units before advancing the iterator and
decrement the character count themselves: `WriteUpToCount` and `TranscodeCount` in
`src/qor/essentials/text/abstractstring.h`, and `operator[]` in
`src/qor/essentials/text/strings/utf8string.h` and `utf16string.h`. Eleven fixtures landed - the
disabled UTF-8 Korean `Right(3)` test re-enabled plus five UTF-8 and five UTF-16 multibyte cases in
`test/text/test_utf8string.cpp` and `test/text/test_utf16string.cpp`. The gate ran green: `QORTest`
built via cmakebuild and `QORTest.exe` printed `[OK](742/742)` with exit code 0. RED was observed by
reverting all four edits and rebuilding (`[FAIL](11/742)`, every new fixture failing). The fix-shape
decision graduated to `docs/agent/decisions/D165.md`, and `docs/src/qor/essentials/text/abstractstring.md`
was updated in the same change because it recorded the broken counting convention. Nothing left in this
plan; the parent advances to item 3, "Fix the conversion surface"
(`../FixConversionSurface/plan.md`).

## Context

Inherited from the parent plan (15 Dec 2026):

- Parent goal: fix the qor_text review defects (docs/text_review.md sections A-D) in the section E priority order; this is the second item - silently corrupts multibyte text in the library's headline operations.
- Locked decisions: verification is D3 (compiler as judge), D8 (no ctest), D78 (cmakebuild only), D17 (x64 only); the gate is `QORTest` (test/CMakeLists.txt:78-79 builds test_utf8string.cpp and test_utf16string.cpp). The fix-shape decision below is recorded here and graduates to `docs/agent/DECISIONS.md` when the item executes.
- Sibling root items: Fix the Insert(0) crash (Refined); Fix the conversion surface; Fix the move and length defects; Fix the codec value defects; Fix the Trim implementation; Add the missing string API.

Evidence (docs/text_review.md A2, runtime proofs, code re-read 15 Dec 2026):

- `AbstractCharacterCodec::Decode(const C*& chars, size_t& available)` (codepagebase.h:129, utf8.cpp:205-226, utf16.cpp:60-100): `available` is a reference to the remaining storage-unit budget, decremented by units consumed.
- Buggy call sites (4): `WriteUpToCount` (abstractstring.h:398-407) passes `charCount` (remaining characters, `size_t&`) as `available`; `TranscodeCount` (abstractstring.h:419-429) passes `charCount` (characters, by value) as `available`; `UTF8String::operator[]` (utf8string.h:137-138) and `UTF16String::operator[]` (utf16string.h:128-129) pass `charCount = 1`.
- Correct call sites (already right, do not touch): `WriteUpTo` (abstractstring.h:348-350) and `WriteRemaining` (abstractstring.h:360-362) pass `cend() - in` (remaining units); `FromUtf8`/`ToUtf8` helpers (utf8.cpp:228-285) pass units correctly.
- Runtime proof: decoding "a€" with available=2 (characters) yields 'a' then U+FFFD instead of U+20AC; with available=3 (units) it yields U+20AC. UTF-16 surrogate pair with available=1 decodes to U+F400 instead of U+1F600.
- Caller chain: Left (:161), Right (:179), Mid (:196), Erase (:212) all go through `WriteUpToCount`; `Transcode` (:145) calls `TranscodeCount(it, Length(), ...)` where `Length()` is the character count - correct once the helper counts characters.
- Test state: the UTF-8 Korean Right(3) test is disabled (test_utf8string.cpp:72-80) - it fails today precisely because of this bug (3-byte characters exhaust the char budget after one character); the UTF-16 Korean equivalent (test_utf16string.cpp:70-77) is enabled and passes only by accident (BMP characters are 1 unit = 1 character), so it needs a surrogate-pair string to expose the defect.
- `Iterator::operator-(const Iterator&)` exists (iterator.h:150-153, via the advance-distance functor) and yields remaining units - the same expression `WriteRemaining` already relies on. **But it only binds when both operands are the same `Iterator` specialization.** In the abstractstring helpers `it` is `const_iterator` and `cend()` is `const_iterator`, so it binds. In `UTF8String::operator[]` / `UTF16String::operator[]` the walk variable is `iterator` (`BeginEnd`, utf8iterator.h:91) while `end()` returns `const_iterator` (`cBeginEnd`, utf8iterator.h:94) - two different specializations, so the member does **not** bind there; `end() - it` resolves through the implicit decay to the underlying pointer (iterator.h:80) and is plain pointer subtraction. It still yields remaining storage units - the value `Decode` wants - but by a different mechanism, so do not go looking for the functor at those two call sites.
- Doc mirrors exist for all three edited headers: abstractstring.h:3 -> docs/src/qor/essentials/text/abstractstring.md, utf8string.h:3 -> utf8string.md, utf16string.h:3 -> utf16string.md.

## Decisions

- **Fix pattern** (the core decision, applied at every buggy site): compute `available` as the remaining storage units from the character's start - `cend() - it` for the abstractstring helpers, `end() - it` for the string-class `operator[]` - **before** advancing the iterator, pass that to `Decode`, and count characters separately with `--charCount` per decoded character. This aligns the broken helpers to the already-correct `WriteRemaining` pattern (abstractstring.h:360-362).
- **WriteUpToCount**: keep the `size_t& charCount` signature (callers Left/Right/Mid/Erase pass character counts); `Decode` no longer mutates it, so the loop decrements it explicitly. Semantics stay "write up to charCount characters".
- **TranscodeCount**: same pattern; `charCount` stays by value. `Transcode`'s call site (:145) is unchanged - `Length()` is the character count and is now used as one.
- **operator[]**: replace `size_t charCount = 1;` with `size_t available = end() - it;`. Here the subtraction is pointer subtraction via the decay at iterator.h:80 (the two operands are different `Iterator` specializations, so the member at :150-153 does not bind) - it still yields remaining storage units, which is what `Decode` takes. The walk loop stays as-is - its O(n) cost is a separate inconsistency (B40), out of scope.
- **Out of scope**: `WriteUpTo`/`WriteRemaining` (correct; the misleading `charCount` variable name holding units is cosmetic - leave); `FromUtf8`/`ToUtf8` (correct); the `{index}` message interpolation (B44); lone-surrogate decode value (A3, sibling item) - the operator[] fix does not change what a lone surrogate decodes to.
- **Tests**: re-enable the disabled UTF-8 Korean Right(3) test (test_utf8string.cpp:72-80) as part of the fix; extend the UTF-16 suite with a surrogate-pair string. Fixtures use the existing `qor_pp_test_case` / `qor_pp_assert_that` conventions.
- **Doc mirrors**: read the three mirrors before editing; update them in the same change if they record the broken counting behaviour (the corrected semantics are the contract).
- **Atomicity note on "Fix the count helpers in abstractstring.h"**: this item edits two functions (`WriteUpToCount`, `TranscodeCount`) in one file. It stays as one item rather than two because the two edits are the same fix pattern applied to the same convention, and splitting would put the plan at seven items for no independent stop condition. One file, one landing.

Build, run and test facts (so no research is needed at the gate):

- **Build**: `cmake -S . -B cmakebuild -DCMAKE_BUILD_TYPE=Debug`, then `cmake --build cmakebuild --target QORTest --config Debug`. Re-run the configure step after any CMakeLists.txt change (D78). `cmakebuild` is the only CMake tree; `build/` holds IDE project files and is never configured or built.
- **Run**: from the exe's own output directory - `cmakebuild\test\Debug\QORTest.exe`. Green = `[OK](n/n)` in the output **and** shell exit code 0 (D8: no ctest, no `add_test`).
- **The gate is the whole suite**: `QORTest` is one executable over the entire test tree (test/CMakeLists.txt:5-81), not just the text tests. A failure in any other area fails this gate - read the failing case name before assuming your edit caused it.
- **Constructing a test case**: a case is `qor_pp_test_case(name) { ... }` from `src/qor/tdd/tdd.h`; the macro auto-registers through `AutoReg` (src/qor/tdd/test/testmacros.h:7-10), so there is no registration list to edit. Case names are camelCase; every assertion chains a proposition (`qor_pp_assert_that(expr).isEqualTo(...)`); assert on observable API state, not internals. A **new** test file goes under `test/text/`, named `test_<thing>.cpp`, added to the `add_executable(QORTest ...)` list at test/CMakeLists.txt:5-81, then reconfigured. Conventions: `memory-bank/codingConventions.md` (## Tests).
- **No new test file is needed here**: `test/text/test_utf8string.cpp` (test/CMakeLists.txt:78) and `test/text/test_utf16string.cpp` (:79) are already wired, so both test items edit existing files and need no CMake change.
- **Multibyte literals**: the existing Korean fixture is `u8"..."` (test_utf8string.cpp:66); a surrogate-pair UTF-16 fixture needs `\U0001F600` in a `char16_t`-typed literal context, not a `u8` literal.

## Fix the count helpers in abstractstring.h

Edit `WriteUpToCount` (abstractstring.h:398-407) and `TranscodeCount` (abstractstring.h:419-429) per the fix-pattern Decision: `size_t available = cend() - it;` before `it++`, pass `available` to `Decode`, `--charCount` after `EncodeIntoOutput`. Stop condition: `QORTest` builds via cmakebuild (D78).

## Fix UTF8String::operator[]

Edit utf8string.h:137: `size_t charCount = 1;` becomes `size_t available = end() - it;`, passed to `Decode` (utf8string.h:138). Stop condition: `QORTest` builds.

## Fix UTF16String::operator[]

Edit utf16string.h:128: same change (`size_t available = end() - it;`), passed to `Decode` (utf16string.h:129). Stop condition: `QORTest` builds.

## Add UTF-8 multibyte tests

Edit test/text/test_utf8string.cpp (already wired into QORTest, test/CMakeLists.txt:78): uncomment and keep `canGetRightCharsInUTF8String` (:72-80, Korean Right(3) - the RT1-shape case that fails today); add fixtures for Left, Mid and Erase with a 3-byte character straddling the cut point, `operator[]` at a multibyte character (returns the correct char32_t), and Transcode UTF8->UTF16 of a string with multibyte characters. Stop condition: `QORTest` builds.

## Add UTF-16 multibyte tests

Edit test/text/test_utf16string.cpp (already wired into QORTest, test/CMakeLists.txt:79): add a string containing a surrogate pair (e.g. an emoji via `\U0001F600`) and fixtures for Right/Left/Mid/Erase across the pair, and `operator[]` at the pair index returning U+1F600 (the runtime-proof case that decodes to U+F400 today). Stop condition: `QORTest` builds.

## Run the QORTest gate

Build `QORTest` via cmakebuild (D78) and run the executable (D8: no ctest). Stop condition: exit 0 with the multibyte fixtures included, including the re-enabled Korean UTF-8 Right(3) test.