---
Type: Plan
Title: "Interop and conversion"
Parent: "../plan.md"
Level: 2
Cursor: 0
Items:
  - Title: Add the std interop constructors to the string classes
    Status: Atomic
    Content:
  - Title: Add NUL-terminated c_str()/data() to the string and buffer classes
    Status: Atomic
    Content:
  - Title: Add the symmetric UTF-16 conversion helpers
    Status: Atomic
    Content:
  - Title: Add the conversion policy parameter
    Status: Atomic
    Content:
  - Title: Update the doc mirrors
    Status: Atomic
    Content:
  - Title: Add interop and conversion tests
    Status: Atomic
    Content:
  - Title: Run the QORTest gate
    Status: Atomic
    Content:
---

## Goal

Close the interop and conversion-ergonomics gaps review Section C reports: constructors from std::string/std::u16string/std::u32string, non-mutating NUL-terminated `c_str()`/`data()` on the string classes, symmetric UTF-16 std-string helpers, and a conversion policy parameter - on top of the conversion-surface fixes this effort lands first.

## Context

Inherited from AddMissingStringAPI (Level 1), which inherits the root plan (15 Dec 2026):

- Root goal: fix the qor_text review defects in the section E priority order, then add the missing string API surface (section C). This is the last item, so it assumes the sibling fixes have landed.
- Locked decisions: verification is D3 (compiler as judge), D8 (no ctest), D78 (cmakebuild only), D17 (x64 only; the tree also builds on Linux, so platform-sensitive fixtures stay guarded). The gate is `QORTest`; the string tests are already wired (test/CMakeLists.txt:73-79) - no CMake change for these tests.
- Sibling capability groups: Comparison; Mutation; Search and inspection; Case and Unicode; Numeric conversion; Registry lookup.
- Dependencies (rides, does not redo): the sibling "Fix the conversion surface" lands A10 (const Transcode), A11 (the `std_string_char_for` wchar_t mappings via conditional typedefs) and A12 (UTF16String wchar_t constructors, active when `sizeof(wchar_t)==2`) - this item builds the std-interop constructors on those. The sibling "Fix the move and length defects" lands A7 (`data()` must not mutate Length, by removing the silent `EnsureNullTermined` append) - this item's `c_str()` adds the explicit uncounted NUL guarantee back, keeping Length correct, so it rides A7 and does not reintroduce the A7 defect.

Evidence (docs/text_review.md section C, re-read 15 Dec 2026; code re-read 16 Dec 2026):

- "Interop: no constructors from std::string/std::u16string/std::u32string; no wchar_t constructors or std::wstring interop (A11/A12); no c_str()/data() on the string classes (only view()); explicit ToUtf8/FromUtf8 exist only for UTF-8 (utf8.cpp:228-285) - no symmetric helpers for UTF-16/UTF-32/code pages."
- "Conversion ergonomics: Transcode is the only cross-encoding path, is non-const (A10), constructs a throwaway target, and has no error/replacement policy control (codecs always substitute U+FFFD with no strict mode or hook)."
- `ToUtf8(const std::u32string&)` / `FromUtf8(const std::string&)` are free functions declared at utf8.h:29-31 (`qor_pp_module_interface`) and defined at utf8.cpp:228-285 - UTF-8 only.
- `view()` is the only buffer accessor on the string classes (abstractstring.h:93); there is no `c_str()`/`data()`. `MutableBuffer` already has `c_str()`/`GetData()` (mutablebuffer.h:321-329) returning `m_p`, but not NUL-terminated; `ConstBuffer` has `c_str()` (constbuffer.h:124-127).
- `EncodedBuffer<T, Mib> : public MutableBuffer<T, EncodedBufferLayout>` (encodedbuffer.h:34), so a NUL guarantee added to `MutableBuffer::c_str()` is inherited by EncodedBuffer - no separate encodedbuffer.h edit.
- Every modifiable string type overrides `GetModifiableBufferObject()` (utf8string.h:253, simplestring.h:174, localstring.h:198, utf16string.h:244); CodeString does not (immutable ConstBuffer, base returns nullptr). The base `c_str()` can therefore serve all mutable types through that hook and fall back to `view().data()` for CodeString.

Build, run and test facts (so no research is needed at the gate):

