---
Type: Plan
Title: "qor_text improvements"
Parent:
Level: 0
Cursor: 0
Items:
  - Title: Fix the Insert(0) crash
    Status: Refined
    Content: ./FixInsert0Crash/plan.md
  - Title: Fix the unit-count confusion
    Status: Refined
    Content: ./FixUnitCountConfusion/plan.md
  - Title: Fix the conversion surface
    Status: Refined
    Content: ./FixConversionSurface/plan.md
  - Title: Fix the move and length defects
    Status: Refined
    Content: ./FixMoveAndLengthDefects/plan.md
  - Title: Fix the codec value defects
    Status: Refined
    Content: ./FixCodecValueDefects/plan.md
  - Title: Fix the Trim implementation
    Status: Refined
    Content: ./FixTrimImplementation/plan.md
  - Title: Add the missing string API
    Status: Refined
    Content: ./AddMissingStringAPI/plan.md
---

## Goal

Fix the correctness defects the qor_text review confirmed (docs/text_review.md sections A-D), in the section E priority order, then add the missing string API surface an excellent string library should provide.

## Context

Origin: user request 15 Dec 2026 - the review of `src/qor/essentials/text` (excluding `shaping/`) was delivered and persisted to `docs/text_review.md`; the user confirmed charting this tree from the section E priority order. Every compile-level claim in the review was verified with MSVC 19.50 `/std:c++20 /Zs`, and every runtime claim by building and running probe programs against the actual headers (RT1-RT5). No code was modified during the review.

Evidence base (`docs/text_review.md`):

- Section A: 15 confirmed correctness bugs (A1-A15), each with file:line and compile/runtime proof where applicable.
- Section B: inconsistencies - `At` (unit-indexed, storage-unit type) vs `operator[]` (character-indexed, char32_t, O(n)); three length semantics (characters / storage units / bytes) undocumented per layer; return-type drift in Left/Right/Mid/Erase; `ToStdString` implementations disagree (hardcoded vs `std_string_char_for`); error handling split (IErrorReporting + `T(0)` vs `std::out_of_range` with an uninterpolated `{index}`); `ConstBuffer::rbegin/rend` UB on null `m_p`; rawiterator conversion hazards (non-explicit `operator bool()`/`operator dataT*()`, implicit reverse-from-forward, hidden `operator+` overload); global `#undef min/max` at namespace scope (mutablebuffer.h:14-16); reverse UTF-8/UTF-16 iteration lands mid-character (utf8iterator.h:33, utf16iterator.h:29); `WhileBlank` locale/isblank portability; registry initialization coupling and no mutex; `CloneBuffer` redeclared protected in every derived class; no virtual destructor in AbstractString; O(n^2) growth, `size |= scRounding` no-op, unimplemented Validate default; copyable buffer reference double-releases.
- Section C: missing API surface - comparison, mutation, search/inspection, case/Unicode, numeric conversion, std interop, registry lookup, Transcode ergonomics.
- Section D: status of the previously reported items in `docs/essentials_errors.md` (Trim guard fixed in 5a1cf699; char8_t operators still broken; lone-surrogate path still garbage; Insert(0)/data()/rounding/growth remain).
- Section E: the priority order - the item order of this plan.

Test and verification state: the text tests build into `QORTest` (test/CMakeLists.txt:71-81); `test/text/test_mutablebuffer.cpp` is already wired in (test/CMakeLists.txt:72). The suite covers ASCII-centric paths only - the one multibyte Right test is commented out (test_utf8string.cpp:73-80) - which is why A1-A7 shipped unnoticed. Every fix item therefore lands a regression test and a QORTest gate run.

## Decisions

Locked at charting (15 Dec 2026), recorded here rather than restated in full:

