---
Type: Plan
Title: "Mutation"
Parent: "../plan.md"
Level: 2
Cursor: 5
Items:
  - Title: Add the in-place content mutation methods to abstractstring.h
    Status: Atomic
    Content:
  - Title: Add the capacity, swap and assignment methods to abstractstring.h
    Status: Atomic
    Content:
  - Title: Update the abstractstring doc mirror
    Status: Atomic
    Content:
  - Title: Add mutation tests
    Status: Atomic
    Content:
  - Title: Run the QORTest gate
    Status: Atomic
    Content:
---

## Goal

Expose in-place mutation on the string classes - Append, Insert, in-place Erase, Replace, Resize, Reserve/Capacity, swap, `operator+=`, and assignment from `const CharT*` - which review Section C reports the string layer does not provide even though MutableBuffer already has the primitives. Assignment from std strings rides the Interop and conversion group's constructors, not this item.

## Context

Inherited from AddMissingStringAPI (Level 1), which inherits the root plan (15 Dec 2026):

- Root goal: fix the qor_text review defects in the section E priority order, then add the missing string API surface (section C). This is the last item, so it assumes the sibling fixes have landed.
- Locked decisions: verification is D3 (compiler as judge), D8 (no ctest), D78 (cmakebuild only), D17 (x64 only). The gate is `QORTest`; the string tests are already wired (test/CMakeLists.txt:76-79) - no CMake change for these tests.
- Sibling capability groups: Comparison; Search and inspection; Case and Unicode; Numeric conversion; Interop and conversion; Registry lookup.
- Dependencies: in-place mutation writes through `GetModifiableBufferObject()` (the hook `Fill` already uses, abstractstring.h:302-305) and delegates to MutableBuffer's `Insert`/`Remove`/`Append`/`Set` (mutablebuffer.h:344, :406-419, :422, :462). It relies on the sibling "Fix the Insert(0) crash" (A1) for `Insert(0)`, the sibling "Fix the move and length defects" (A7 `data()` length mutation, A14 stale Fill length) for the buffer not corrupting Length, and the sibling "Fix the unit-count confusion" (A2) so character-count mutation decodes correctly.

Evidence (docs/text_review.md section C, re-read 15 Dec 2026; code re-read 16 Dec 2026):

- "Mutation: beyond Fill/Reset/SetEncoding there is no Append, Insert, in-place Erase, Replace, Resize, Reserve/Capacity, swap, operator+=, or assignment from const CharT*/std strings. MutableBuffer has Insert/Remove/Append/Set but the string classes do not expose them."
- MutableBuffer primitives confirmed present: `Set` (mutablebuffer.h:344), `Append` (:406-419), `Insert` (:422), `Remove` (:462), `Write` (:385), `Reset` (:280), `Length` (:252), `Capacity` (:273), `Reserve` (:293-299).
- `AbstractString::operator+` (abstractstring.h:119-130) already concatenates into a fresh buffer via the codec round-trip; `operator+=` and the in-place methods build on the same decode/encode path.
- **Every modifiable string type already overrides `GetModifiableBufferObject()`**: UTF8String (utf8string.h:253-256), SimpleString (simplestring.h:174-177), LocalString (localstring.h:198-201), UTF16String (utf16string.h:244-247). CodeString does not - it is immutable (ConstBuffer), the base returns nullptr (abstractstring.h:302-305), and `Fill` already ignores that case. So mutation is written entirely in abstractstring.h; **no derived-header edits are needed**.
- `UpdateLength()` is a protected virtual (abstractstring.h:309), overridden by UTF8String (utf8string.h:227-236) and UTF16String (utf16string.h:218-227) to recount `m_cachedLength`; SimpleString/LocalString/CodeString keep the base no-op (their `Length()` is the live buffer unit count). The base mutation methods call `UpdateLength()` after writing the buffer, so the cached length stays correct for the UTF-8/UTF-16 families and is a no-op elsewhere.

Build, run and test facts (so no research is needed at the gate):

- **Build**: `cmake -S . -B cmakebuild -DCMAKE_BUILD_TYPE=Debug`, then `cmake --build cmakebuild --target QORTest --config Debug`. Re-run the configure step after any CMakeLists.txt change (D78); this plan changes no CMakeLists.txt. `cmakebuild` is the only CMake tree; `build/` holds IDE project files and is never configured or built.
- **Run**: from the exe's own output directory - `cmakebuild\test\Debug\QORTest.exe`. Green = `[OK](n/n)` in the output **and** shell exit code 0 (D8: no ctest, no `add_test`).
- **The gate is the whole suite**: `QORTest` is one executable over the entire test tree (test/CMakeLists.txt:5-81). A failure in any other area fails this gate - read the failing case name before assuming your edit caused it.
- **Constructing a test case**: a case is `qor_pp_test_case(name) { ... }` from `src/qor/tdd/tdd.h`; the macro auto-registers through `AutoReg` (src/qor/tdd/test/testmacros.h:7-10), so there is no registration list to edit. Case names are camelCase; every assertion chains a proposition (`qor_pp_assert_that(expr).isEqualTo(...)`); assert on observable API state, not internals.
- **No new test file is needed here**: `test/text/test_utf8string.cpp` (:78) and `test/text/test_localstring.cpp` (:73) are already wired, so this item edits existing files and needs no CMake change.

