---
Type: Plan
Title: "Fix the conversion surface"
Parent: "../plan.md"
Level: 1
Cursor: 7
Items:
  - Title: Fix the wchar_t mapping and align ToStdString overrides
    Status: Atomic
    Content:
  - Title: Fix the base conversion operator and const Transcode
    Status: Atomic
    Content:
  - Title: Delete the LocalString duplicate conversion operator
    Status: Atomic
    Content:
  - Title: Add UTF16String wchar_t constructors
    Status: Atomic
    Content:
  - Title: Add conversion tests, UTF-8 family
    Status: Atomic
    Content:
  - Title: Add conversion tests, mapping family
    Status: Atomic
    Content:
  - Title: Run the QORTest gate
    Status: Atomic
    Content:
---

## Goal

The std conversion surface compiles and does what it promises (review A8-A12): the dead `std_string_char_for` wchar_t mappings work, the base and LocalString conversion operators are well-formed, `Transcode` is callable on a const string, and `UTF16String`/`WindowsString` can be built from wide literals.

## Resume

EXECUTED 16 Dec 2026. `Cursor: 7` equals the item count - all seven Atomic items closed. The mapping
resolves through conditional typedefs, the SimpleString and UTF16String `ToStdString` overrides
declare the mapped type, the base conversion operator declares that same mapped type, `Transcode` is
`const`, LocalString's ill-formed duplicate operator is deleted, and `UTF16String` takes wchar_t
constructors constrained by `enable_if_t<sizeof(wchar_t)==2>`. Five fixtures landed across
test_utf8string.cpp, test_localstring.cpp, test_ucs2string.cpp and test_utf16string.cpp, and the gate
ran green: `QORTest` built via cmakebuild and `QORTest.exe` printed `[OK](747/747)` with exit code 0.
The plan's compile probes are satisfied by those compiled tests. Three things the compiler forced are
recorded in `docs/agent/decisions/D166.md`: `#if sizeof(wchar_t)==2` is not preprocessable (C1017), so
the wchar_t fixtures use `#if defined(_WIN32)`; `qor_pp_assert_that` cannot take a `std::wstring`
(StringSubject hardcodes `std::string`), so that fixture asserts through a bool comparison; and the
pre-existing `canEraseFromUTF16String` comparison had to be neutralised against the mapped type. All
four doc mirrors record the platform-dependent `ToStdString` return type. Nothing left in this plan;
the parent advances to item 4, "Fix the move and length defects"
(`../FixMoveAndLengthDefects/plan.md`).

## Context

Inherited from the parent plan (15 Dec 2026):

- Parent goal: fix the qor_text review defects (docs/text_review.md sections A-D) in the section E priority order; this is the third item - compile breaks and blocked use cases on the conversion machinery.
- Locked decisions: verification is D3 (compiler as judge), D8 (no ctest), D78 (cmakebuild only), D17 (Windows x64 only; the tree also builds on Linux per test/CMakeLists.txt branches, so platform-sensitive fixtures stay guarded). The gate is `QORTest` (test/CMakeLists.txt:73-80 builds test_localstring.cpp, test_ucs2string.cpp, test_utf8string.cpp, test_utf16string.cpp). The fix-shape decisions below graduate to `docs/agent/DECISIONS.md` when the item executes.
- Sibling root items: Fix the Insert(0) crash (Refined); Fix the unit-count confusion (Refined); Fix the move and length defects; Fix the codec value defects; Fix the Trim implementation; Add the missing string API.

Evidence (docs/text_review.md A8-A12 + B43, compile proofs, code re-read 15 Dec 2026):