- **Build**: `cmake -S . -B cmakebuild -DCMAKE_BUILD_TYPE=Debug`, then `cmake --build cmakebuild --target QORTest --config Debug`. Re-run the configure step after any CMakeLists.txt change (D78); this plan changes no CMakeLists.txt. `cmakebuild` is the only CMake tree; `build/` holds IDE project files and is never configured or built.
- **Run**: from the exe's own output directory - `cmakebuild\test\Debug\QORTest.exe`. Green = `[OK](n/n)` in the output **and** shell exit code 0 (D8: no ctest, no `add_test`).
- **The gate is the whole suite**: `QORTest` is one executable over the entire test tree (test/CMakeLists.txt:5-81). A failure in any other area fails this gate - read the failing case name before assuming your edit caused it.
- **Constructing a test case**: a case is `qor_pp_test_case(name) { ... }` from `src/qor/tdd/tdd.h`; the macro auto-registers through `AutoReg` (src/qor/tdd/test/testmacros.h:7-10), so there is no registration list to edit. Case names are camelCase; every assertion chains a proposition (`qor_pp_assert_that(expr).isEqualTo(...)`); assert on observable API state, not internals.
- **Wide-literal / wchar_t fixtures**: `L"..."` is `wchar_t` (2 units on Windows, 4 on Linux) - guard every wchar_t-typed fixture with `#if sizeof(wchar_t)==2` so both platforms compile (the A12 precedent in FixConversionSurface).
- **No new test file is needed here**: `test/text/test_utf8string.cpp` (:78) and `test/text/test_utf16string.cpp` (:79) are already wired, so this item edits existing files and needs no CMake change.

## Decisions