- Scope and order = the seven section E groups of `docs/text_review.md`, as the seven items below. Each item is refined into its own child plan; the fix-shape decisions land as D-entries in `docs/agent/DECISIONS.md` when each item is refined (no D-entry exists for this effort yet).
- Verification for every item: build `QORTest` via cmakebuild and run it to exit 0 - D3 (compiler as judge), D8 (no ctest), D78 (cmakebuild only), D17 (x64 only).
- Inherited, linked not restated: D3, D8, D17, D78.

## Fix the Insert(0) crash

A1: `MutableBuffer::Insert(0, src)` corrupts memory / crashes (mutablebuffer.h:440-445). The shift loop `while (counter >= index)` with `index == 0` decrements `counter` past 0 to SIZE_MAX and keeps writing out of bounds. Runtime proof: `Insert(0, "X")` into a 3-unit buffer crashed with 0xC0000005. Memory corruption in a shipped buffer API - first priority. Child plan: `./FixInsert0Crash/plan.md`.

## Fix the unit-count confusion

A2: character-count / unit-count confusion in the Decode calls breaks the library's core multibyte promise. `AbstractCharacterCodec::Decode(chars, available)` treats `available` as remaining storage units and decrements it by units consumed (utf8.cpp:205-226, utf16.cpp:60-100), but `WriteUpToCount` (abstractstring.h:398-407) and `TranscodeCount` (abstractstring.h:419-429) pass the remaining character count. Runtime proof: decoding "a€" with available=2 (characters) yields 'a' then U+FFFD instead of U+20AC; with available=3 (units) it yields U+20AC correctly. `UTF8String::operator[]` (utf8string.h:137) and `UTF16String::operator[]` (utf16string.h:128) pass charCount = 1, so every multibyte character misdecodes (surrogate pair with available=1 decodes to U+F400 instead of U+1F600). This breaks Left, Right, Mid, Erase and Transcode whenever a multibyte character sits near the cut point; the disabled Korean Right(3) test (test_utf8string.cpp:73-80) would fail for exactly this reason. Note `WriteRemaining` (abstractstring.h:355-365) already passes units correctly - the fix aligns the two helpers: pass remaining units to Decode and count characters separately. Re-enable the disabled test. Child plan: `./FixUnitCountConfusion/plan.md`.

## Fix the conversion surface

A8/A9/A10/A11/A12 - compile breaks and blocked use cases on the conversion machinery:

- A8: `operator std::basic_string<remove_cv<CharT>>()` is ill-formed for CharT=char8_t (abstractstring.h:109-112) - declares `std::u8string` but returns `std::string`; every UTF8String implicit conversion to std::u8string fails (C2440).
- A9: same defect in `LocalString` (localstring.h:131-134), and the derived operator hides the base operator of the same signature, so ISOLatin1String etc. have no working implicit conversion at all (C2440).
- A10: `Transcode` is not const (abstractstring.h:133-147) - `const UTF8String s; s.Transcode<UTF16String>()` fails with C2662; the method constructs a throwaway Target temp purely to fetch the target codec.
- A11: the `std_string_char_for` wchar_t partial specializations (abstractstring.h:29-39) are dead code - `enable_if<cond,T>` is a distinct type from T, so they never match; on Windows `UCS2String::ToStdString()` returns `std::u16string`, not `std::wstring`. Fixing the specializations also requires aligning the hardcoded `ToStdString` overrides in SimpleString (simplestring.h:112-115) and UTF16String (utf16string.h:153-156), which bypass the mapping and would fail to compile (B43).
- A12: `UTF16String` has no wchar_t constructors (C2665) - `WindowsString` (strings.h:43) cannot be built from wide literals on Windows; CodeStringW/std::wstring interop is missing. Child plan: `./FixConversionSurface/plan.md`.

## Fix the move and length defects

A5/A6/A7/A14 - ownership and length mutations that corrupt state silently:

