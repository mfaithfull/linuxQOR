---
Type: Plan
Title: "Fix the codec value defects"
Parent: "../plan.md"
Level: 1
Cursor: 7
Items:
  - Title: Fix the UTF-16 lone-surrogate value
    Status: Atomic
    Content:
  - Title: Fix the ISO available underflow
    Status: Atomic
    Content:
  - Title: Fix the ASCII signedness
    Status: Atomic
    Content:
  - Title: Fix the C signedness
    Status: Atomic
    Content:
  - Title: Rewrite the unpaired high surrogate test
    Status: Atomic
    Content:
  - Title: Add codec-value tests
    Status: Atomic
    Content:
  - Title: Run the QORTest gate
    Status: Atomic
    Content:
---

## Goal

Codecs return correct values (review A3, A4, A15): a lone UTF-16 high surrogate decodes to the replacement character, the ISO codecs no longer corrupt the caller's `available`, and the C/ASCII codecs no longer sign-extend on signed-char platforms.

## Context

Inherited from the parent plan (15 Dec 2026):

- Parent goal: fix the qor_text review defects (docs/text_review.md sections A-D) in the section E priority order; this is the fifth item - wrong values returned by codecs.
- Locked decisions: verification is D3 (compiler as judge), D8 (no ctest), D78 (cmakebuild only), D17 (Windows x64 only; the tree also builds on Linux, and char signedness is implementation-defined, so the A15 fix and its test stay platform-independent). The gate is `QORTest` (test/CMakeLists.txt:80-81 builds test_utf16codepage.cpp and test_utf8codepage.cpp; :71-81 is the text-test list the new file joins). The fix-shape decisions below graduate to `docs/agent/DECISIONS.md` when the item executes.
- Sibling root items: Fix the Insert(0) crash (Refined); Fix the unit-count confusion (Refined); Fix the conversion surface (Refined); Fix the move and length defects (Refined); Fix the Trim implementation; Add the missing string API.

Evidence (docs/text_review.md A3/A4/A15, runtime proofs, code re-read 15 Dec 2026):

- A3 - `UTF16CodePage::Decode` (utf16.cpp:60-100): the lone high surrogate path computes `cp = (c - SurrogateHighStart) << 10` (:81) - U+D83D alone decodes to U+F400. The lone low surrogate path (:87-92) already returns `ReplacementCodePoint` - the function is internally inconsistent. Runtime proof: U+D83D alone -> U+F400.
- The test suite is internally inconsistent too: `utf16DecodeLoneLowSurrogateYieldsReplacement` (test_utf16codepage.cpp:136-146) asserts a lone low surrogate yields 0xFFFD and passes, while `utf16DecodeUnpairedHighSurrogateIsTolerated` (:148-160) only asserts `isNotEqualTo(0xFFFD)` - satisfied by the garbage U+F400, enshrining it with a weak assertion (its comment claims "Windows compatibility" tolerance, but the current value is neither pass-through nor rejection).
- A4 - the four ISO codecs guard with a post-decrement: isolatin1.cpp:561, isolatin2.cpp:563, iso8859-3.cpp:548, iso8859-4.cpp:562 all use `if (chars != nullptr && available-- > 0)` with no in-body decrement. With `available == 0` the guard rejects but the post-decrement still corrupts the caller's value to SIZE_MAX. Runtime proof: `Decode(avail=0)` returns avail = 18446744073709551615 and code point U+00FF. The UTF-8/16/32/C/ASCII codecs guard correctly (`available != 0` / `> 0` with `--available` in the body - ascii.cpp:30-33, c.cpp:29-32).
- A15 - `ASCIICodePage::Decode` (ascii.cpp:32) and `CCodePage::Decode` (c.cpp:31) compute `cp = static_cast<uint32_t>(*chars++)`; where `char` is signed (implementation-defined; Linux toolchains sign it) bytes >= 0x80 sign-extend to huge code points (0x80 -> 0xFFFFFF80). The fix is a no-op where `char` is unsigned.
- Doc mirrors exist for every edited file: utf16.md, isolatin1.md, isolatin2.md, iso8859-3.md, iso8859-4.md, ascii.md, c.md under docs/src/qor/essentials/text/codepage(s)/...

## Decisions