- `std_string_char_for` (abstractstring.h:17-39): primary maps C->C; `char8_t`->`char` works (:23-27); the wchar_t specializations (:29-39) are keyed on `std::enable_if<sizeof(wchar_t)==N, charT>`, a distinct type from charT, so they never match - dead code. Consequence: on Windows `UCS2String::ToStdString()` returns `std::u16string`, not `std::wstring`.
- Base conversion operator (abstractstring.h:109-112): declares `operator std::basic_string<remove_cv<CharT>>()` but returns `ToStdString()`, whose virtual return type (:97) is the *mapped* `std_string_char_for<remove_cv<CharT>>::type`. For CharT=char8_t it declares `std::u8string` and returns `std::string` - C2440; every UTF8String implicit conversion fails.
- `LocalString` conversion operator (localstring.h:131-134): same defect (`operator std::basic_string<C>()` returning mapped `ToStdString()`, C2440 at localstring.h:133) and it hides the base operator of the same signature, so ISOLatin1String etc. have no working implicit conversion at all.
- `Transcode` (abstractstring.h:133-147): not const - `const UTF8String s; s.Transcode<UTF16String>()` is C2662. It constructs a throwaway `Target temp` purely to fetch the target codec via `temp.GetCodec()` (GetCodec is const, :282); every member it calls is const, so adding `const` should compile.
- Hardcoded `ToStdString` overrides (B43): SimpleString (simplestring.h:112-115) and UTF16String (utf16string.h:153-156) hardcode `std::basic_string<charT>` and bypass the mapping; CodeString (codestring.h:101-104) and LocalString (localstring.h:126-129) already use `std_string_char_for`. UTF8String (utf8string.h:162-165) hardcodes `char`, which matches the working char8_t->char mapping. If the wchar_t specializations are fixed, the SimpleString/UTF16String overrides no longer match the base virtual on Windows (no covariance across unrelated types) - they must be aligned in the same landing.
- `MutableBuffer::ToStdString<C>` (mutablebuffer.h:371-377): `s.assign((const C*)m_p, Length())` - a unit reinterpret cast; valid for same-width mappings (char16_t<->wchar_t on Windows, char32_t<->wchar_t on Linux, char8_t->char).
- `WindowsString` is `UTF16String` (strings.h:43); `UCS2String`/`UCS4String` are `SimpleString<char16_t>`/`SimpleString<char32_t>` (strings.h:12-13). `UTF16String s(L"hi")` is C2665 - no wchar_t constructor.
- Doc mirrors exist for every edited header: abstractstring.h:3, simplestring.h:3, localstring.h:3, utf16string.h:3, strings.h:3 -> docs/src/qor/essentials/text/...

Build, run and test facts (so no research is needed at the gate):

- **Build**: `cmake -S . -B cmakebuild -DCMAKE_BUILD_TYPE=Debug`, then `cmake --build cmakebuild --target QORTest --config Debug`. Re-run the configure step after any CMakeLists.txt change (D78); this plan changes no CMakeLists.txt. `cmakebuild` is the only CMake tree; `build/` holds IDE project files and is never configured or built.
- **Run**: from the exe's own output directory - `cmakebuild\test\Debug\QORTest.exe`. Green = `[OK](n/n)` in the output **and** shell exit code 0 (D8: no ctest, no `add_test`).
- **The gate is the whole suite**: `QORTest` is one executable over all test files (test/CMakeLists.txt:71-81), so a compile break anywhere in the text tests fails this plan's gate even when only one file was edited. Run the full suite, not a filter.
- **Test shape**: `qor_pp_test_case(Name)` auto-registers via `AutoReg` (test/testmacros.h:7-10); assertions use `qor_pp_assert_that`. No runner registration needed for new cases in existing files.
- **Wide-literal fixtures**: `L"..."` is `wchar_t` (2 units on Windows, 4 on Linux) - guard every wchar_t-typed fixture with `#if sizeof(wchar_t)==2` so both platforms compile. UTF-8 fixtures use `u8"..."`; a non-BMP char needs `\U0001F600` (MSVC needs `/Zc:literalPreprocessor`-era literals; the tree already builds them).

## Decisions