- **std-interop constructors**: each string class gains a constructor from the `std::basic_string` type its `ToStdString` produces (the inverse), copying units through the buffer - the storage char and the std char are the same width, so the constructor is a unit copy (reinterpret per element), not a codec round-trip. wchar_t-typed constructors are platform-guarded (`sizeof(wchar_t)==2`) per the A12 precedent. CodeString is out of scope - immutable embedded text, its literal constructors cover its use.
- **c_str()/data() - NUL-terminated guarantee (settled 16 Dec 2026)**: the string classes gain non-mutating `c_str()`/`data()` that return a NUL-terminated pointer. The guarantee lands in `MutableBuffer::c_str()` (mutablebuffer.h): ensure a trailing NUL at `m_p[Length]` **without incrementing Len** (explicit and uncounted, per the sibling A7 stance), detaching under CoW (RefCount > 1) first so a shared buffer is not corrupted. `EncodedBuffer` inherits it (encodedbuffer.h:34) - no separate edit. The base string `c_str()`/`data()` (abstractstring.h) serve the mutable types through `GetModifiableBufferObject()->c_str()` and fall back to `view().data()` for CodeString; for a literal-constructed CodeString the literal's own terminator sits at `m_unitCount`, so it is NUL-terminated, while a pointer-constructed ConstBuffer is not guaranteed - recorded as a caveat. This rides A7: A7 removed the silent Length-changing NUL append from `data()`; this adds the explicit uncounted NUL to `c_str()`, keeping Length correct. `view()` stays as-is.
- **UTF helpers - UTF-16 only (settled 16 Dec 2026)**: add `ToUtf16(const std::u32string&) -> std::u16string` and `FromUtf16(const std::u16string&) -> std::u32string` declared in utf16.h (`qor_pp_module_interface`) and defined in utf16.cpp, mirroring the UTF-8 pair (utf8.h:29-31, utf8.cpp:228-285). UTF-32 needs no helper - `std::u32string` is already the code-point form, so a helper would be identity (UCS4String's constructors cover its std interop). The code-page path is not added - Transcode plus the Registry lookup group cover custom encodings.
- **Conversion policy - a parameter (settled 16 Dec 2026)**: a `ConversionPolicy` parameter, not a hook. `Substitute` (default) keeps the existing U+FFFD behaviour; `Strict` surfaces invalid input (throws `std::invalid_argument`, consistent with the library's std-exception use) instead of silently substituting. The parameter lands on `Transcode` and a policy-aware transcode helper in abstractstring.h; the interop constructors route through the policy-aware path with the default `Substitute` (exposing the parameter on the constructors is a follow-up). The Strict detection mechanism is the implementer's choice within the conversion path; no codec change is assumed. The default keeps existing behaviour unchanged.
- **Out of scope**: re-fixing A10/A11/A12 (sibling conversion-surface item); the A7 `data()` mutation itself (sibling move-and-length item); a full error-handling framework beyond the policy parameter; UTF-32 and code-page std helpers (identity / covered by Transcode+registry); exposing the policy parameter on the constructors (follow-up); std-interop assignment operators (the constructors cover construction; assignment is a follow-up if wanted).

## Add the std interop constructors to the string classes

Edit these four enumerated headers, in one coherent change, adding constructors from the matching `std::basic_string` types (unit copy through the buffer; wchar_t-typed constructors guarded `#if sizeof(wchar_t)==2`): utf8string.h - `UTF8String` from `std::string` (char8_t<-char) and `std::u8string`; utf16string.h - `UTF16String` from `std::u16string` and `std::wstring` (rides A12); simplestring.h - `SimpleString(const std::basic_string<charT>&)` (template, covers ASCIIString/UCS2String/UCS4String); localstring.h - `LocalString` from the mapped std string (`std::string` for char8_t). CodeString is out of scope. Four units of one kind over four named artifacts - within the leaf budget. Stop condition: `QORTest` builds via cmakebuild (D78) - the constructors instantiate for UTF8String and UTF16String.

## Add NUL-terminated c_str()/data() to the string and buffer classes

Edit abstractstring.h and mutablebuffer.h, in one coherent change: mutablebuffer.h - make `MutableBuffer::c_str()` guarantee a trailing NUL at `m_p[Length]` without incrementing Len (explicit and uncounted, per A7), detaching under CoW (RefCount > 1) first; `EncodedBuffer` inherits it (encodedbuffer.h:34), no separate edit. abstractstring.h - add non-mutating `c_str()`/`data()` on the string base serving the mutable types through `GetModifiableBufferObject()->c_str()` and falling back to `view().data()` for CodeString (literal-constructed CodeString is NUL-terminated; pointer-constructed ConstBuffer is not - recorded caveat). Two units of one kind over two named artifacts - within the leaf budget. Rides sibling A7. Stop condition: `QORTest` builds via cmakebuild (D78) - `c_str()` returns a NUL-terminated pointer and `Length()` is unchanged across the call.

## Add the symmetric UTF-16 conversion helpers

Edit utf16.h (declarations, `qor_pp_module_interface`) and utf16.cpp (definitions), adding `ToUtf16(const std::u32string&) -> std::u16string` and `FromUtf16(const std::u16string&) -> std::u32string` mirroring the UTF-8 pair (utf8.h:29-31, utf8.cpp:228-285), encoding/decoding through `UTF16CodePage`. UTF-32 and code-page helpers are not added (recorded above). Two units of one kind over two named artifacts - within the leaf budget. Stop condition: `QORTest` builds via cmakebuild (D78).

## Add the conversion policy parameter

Edit abstractstring.h only, in one coherent change: add a `ConversionPolicy` enum (`Substitute` default = U+FFFD, `Strict` = surface invalid input by throwing `std::invalid_argument`); add the policy parameter to `Transcode` and a policy-aware transcode helper; the Strict detection mechanism is within the conversion path (no codec change assumed). The default keeps existing behaviour unchanged. One unit of one kind over one named artifact - within the leaf budget. Stop condition: `QORTest` builds via cmakebuild (D78) - the default path is unchanged and existing tests stay green.

## Update the doc mirrors

Edit the enumerated doc mirrors to record the new surface and the stated dependencies: `docs/src/qor/essentials/text/abstractstring.md` (c_str/data NUL-terminated + non-mutating, std-interop constructors, ConversionPolicy); `docs/src/qor/essentials/text/buffers/mutablebuffer.md` (the uncounted NUL guarantee on c_str(), Length unchanged, rides A7); `docs/src/qor/essentials/text/codepage/codepages/utf16.md` (ToUtf16/FromUtf16); and the derived string mirrors that record the constructors (utf8string.md, utf16string.md, simplestring.md, localstring.md). Six units of one kind (doc edits) - within the leaf budget. Stop condition: re-read of the mirrors reflects the additions.

## Add interop and conversion tests

Add test cases to `test/text/test_utf8string.cpp` (test/CMakeLists.txt:78) and `test/text/test_utf16string.cpp` (:79): construct from `std::string`/`std::u16string` and round-trip; `c_str()`/`data()` returns a NUL-terminated pointer without changing `Length()` (the A7 case - Length stable across the call); UTF-16 `ToUtf16`/`FromUtf16` round-trip; the policy seam's default (U+FFFD) and a `Strict` case throwing on malformed input. wchar_t-typed fixtures guarded `#if sizeof(wchar_t)==2`. Two units of one kind over two named artifacts - within the leaf budget. Stop condition: `QORTest` builds with the new fixtures listed.

## Run the QORTest gate

Build `QORTest` via cmakebuild (D78) and run the executable (D8: no ctest). Stop condition: exit 0 with the interop/conversion fixtures included and the existing suite still green.