- **A3 - lone high surrogate yields U+FFFD**: delete the garbage-value assignment at utf16.cpp:81; `cp` is already initialised to `ReplacementCodePoint` (:62), so the lone high surrogate falls through to `return CodePoint(ReplacementCodePoint)` with the unit consumed (:82-83 unchanged). Rationale: (1) the lone low surrogate path in the same function already returns `ReplacementCodePoint` and has a passing test - consistency; (2) the UTF-8 codec emits `ReplacementCodePoint` for invalid sequences; (3) lone surrogates are not valid Unicode scalar values - pass-through would carry invalid scalars through strings, iteration and transcode; (4) the current garbage satisfies neither tolerance nor rejection. Windows pass-through is rejected: it would also require flipping the lone low surrogate behaviour (inconsistent), and the review's own proof shows the current value is garbage either way.
- **A3 test**: rewrite `utf16DecodeUnpairedHighSurrogateIsTolerated` (test_utf16codepage.cpp:148-160) to assert exactly 0xFFFD, rename it to mirror the low-surrogate test (`utf16DecodeUnpairedHighSurrogateYieldsReplacement`), and update the comment - it is no longer "tolerated".
- **A4 - guard shape**: adopt the existing ASCII/C shape (`available > 0` check, `--available` in the body) in all four ISO codecs - aligns them with the rest of the library. After the fix `Decode(avail=0)` leaves `available` at 0 and returns the default 255. The default "no data" code point (255 in C/ASCII/ISO vs U+FFFD in the UTF codecs) is an observation, left as-is - a behaviour change with no runtime proof of harm; record it in the mirrors if they discuss it.
- **A15 - signedness**: cast through `unsigned char` (`static_cast<uint32_t>(static_cast<unsigned char>(*chars++))`) in ascii.cpp:32 and c.cpp:31 - correct on every platform regardless of `char` signedness, a no-op where `char` is unsigned. The test pins 0x80 -> 0x80: it catches the sign-extension wherever `char` is signed and passes wherever it is unsigned.
- **Test placement**: A3 rewrites the existing case in test_utf16codepage.cpp; A4 and A15 get a new `test/text/test_codecvalues.cpp` wired into the QORTest text-test list (test/CMakeLists.txt:71-81), instantiating the code pages directly (the `UTF16CodePage page;` pattern, test_utf16codepage.cpp:138): ISO `Decode(avail=0)` leaves `available` unchanged for all four codecs; ASCII/C `Decode` of byte 0x80 yields 0x80.
- **Doc mirrors**: read utf16.md, the four ISO mirrors, ascii.md and c.md before editing; update them in the same change if they record the contract - the lone-surrogate behaviour and the ISO guard behaviour.
- **Out of scope**: unifying the default "no data" code point (observation); lone-surrogate behaviour on the Encode side (utf16.cpp:42-53 - not flagged); guard style of the UTF/C/ASCII codecs (already correct).
- **Atomicity - recorded exemptions.** Two items span more than one file or more than one action and stay merged; the plan is at its seven-item cap (PLAN-FORMAT.md:61, SKILL.md:21), so splitting them would breach the breadth rule. Recorded here rather than left implicit:
  - *Item 2 (ISO available underflow)* spans isolatin1.cpp, isolatin2.cpp, iso8859-3.cpp and iso8859-4.cpp - four files, one identical guard fix (`available-- > 0` -> `available > 0` plus `--available` in the body). Splitting into four items would put the plan at ten; the four edits are one decision applied to four copies, with one shared stop condition. One landing.
  - *Item 6 (codec-value tests)* creates test/text/test_codecvalues.cpp **and** wires it into test/CMakeLists.txt:71-81, then reconfigures (D78). A new test file is not compiled until it is in the `add_executable` list, so the file and its wiring are one coupled action - they cannot land separately without a broken build. One landing.
  - Every other item in this plan is one file, one edit.

Build, run and test facts (so no research is needed at the gate):