- A5: `EncodedBuffer` move constructor loses the encoding (encodedbuffer.h:71-74) - `SetEncoding(src.GetEncoding())` runs after `base(std::move(src))` has nulled `src.m_p`, so it reads Mib::C; ISOLatin1 (4) becomes 0 after move.
- A6: `EncodedBuffer` move assignment silently falls back to copy (encodedbuffer.h:81-86) - inside the function `src` is a named rvalue (an lvalue), so `base::operator=(src)` binds the copy overload; the source is not emptied and both buffers share the data (RefCount 2); the encoding survives only by accident.
- A7: `MutableBuffer::data()` silently changes Length (mutablebuffer.h:302-313 -> PrepareToModify -> EnsureNullTermined, mutablebuffer.h:707-713) - appends a NUL into the content and increments Len; a buffer of "abc" reports len=3 before `data()` and len=4 after; `ToStdString()` returns 4 chars.
- A14: `Fill` leaves the cached length stale and miscounts (abstractstring.h:367-396) - mutates via `GetModifiableBufferObject()` but never calls `UpdateLength()`, so `Length()`/`size()` (m_cachedLength) disagree with the buffer; `Fill(CharT)` writes raw storage units (invalid UTF-8 for non-ASCII, counts units not characters) while `Fill(CodePoint)` encodes properly - two overloads with different counting semantics. Child plan: `./FixMoveAndLengthDefects/plan.md`.

## Fix the codec value defects

A3/A4/A15 - wrong values returned by codecs:

- A3: UTF-16 lone high surrogate returns a meaningless code point (utf16.cpp:81, `cp = (c - 0xD800) << 10`) - U+D83D alone decodes to U+F400; it should pass the surrogate through (Windows tolerance) or emit U+FFFD. The test `utf16DecodeUnpairedHighSurrogateIsTolerated` (test_utf16codepage.cpp:150-160) only asserts "not FFFD", enshrining the garbage with a weak assertion.
- A4: ISO code pages underflow `available` when called with 0 - isolatin1.cpp:561, isolatin2.cpp:563, iso8859-3.cpp:548, iso8859-4.cpp:562 all use `if (chars != nullptr && available-- > 0)`; the post-decrement corrupts the caller's value to SIZE_MAX even when the guard rejects the call (Decode(avail=0) returns avail = 18446744073709551615 and code point U+00FF). The UTF-8/16/32/C/ASCII codecs guard correctly; the default "no data" code point is 255 in C/ASCII/ISO but U+FFFD in UTF codecs.
- A15: `CCodePage`/`ASCIICodePage::Decode` sign-extends on Linux (ascii.cpp:32, c.cpp:31) - `static_cast<uint32_t>(*chars++)` where char is signed on Linux turns bytes >= 0x80 into huge code points (e.g. 0xFFFFFF80); works on Windows only because char is unsigned there. Must cast through unsigned char. Child plan: `./FixCodecValueDefects/plan.md`.

## Fix the Trim implementation

A13 + B51 - make Trim work across iterator kinds and Unicode whitespace:

- A13: `Trim`/`TrimRight` cannot compile for smart-iterator strings (abstractstring.h:225, `end.getPtr() - start.getPtr()`) - for Iterator-based strings `getPtr()` returns the underlying raw iterator (iterator.h:194), not a pointer (rawiterators.h:69), so the subtraction is ambiguous (UTF8String::Trim() -> C2593). The pointer-based logic in `WriteUpTo` (abstractstring.h:343-353) assumes raw pointers throughout and is incompatible with the Iterator abstraction.
- B51: `WhileBlank` (abstractstring.h:66-75), driven by the `OffsetIterator` predicate overload (:324-332), builds `std::locale("")` per call (:327, environment-dependent); `std::isblank` classifies only space/tab, so Unicode whitespace (U+00A0, U+2000-200A, U+3000, U+2028/2029) is never trimmed; and `std::isblank` for char8_t/char16_t/char32_t is not guaranteed by the standard (ctype is specified only for char/wchar_t) - it compiles on MSVC 19.50 (verified for char16_t) but is a portability risk. The only Trim tests are in test_localstring.cpp:77-109 (raw-iterator family); no smart-iterator string instantiates Trim, which is why the C2593 shipped unnoticed. Child plan: `./FixTrimImplementation/plan.md`.