- **Mapping fix shape** (A11): repair the dead specializations with conditional typedefs in full specializations - `std_string_char_for<char16_t>::type = std::conditional_t<sizeof(wchar_t)==2, wchar_t, char16_t>` and `std_string_char_for<char32_t>::type = std::conditional_t<sizeof(wchar_t)==4, wchar_t, char32_t>`. Keep `char8_t`->`char`. No second template parameter, no SFINAE on the primary - the minimal repair of the original enable_if intent.
- **Override alignment** (B43) lands with the mapping fix (item 1), so the build stays green: mapping alone breaks the SimpleString/UTF16String overrides on Windows; alignment alone is a no-op today (the mapping is identity before the fix). SimpleString and UTF16String `ToStdString` switch to `std_string_char_for<charT>::type` + `m_buffer.template ToStdString<mapped>()`. UTF8String (char, matches the working mapping), CodeString and LocalString (already mapped) stay as they are.
- **Base operator** (A8): declare the mapped type - `operator std::basic_string<typename std_string_char_for<std::remove_cv<CharT>::type>::type>() const` returning `ToStdString()`. Well-formed and consistent with the virtual. UTF8String converts to `std::string`; conversion to `std::u8string`/`u16string`/`u32string` is not promised here - std-interop constructors are item 7.
- **LocalString operator** (A9): delete localstring.h:131-134 (the ill-formed duplicate that hides the base); the base mapped operator then serves ISOLatin1String etc. (`std::string` for char8_t). This is its own item, after the base-operator item: the delete only pays off once the base is well-formed, and the base operator's body is uninstantiated until used, so the build stays green at both steps.
- **const Transcode** (A10): add `const` to abstractstring.h:134. The throwaway `Target temp` codec fetch stays - it works (GetCodec is const) and is not a correctness defect; cleanup is optional and out of scope.
- **wchar_t constructors** (A12): `UTF16String` gains `const wchar_t*` + count and `const wchar_t(&)[N]` constructors, active only when `sizeof(wchar_t)==2` (a `requires` clause or enable_if); on such platforms wchar_t and char16_t are the same width, so the constructors copy units per element. Where `sizeof(wchar_t)!=2` no wchar_t constructor exists - wide literals there are UCS4 territory (`UCS4String` already covers them). The `CodeStringW` typedef is not added: no in-tree consumer, the review names it only as a gap note.
- **Tests**: wchar_t-typed fixtures are platform-guarded (`#if sizeof(wchar_t)==2`) so both platforms compile; existing `qor_pp_test_case` / `qor_pp_assert_that` conventions; all four test files are already wired into QORTest (no CMakeLists change).
- **Doc mirrors**: read abstractstring.md, simplestring.md, utf16string.md and localstring.md before editing; update them in the same change if they record the contract - `ToStdString`'s return type becomes platform-dependent, which is a contract change worth recording.
- **Out of scope**: `std::hash` and std-interop constructors (item 7); `MutableBuffer`'s own `operator std::basic_string<T>()` (mutablebuffer.h:379-382 - buffer-level, internally consistent); the `{index}` message interpolation (B44).
- **Atomicity - recorded exemptions.** Two items span more than one file and stay merged; the plan is at its seven-item cap (PLAN-FORMAT.md:61, SKILL.md:21), so splitting them would breach the breadth rule. Recorded here rather than left implicit:
  - *Item 1 (mapping + override alignment)* spans abstractstring.h, simplestring.h and utf16string.h. Alignment alone is a no-op before the mapping fix, so it could land first - but splitting costs two items for no independent stop condition, and the three edits are one contract change (`ToStdString`'s return type becomes platform-dependent). One landing, one stop condition.
  - *Item 6 (mapping-family tests)* spans test_localstring.cpp, test_ucs2string.cpp and test_utf16string.cpp. The three fixture groups prove one decision (the wchar_t mapping) and share one stop condition; splitting costs two items.
  - Every other item in this plan is one file, one edit.

## Fix the wchar_t mapping and align ToStdString overrides

Edit abstractstring.h:29-39 per the mapping-fix Decision (conditional typedefs replacing the dead enable_if specializations), and align the SimpleString (simplestring.h:112-115) and UTF16String (utf16string.h:153-156) `ToStdString` overrides to the mapped base signature per the alignment Decision - one landing, build green at the end. Update the doc mirrors if they record the contract. Stop condition: `QORTest` builds via cmakebuild (D78), and a compile probe shows `UCS2String::ToStdString()` yields `std::wstring` on Windows.

## Fix the base conversion operator and const Transcode

Edit abstractstring.h only, in two spots: declare the mapped type at :109-112 per the base-operator Decision, and add `const` to `Transcode` at :133-134 per the const-Transcode Decision. Update the abstractstring doc mirror if it records the contract. Stop condition: `QORTest` builds via cmakebuild (D78), and a compile probe shows `std::string s = utf8str;` and a `const UTF8String` calling `Transcode<UTF16String>()` both compile.

## Delete the LocalString duplicate conversion operator

Delete localstring.h:131-134 (the ill-formed duplicate that hides the base operator) per the LocalString Decision. No other file changes. Update the localstring doc mirror if it records the conversion. Stop condition: `QORTest` builds, and a compile probe shows `std::string s = isolatin1str;` compiles - which it only does because the base-operator item landed first.

## Add UTF16String wchar_t constructors

Add the `const wchar_t*` + count and `const wchar_t(&)[N]` constructors to utf16string.h per the wchar_t-constructors Decision (active only when `sizeof(wchar_t)==2`, per-unit copy). Update the utf16string doc mirror if it records the constructors. Stop condition: `QORTest` builds, and `UTF16String s(L"hi");` compiles on Windows.

## Add conversion tests, UTF-8 family

Add test cases to test/text/test_utf8string.cpp (already wired into QORTest): implicit conversion `std::string s = utf8str;` with content equality (A8), and a const `UTF8String` calling `Transcode<UTF16String>()` (A10). Stop condition: `QORTest` builds.

## Add conversion tests, mapping family

Add test cases to test_localstring.cpp (ISOLatin1String implicit conversion to `std::string`, A9), test_ucs2string.cpp (`ToStdString()` is `std::wstring` on Windows, A11) and test_utf16string.cpp (wide-literal construction `UTF16String s(L"hi")` and `WindowsString`, A12) - all wchar_t-typed fixtures guarded with `#if sizeof(wchar_t)==2` so both platforms compile. Stop condition: `QORTest` builds.

## Run the QORTest gate

Build `QORTest` via cmakebuild (D78) and run the executable (D8: no ctest). Stop condition: exit 0 with the conversion fixtures included.