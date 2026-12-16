---
Type: Plan
Title: "Add the missing string API"
Parent: "../plan.md"
Level: 1
Cursor: 0
Items:
  - Title: Comparison
    Status: Refined
    Content: ./Comparison/plan.md
  - Title: Mutation
    Status: Refined
    Content: ./Mutation/plan.md
  - Title: Search and inspection
    Status: Refined
    Content: ./SearchAndInspection/plan.md
  - Title: Case and Unicode
    Status: Refined
    Content: ./CaseAndUnicode/plan.md
  - Title: Numeric conversion
    Status: Refined
    Content: ./NumericConversion/plan.md
  - Title: Interop and conversion
    Status: Refined
    Content: ./InteropAndConversion/plan.md
  - Title: Registry lookup
    Status: Refined
    Content: ./RegistryLookup/plan.md
---

## Goal

Add the string API surface an excellent string library should provide - review Section C's comparison, mutation, search/inspection, case/Unicode, numeric conversion, std interop, conversion ergonomics and registry gaps - each refined into its own child plan with a test per capability.

## Context

Inherited from the parent plan (15 Dec 2026):

- Parent goal: fix the qor_text review defects (docs/text_review.md sections A-D) in the section E priority order, then add the missing string API surface (section C). This is the seventh and last item, so it executes after the six fix items have landed.
- Locked decisions: verification is D3 (compiler as judge), D8 (no ctest), D78 (cmakebuild only), D17 (Windows x64 only). The gate is `QORTest` (test/CMakeLists.txt:71-81 wires the text tests). No D-entry exists for this effort yet; the shape decisions are recorded in the child plans and graduate to `docs/agent/DECISIONS.md` when each item executes.
- Sibling root items (all Refined): Fix the Insert(0) crash; Fix the unit-count confusion; Fix the conversion surface; Fix the move and length defects; Fix the codec value defects; Fix the Trim implementation.
- Dependency on the sibling fixes: several capability groups ride them and assume they have landed - mutation and search rely on A2 (unit-count confusion) for correct character counting; interop relies on A7 (data() must not mutate Length), A10 (const Transcode) and A11/A12 (wchar_t interop); cross-encoding comparison relies on A2.

Evidence (docs/text_review.md section C, re-read 15 Dec 2026): comparison (only same-type `operator==`, no `!=`/relational/cross-encoding/pointer-std comparison, no `std::hash`); mutation (no Append/Insert/in-place Erase/Replace/Resize/Reserve/swap/`operator+=`/std assignment though MutableBuffer has the primitives); search/inspection (no Find/Index/rfind/Contains/StartsWith/EndsWith/Count/Split/Join/line iteration/tokenization); case and Unicode (no ToUpper/ToLower, no normalization, no code-point property queries though the `unicode/` headers exist); numeric conversion (none); interop (no std-string constructors, no wchar_t interop, no `c_str()`/`data()`, ToUtf8/FromUtf8 only for UTF-8); conversion ergonomics (Transcode non-const, throwaway target, no error/replacement policy); registry (no name/alias/MIME lookup, aliases stored but unused, no safe custom registration).

## Decisions

- **Cut**: Section C lists eight capability groups; the rule of seven forces a re-cut. "Conversion ergonomics" folds into "Interop and conversion" (both are cross-encoding/cross-type paths), giving the seven items below. Each item owns a child plan; the shape decisions land as D-entries when each executes.
- **Verification**: every child plan ends with a `QORTest` gate run (build via cmakebuild per D78, run to exit 0 per D8, compiler as judge per D3, x64 per D17); every capability lands a test, because the current suite is ASCII-centric and would not catch regressions here.
- **Scope discipline**: each child records its own out-of-scope list. The two deferrals are data gaps, stated explicitly rather than left silent: Unicode case mapping and NFC/NFD normalization have no in-tree data source (`unicode/` provides general category, script, combining class and Hangul pair compose/decompose, but no case tables and no canonical decomposition/composition tables), so ToUpper/ToLower is ASCII-only and full normalization is deferred.
- **Refinement pass LANDED (16 Dec 2026, dedicated session)**. The second refinement pass the review owed has been performed: every child's items are now one concrete action over named artifacts (the atomicity gate), each item enumerates its units and states a stop condition, and every open shape is settled. The decisions asked of the user and answered:
  - SearchAndInspection - `Split`/line iteration return `std::vector<ImplT>` (same-type qor strings; `Join` is the inverse); the repo's container idiom is `std::vector` (codepage.h:40).
  - NumericConversion - parsing stays a member (`ToInteger`/`ToDouble`); formatting is free `qor::` helpers in a new header-only `src/qor/essentials/text/numeric.h` (templated on the string type, `std::to_chars` internally), no CMake change.
  - InteropAndConversion - the conversion policy is a **parameter** (`ConversionPolicy::Substitute` default = U+FFFD, `Strict` surfaces invalid input), not a hook.
  - RegistryLookup - safe registration is a **mutex** guarding the map and indexes (addresses B52), not a documented constraint.
  - RegistryLookup - tests go in a NEW `test/text/test_codepageregistry.cpp` wired into QORTest (CMakeLists change + reconfigure per D78).
  - InteropAndConversion - `c_str()`/`data()` carry a **NUL-terminated guarantee** via an explicit uncounted trailing NUL. Evidence refinement: `EncodedBuffer : MutableBuffer` (encodedbuffer.h:34), so the guarantee lands in mutablebuffer.h only and EncodedBuffer inherits it; ConstBuffer/CodeString keeps its existing `c_str()` (literal-constructed is NUL-terminated, pointer-constructed is not - recorded caveat). Rides sibling A7 (A7 removed the silent Length-changing append; this adds the explicit uncounted NUL, Length stays correct).
  - InteropAndConversion - the symmetric std helpers are **UTF-16 only** (`ToUtf16`/`FromUtf16` in utf16.h/cpp); UTF-32's std form is already code points (a helper would be identity), and the code-page path is covered by Transcode + the registry lookup.
  Resolved from evidence, not asked:
  - Mutation - no derived-header edits: every modifiable string type already overrides `GetModifiableBufferObject()` (utf8string.h:253, simplestring.h:174, localstring.h:198, utf16string.h:244); CodeString has none and ignores in-place mutation through the base's nullptr case. All mutation lives in abstractstring.h, calling `UpdateLength()` after writes. The method surface is split into two items (content mutation; capacity/swap/assignment) to stay within the leaf budget.
  - Mutation - assignment from std strings is owned by Interop (constructors), not Mutation, avoiding a hidden sibling-order dependency; Mutation keeps `const CharT*` assignment + `operator+=` self-contained.
  - InteropAndConversion item 1 - split into two items: std-interop constructors (utf8string.h, utf16string.h, simplestring.h, localstring.h; CodeString out of scope) and NUL-terminated `c_str()`/`data()` (abstractstring.h + mutablebuffer.h). Interop reaches seven items, at the breadth cap.
  - RegistryLookup - the metadata-access path: code pages carry name/MIME/aliases (utf8.cpp:37) but protected and the registry is type-erased, so indexing needs public `CodePage` accessors + metadata passed to `Register` (codepage.h, codepageregistry.h, codepageregentry.h).