## Add the missing string API

Section C - the API surface an excellent string library should provide, with a test per capability:

- Comparison: only `operator==` between same-type strings (abstractstring.h:114-117); no `operator!=`, no relational operators, no cross-encoding comparison, no comparison against `const CharT*`/std strings, no `std::hash` specialization (strings cannot key unordered containers).
- Mutation: beyond Fill/Reset/SetEncoding there is no Append, Insert, in-place Erase, Replace, Resize, Reserve/Capacity, swap, `operator+=`, or assignment from `const CharT*`/std strings; MutableBuffer has Insert/Remove/Append/Set but the string classes do not expose them.
- Search/inspection: no Find/Index/rfind/Contains/StartsWith/EndsWith/Count/Split/Join/line iteration/tokenization.
- Case and Unicode: no ToUpper/ToLower (locale-aware), no normalization (NFC/NFD), no code-point property queries on strings - the `unicode/` headers (scripts, general category, combining class) exist but the string layer uses none of them.
- Numeric conversion: none (to/from integer/float).
- Interop: no constructors from std::string/std::u16string/std::u32string; no wchar_t constructors or std::wstring interop (rides the conversion-surface item); no `c_str()`/`data()` on the string classes (only `view()`); explicit ToUtf8/FromUtf8 exist only for UTF-8 (utf8.cpp:228-285) - no symmetric helpers for UTF-16/UTF-32/code pages.
- Conversion ergonomics: Transcode is the only cross-encoding path, is non-const, constructs a throwaway target, and has no error/replacement policy control (codecs always substitute U+FFFD with no strict mode or hook).
- Registry: no lookup by name/alias/MIME (aliases are stored but unused); no way to register a custom code page safely.

## Handoff

The root tree is terminal - all seven items are Refined. The six fix items are fully atomic and execution-ready; the work itself is run from these plans with `/implement` or `/to-tickets`.

**Refinement pass landed (16 Dec 2026)**: the seventh item's seven child plans (`./AddMissingStringAPI/*/plan.md`) had been refined only at the capability-surface level; a second refinement pass has now been performed in a dedicated session. Every child item is one concrete action over named artifacts, enumerates its units and states a stop condition, and every open shape is settled (Split container `std::vector<ImplT>`; numeric formatting as free `qor::` helpers in a new `numeric.h`; conversion policy as a `ConversionPolicy` parameter; registry safety as a mutex; registry tests in a new `test_codepageregistry.cpp`; `c_str()`/`data()` NUL-terminated via mutablebuffer.h; UTF-16-only std helpers). The decisions and their evidence are recorded in `./AddMissingStringAPI/plan.md` (## Decisions, "Refinement pass LANDED"). The AddMissingStringAPI children are now execution-ready; the tree is terminal.

Deepest complete plan per item (pick one and run `/implement` or `/to-tickets` against it):

- Fix the Insert(0) crash -> `./FixInsert0Crash/plan.md` (atomic: fix the shift loop, regression tests, QORTest gate)
- Fix the unit-count confusion -> `./FixUnitCountConfusion/plan.md`
- Fix the conversion surface -> `./FixConversionSurface/plan.md`
- Fix the move and length defects -> `./FixMoveAndLengthDefects/plan.md`
- Fix the codec value defects -> `./FixCodecValueDefects/plan.md`
- Fix the Trim implementation -> `./FixTrimImplementation/plan.md`
- Add the missing string API -> `./AddMissingStringAPI/plan.md`, refined into seven capability groups each with atomic edit/test/gate items: Comparison, Mutation, Search and inspection, Case and Unicode, Numeric conversion, Interop and conversion, Registry lookup.

Order matters: item 7 rides the six fix items (section E priority order), so implement the fixes first - its mutation/search groups need A2, and its interop group needs A7/A10/A11/A12.