- **Build**: `cmake -S . -B cmakebuild -DCMAKE_BUILD_TYPE=Debug`, then `cmake --build cmakebuild --target QORTest --config Debug`. Re-run the configure step after any CMakeLists.txt change (D78) - item 6 adds a source file, so it must reconfigure. `cmakebuild` is the only CMake tree; `build/` holds IDE project files and is never configured or built.
- **Run**: from the exe's own output directory - `cmakebuild\test\Debug\QORTest.exe`. Green = `[OK](n/n)` in the output **and** shell exit code 0 (D8: no ctest, no `add_test`).
- **The gate is the whole suite**: `QORTest` is one executable over the entire test tree (test/CMakeLists.txt:5-81), not just the text tests. A failure in any other area fails this gate - read the failing case name before assuming your edit caused it.
- **Constructing a test case**: a case is `qor_pp_test_case(name) { ... }` from `src/qor/tdd/tdd.h`; the macro auto-registers through `AutoReg` (src/qor/tdd/test/testmacros.h:7-10), so there is no registration list to edit. Case names are camelCase; every assertion chains a proposition (`qor_pp_assert_that(expr).isEqualTo(...)`); assert on observable API state, not internals. A **new** test file goes under `test/text/`, named `test_<thing>.cpp`, added to the `add_executable(QORTest ...)` list at test/CMakeLists.txt:5-81, then reconfigured. Conventions: `memory-bank/codingConventions.md` (## Tests).
- **Existing wired files**: `test/text/test_utf16codepage.cpp` (:80) and `test/text/test_utf8codepage.cpp` (:81) are already in QORTest, so the surrogate-test rewrite (item 5) needs no CMake change; only the new `test_codecvalues.cpp` (item 6) does.
- **Codec instantiation for fixtures**: instantiate a code page directly - `UTF16CodePage page;` (the pattern at test_utf16codepage.cpp:138) - then call `Decode` with an explicit `available` and assert the returned code point and the unchanged `available`. The ISO underflow case passes `available = 0`; the signedness case feeds byte 0x80. Char signedness is implementation-defined (D17), so the 0x80 fixture asserts 0x80 regardless of platform - it catches sign-extension where `char` is signed and passes where it is unsigned.

## Fix the UTF-16 lone-surrogate value

Delete the garbage-value assignment at utf16.cpp:81 per the A3 Decision, so a lone high surrogate consumes its unit and returns `ReplacementCodePoint`, matching the lone low surrogate path (:87-92). Update the utf16 doc mirror if it records the behaviour. Stop condition: `QORTest` builds via cmakebuild (D78).

## Fix the ISO available underflow

Replace `available-- > 0` with `available > 0` and add `--available;` in the body, in isolatin1.cpp:561, isolatin2.cpp:563, iso8859-3.cpp:548 and iso8859-4.cpp:562, per the A4 Decision (the ASCII/C shape). Update the ISO doc mirrors if they record the guard. Stop condition: `QORTest` builds.

## Fix the ASCII signedness

Cast through `unsigned char` in ascii.cpp:32 per the A15 Decision. Update the ascii doc mirror if it records the behaviour. Stop condition: `QORTest` builds.

## Fix the C signedness

Cast through `unsigned char` in c.cpp:31 per the A15 Decision. Update the c doc mirror if it records the behaviour. Stop condition: `QORTest` builds.

## Rewrite the unpaired high surrogate test

Edit test/text/test_utf16codepage.cpp:148-160 per the A3 test Decision: assert exactly 0xFFFD, rename to `utf16DecodeUnpairedHighSurrogateYieldsReplacement`, update the comment. Stop condition: `QORTest` builds.

## Add codec-value tests

Create test/text/test_codecvalues.cpp and wire it into the QORTest text-test list (test/CMakeLists.txt:71-81): ISO `Decode(avail=0)` leaves `available` at 0 for ISOLatin1/ISOLatin2/ISO8859-3/ISO8859-4 (the RT4 underflow case, currently SIZE_MAX); ASCII and C `Decode` of byte 0x80 yields 0x80 (the A15 sign-extension case, currently 0xFFFFFF80 where `char` is signed). Stop condition: `QORTest` builds.

## Run the QORTest gate

Build `QORTest` via cmakebuild (D78) and run the executable (D8: no ctest). Stop condition: exit 0 with the rewritten surrogate test and the codec-value fixtures included.

## Resume

`Cursor: 7` - all seven items are executed; this plan is complete and its parent advances to item 6. Landed 16 Dec 2026, decision graduated to `docs/agent/decisions/D168.md`.

- Item 1, lone-surrogate value: the garbage assignment at utf16.cpp:81 is deleted, so a lone high surrogate consumes its unit and returns `ReplacementCodePoint`, matching the lone low surrogate path. utf16.md rewritten to drop the "tolerated / shifted high value" claim.
- Item 2, ISO available underflow: `available-- > 0` became `available > 0` with `--available` in the body in all four ISO codecs, the shape the rest of the library already used. The four mirrors now record that `available` is left unchanged.
- Items 3 and 4, signedness: ascii.cpp:32 and c.cpp:31 cast through `unsigned char`. Both mirrors record that 0x80 decodes to 0x80 wherever `char` is signed.
- Item 5, test rewrite: `utf16DecodeUnpairedHighSurrogateIsTolerated` is now `utf16DecodeUnpairedHighSurrogateYieldsReplacement`, asserting exactly 0xFFFD.
- Item 6, codec-value tests: `test/text/test_codecvalues.cpp` created with six fixtures and wired at test/CMakeLists.txt:82, then reconfigured.
- Item 7, gate: RED `[FAIL](7/759)` exit 7 with every value matching the review; GREEN `[OK](759/759)` exit 0.

Two things a resuming session should know. First, the plan predicted the ASCII/C fixtures would pass either way on this toolchain because the review claimed `char` is unsigned on Windows; measured, this MSVC x64 build has **signed** `char` (`CHAR_MIN == -128`) and the un-fixed `Decode` returned 0xFFFFFF80, so all seven edits are load-bearing here. Second, the pre-existing `utility(274): warning C4244 … _Ty2=char8_t` in qor_text appears identically in the RED build and is not caused by these edits.