- **Implementor-info gaps the children must record (16 Dec 2026)**. Two facts an implementor needs that no child currently states:
  - **Error handling**: QOR has its own error mechanism (`src/qor/flyers/error/error.h` - severities `fatal`/`serious`/`continuable`/`warning`/`note` and `issue<>`, documented at `docs/src/qor/essentials/reporting/ierrorreporting.md`), but the text library currently throws std exceptions (`std::logic_error` at abstractstring.h:293, `std::out_of_range` at utf8string.h:143 and utf16string.h:134). Each child that adds throwing behaviour must state which mechanism it uses and why, rather than leaving it implicit.
  - **Ownership / `new_ref`**: `new_ref<T>(params...)` (`src/qor/memory/reference/newref.h:18-28`; `docs/smart_references.md`; `memory-bank/codingConventions.md` ## Memory management) is the way to create a counted reference. The code-page registry stores **non-owning** raw pointers - `CodePageRegEntry` wraps the caller's pointer in a `TypedAny` (codepageregentry.h:20), and the call sites pass the address of function-local statics so the pointee outlives the registration (qor_text.cpp:17-35). Any child capability that stores a reference to another object must use `new_ref` and keep the pointee alive, not stash a raw pointer.

## Comparison

Add `operator!=`, the relational operators, cross-encoding comparison, comparison against `const CharT*`/std strings, and a `std::hash` specialization, code-point-based so UTF8String vs UCS2String compares meaningfully; `operator==` stays byte-based here. Child: `./Comparison/plan.md`.

## Mutation

Expose in-place Append/Insert/Erase/Replace/Resize/Reserve/Capacity/swap/`operator+=`/`const CharT*` assignment on the string classes through `GetModifiableBufferObject()` and MutableBuffer's primitives, counting characters and refreshing the cached length. All in abstractstring.h - every modifiable type already overrides the hook, so no derived-header edits. Assignment from std strings rides the Interop group. Child: `./Mutation/plan.md`.

## Search and inspection

Add code-point-indexed Find/Index/rfind/Contains/StartsWith/EndsWith/Count/Split/Join/line iteration/tokenization. `Split` and line iteration return `std::vector<ImplT>`; `Join` is the inverse. Child: `./SearchAndInspection/plan.md`.

## Case and Unicode

Add ASCII-only ToUpper/ToLower and code-point property queries delegating to `qor::unicode` (general category, script, combining class); Unicode case mapping and NFC/NFD are deferred as data gaps. Child: `./CaseAndUnicode/plan.md`.

## Numeric conversion

Add `ToInteger`/`ToDouble` parsing members (ASCII digits, optional sign, throws `std::invalid_argument` on malformed input) and numeric-to-string formatting as free `qor::` helpers in a new header-only `src/qor/essentials/text/numeric.h` (`std::to_chars` internally). Child: `./NumericConversion/plan.md`.

## Interop and conversion

Add std::string/u16string/u32string constructors, non-mutating NUL-terminated `c_str()`/`data()` (the guarantee lands in mutablebuffer.h; EncodedBuffer inherits it), symmetric UTF-16-only `ToUtf16`/`FromUtf16` helpers, and a `ConversionPolicy` parameter (Substitute default = U+FFFD, Strict surfaces invalid input); wchar_t interop and const Transcode ride the sibling conversion-surface fixes. Child: `./InteropAndConversion/plan.md`.

## Registry lookup

Add `GetCodePageByName`/`ByAlias`/`ByMIME` with secondary indexes built at `Register` time (CodePage gains public name/MIME/alias accessors; the registry is type-erased, so metadata is passed to `Register`), and make custom code-page registration safe with a mutex guarding the map and indexes. Tests go in a new `test/text/test_codepageregistry.cpp`. Child: `./RegistryLookup/plan.md`.