## Decisions

- **Mutation basis**: mutation methods count characters (code points), consistent with `Left`/`Right`/`Mid`/`Erase` and the abstractstring.md contract ("slicing operations count characters"). They decode one code point per step using the corrected unit-count convention from the sibling A2 fix, and call `UpdateLength()` after writing the buffer so the cached length stays correct.
- **In-place vs returning**: the new `Append`/`Insert`/`Erase`/`Replace`/`Resize` mutate through `GetModifiableBufferObject()` and return `ImplT&` (or void), unlike the existing `Erase(from,count)` which returns a new `ImplT` (abstractstring.h:200-216). The existing returning `Erase` is left unchanged; the in-place form is a new method name (e.g. `EraseInPlace`) to avoid ambiguity.
- **No derived-header edits**: every modifiable string type already overrides `GetModifiableBufferObject()`; CodeString has none and ignores in-place mutation through the base's nullptr case, matching `Fill`. All mutation lives in abstractstring.h.
- **std-string assignment rides Interop**: assignment from `std::string`/`std::u16string`/`std::u32string` is owned by the Interop and conversion group's constructors, not this item - avoids a hidden sibling-order dependency. This item keeps assignment from `const CharT*` self-contained (decode-and-append).
- **Reserve/Capacity**: expose the buffer's `Capacity()` (mutablebuffer.h:273) and a `Reserve` that grows capacity without changing length (mutablebuffer.h:293-299).
- **swap**: swap the underlying buffers (and cached length) between two strings of the same type.
- **Out of scope**: changing `Fill`'s existing semantics (sibling "Fix the move and length defects" A14); the `data()` length mutation (sibling A7) - this item does not add a mutating `data()`/`c_str()` (that is the Interop group's non-mutating accessor); assignment from std strings (Interop group).

## Add the in-place content mutation methods to abstractstring.h

Edit abstractstring.h only, in one coherent change, adding these enumerated members: in-place `Append(const ImplT&)`; `Insert(size_t charIndex, const ImplT&)`; in-place `EraseInPlace(size_t charIndex, size_t charCount)` (distinct from the returning `Erase`); `Replace(size_t charIndex, size_t charCount, const ImplT&)`; `Resize(size_t charCount)`; and `operator+=(const ImplT&)`. All count characters, write through `GetModifiableBufferObject()` -> MutableBuffer primitives, and call `UpdateLength()` after the write. Strings with no modifiable buffer (the nullptr case, abstractstring.h:302-305) ignore them, matching `Fill`. Six units of one kind over one named artifact - within the leaf budget. Stop condition: `QORTest` builds via cmakebuild (D78) - the methods instantiate for UTF8String and a raw-iterator string (LocalString).

## Add the capacity, swap and assignment methods to abstractstring.h

Edit abstractstring.h only, in one coherent change, adding these enumerated members: `Reserve(size_t unitCount)` (grows capacity, length unchanged); `Capacity()` (exposes the buffer's unit capacity); `swap(ImplT& other)` (exchanges buffers and cached length); and assignment from `const CharT*` (decode-and-append, self-contained - std-string assignment rides Interop). Four units of one kind over one named artifact - within the leaf budget. Stop condition: `QORTest` builds via cmakebuild (D78).

## Update the abstractstring doc mirror

Edit `docs/src/qor/essentials/text/abstractstring.md` to record the new mutation surface: in-place methods count characters and write through the modifiable-buffer hook, then refresh the cached length; strings without a modifiable buffer ignore them (as `Fill` already does); the in-place `EraseInPlace` is distinct from the returning `Erase`; `Reserve`/`Capacity`/`swap` semantics; assignment from `const CharT*` (std-string assignment is the Interop group's). Stop condition: re-read of the mirror reflects the additions.

## Add mutation tests

Add test cases to `test/text/test_utf8string.cpp` (test/CMakeLists.txt:78) and `test/text/test_localstring.cpp` (:73) - both wired, covering the smart- and raw-iterator families: `Append`/`operator+=` extend and keep Length correct; `Insert(0)` prepends (the A1 case, now fixed); in-place `EraseInPlace`/`Replace` at mid-index and at the edges; `Resize` grows/shrinks; `Reserve`/`Capacity`; `swap` exchanges content; assignment from `const CharT*`. Multibyte content is included so the character-count convention is exercised. Stop condition: `QORTest` builds with the new fixtures listed.

## Run the QORTest gate

Build `QORTest` via cmakebuild (D78) and run the executable (D8: no ctest). Stop condition: exit 0 with the mutation fixtures included.

## Resume

`Cursor: 5` - all five atomic items are executed. The mutation surface (Append, operator+=, Insert, EraseInPlace, Replace, Resize, Reserve, Capacity, swap, const CharT* assignment) landed in `abstractstring.h` only, with a private `UnitIndexOf` decode walk mapping character indices to unit indices; the doc mirror was updated; eleven fixtures landed across `test/text/test_utf8string.cpp` and `test/text/test_localstring.cpp`; the gate ran green at `[OK](785/785)`, exit 0. The decision graduated to `docs/agent/decisions/D171.md`, which records the swap access constraint (the derived classes re-declare the buffer hooks protected, so swap routes both sides through a base-class reference) and the Resize NUL-padding semantics.