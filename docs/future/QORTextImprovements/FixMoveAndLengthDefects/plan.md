---
Type: Plan
Title: "Fix the move and length defects"
Parent: "../plan.md"
Level: 1
Cursor: 7
Items:
  - Title: Fix the EncodedBuffer move constructor and move assignment
    Status: Atomic
    Content:
  - Title: Stop data() mutating the length
    Status: Atomic
    Content:
  - Title: Refresh the cached length after Fill
    Status: Atomic
    Content:
  - Title: Add move-semantics tests
    Status: Atomic
    Content:
  - Title: Add length-freshness tests, buffer level
    Status: Atomic
    Content:
  - Title: Add length-freshness tests, UTF-8 string
    Status: Atomic
    Content:
  - Title: Run the QORTest gate
    Status: Atomic
    Content:
---

## Goal

Ownership and length mutations stop corrupting state silently (review A5-A7, A14): `EncodedBuffer` moves actually move and keep the encoding, `data()` hands out a writable pointer without changing `Length`, and `Fill` leaves the cached length correct.

## Resume

EXECUTED 16 Dec 2026. `Cursor: 7` equals the item count - all seven Atomic items closed. The EncodedBuffer
move constructor delegates to a private two-argument form so the encoding is captured before the base
move nulls the source; move assignment grabs the encoding into a local and forces
`base::operator = (std::move(src))`; `PrepareToModify` no longer calls `EnsureNullTermined`, so
`data()` does not change `Length`; and both `FillUpToCount` overloads call `UpdateLength()`. Six fixtures
landed across test_localstring.cpp, test_mutablebuffer.cpp and test_utf8string.cpp. The gate ran green:
`QORTest` built via cmakebuild and `QORTest.exe` printed `[OK](753/753)` with exit code 0. RED was
observed by reverting all four edits and rebuilding (`[FAIL](6/753)`, every new fixture failing, with
the review's exact values: 4 where 3 expected for `data()`, ISOLatin1 read back as `Mib::C` for the
moves, and the stale 11 for both Fill cases). The decisions graduated to
`docs/agent/decisions/D167.md`, which records that `Fill(CharT)` writing storage units and
`Fill(CodePoint)` writing characters is kept distinct rather than unified. All three doc mirrors
(encodedbuffer.md, mutablebuffer.md, abstractstring.md) were updated in the same change. Nothing left
in this plan; the parent advances to item 5, "Fix the codec value defects"
(`../FixCodecValueDefects/plan.md`).

## Context

Inherited from the parent plan (15 Dec 2026):

- Parent goal: fix the qor_text review defects (docs/text_review.md sections A-D) in the section E priority order; this is the fourth item - ownership and length mutations that corrupt state silently.
- Locked decisions: verification is D3 (compiler as judge), D8 (no ctest), D78 (cmakebuild only), D17 (Windows x64 only; the tree also builds on Linux). The gate is `QORTest` (test/CMakeLists.txt:72-73 builds test_mutablebuffer.cpp and test_localstring.cpp; :78 builds test_utf8string.cpp). The fix-shape decisions below graduate to `docs/agent/DECISIONS.md` when the item executes.
- Sibling root items: Fix the Insert(0) crash (Refined); Fix the unit-count confusion (Refined); Fix the conversion surface (Refined); Fix the codec value defects; Fix the Trim implementation; Add the missing string API.

Evidence (docs/text_review.md A5-A7/A14, runtime proofs RT2/RT3, code re-read 15 Dec 2026):

- A5 - `EncodedBuffer` move ctor (encodedbuffer.h:71-74): `SetEncoding(src.GetEncoding())` runs after `base(std::move(src))`; `MutableBuffer`'s move ctor steals the pointer and nulls the source (mutablebuffer.h:152-156, "The move source is left empty"), so `src.GetEncoding()` finds no header and falls back to `Mib::C` (encodedbuffer.h:116-124). Runtime proof: ISOLatin1 (4) becomes 0 after move.
- A6 - `EncodedBuffer` move assignment (encodedbuffer.h:81-86): inside the function `src` is a named rvalue (an lvalue), so `base::operator = (src)` binds the copy overload (mutablebuffer.h:225-234: `Release(); m_p = src.m_p; AddRef();` - CoW share, source intact). The move overload exists (mutablebuffer.h:214-223: `Release(); m_p = src.m_p; src.m_p = nullptr;` - steals, empties) but is not bound. Runtime proof: after `assigned = std::move(eb2)`, `eb2.Length()` is still 5 and both buffers share data (RefCount 2); the encoding survives only by accident (the copy path reads the real encoding).
- A7 - `MutableBuffer::data()` (mutablebuffer.h:302-313) returns `Data(*this)`, whose ctor calls `PrepareToModify()` (:71-75); `PrepareToModify` (:680-687) detaches when shared and then calls `EnsureNullTermined()` (:707-713), which `Append(T(0))`s - incrementing `Len`. Call-chain is fully local: `PrepareToModify` is called only from the `Data` ctor (:73), and `EnsureNullTermined` only from `PrepareToModify` (:686). Runtime proof: "abc" reports len=3 before `data()`, len=4 after (released without Validate), `ToStdString()` returns 4 chars.
- A14 - `FillUpToCount` (abstractstring.h:367-378 CharT, :380-396 CodePoint) mutates via `GetModifiableBufferObject()` but never calls `UpdateLength()`, so `Length()`/`size()` (which return `m_cachedLength`, utf8string.h:105-108) disagree with the buffer. `UpdateLength()` is a protected virtual (abstractstring.h:309) overridden by UTF8String (utf8string.h:227-233) and UTF16String (utf16string.h:218-224) to recount characters; SimpleString/LocalString/CodeString keep the base no-op (their `Length()` is the live buffer unit count). `Fill` has no in-tree callers (grep over src found none).
- Doc mirrors exist for every edited header: encodedbuffer.h:3, mutablebuffer.h:3, abstractstring.h:3 -> docs/src/qor/essentials/text/buffers/... and docs/src/qor/essentials/text/abstractstring.md.

## Decisions

- **A5 fix shape**: a private delegating constructor `EncodedBuffer(EncodedBuffer&& src, Mib encoding)` runs `base(std::move(src))` then `SetEncoding(encoding)`; the public move ctor delegates as `EncodedBuffer(std::move(src), src.GetEncoding())` - the arguments are evaluated in the delegating constructor's context, before the delegated constructor's base initializer runs, so `src.GetEncoding()` reads the real encoding while the source is still intact. (A member cannot capture the encoding before the base initializer - bases are always initialized first.)
- **A6 fix shape**: grab `Mib encoding = src.GetEncoding();` into a local first, then `base::operator = (std::move(src));` - `std::move` forces the move overload (mutablebuffer.h:214-223), which steals and empties the source; then `SetEncoding(encoding)`. Self-move is handled by the base's `this != &src` guard. The copy assignment (:88-93) is unchanged - `src` stays intact there, so its `SetEncoding(src.GetEncoding())` already reads the real encoding.
- **A7 fix shape**: remove the `EnsureNullTermined()` call from `PrepareToModify` (mutablebuffer.h:686) and drop the "null terminated" clause from its comment (:678-679), leaving CoW detach only. Because the call chain is local to `data()`, this changes nothing else; `EnsureNullTermined` stays in place as an uncalled helper. The NUL side effect was the defect - if null termination is ever wanted it must be explicit and uncounted, never a silent `Length` change.
- **A14 fix shape**: call `UpdateLength()` at the end of both `FillUpToCount` overloads (after the write loops). It is a protected member of the same class, virtual-dispatching to the UTF-8/UTF-16 overrides; a no-op where the cached length does not exist. This fixes the stale `m_cachedLength`.
- **A14 counting semantics - keep and document**: `Fill(CharT c, count)` writes `count` storage units (the only sane meaning for a raw unit; ASCII fills behave as expected), `Fill(CodePoint cp, count)` writes `count` encoded characters. Unifying (routing `Fill(CharT)` through the codec as a code point) is a published-behaviour change with no in-tree caller to justify it - deferred to the API item (item 7) if wanted. Record the distinction in abstractstring.md.
- **Doc mirrors**: read encodedbuffer.md, mutablebuffer.md and abstractstring.md before editing; update them in the same change if they record the contract - move now truly moves and keeps the encoding, `data()` no longer null-terminates, `Fill` refreshes the length.
- **Out of scope**: the copyable-buffer-reference double-release hazard (B58 - `Data`/`View` hold references); the copy assignment's `SetEncoding` writing the shared header (redundant, same value, latent - not flagged); O(n^2) growth and the `scRounding` no-op (performance, other items).
- **Atomicity note on "Fix the EncodedBuffer move constructor and move assignment"**: this item edits two functions in encodedbuffer.h (the move ctor and the move assignment). They stay as one item because both are the same fix pattern - capture the encoding before the base move runs, restore it after - and splitting would cost an item for no independent stop condition. One file, one landing.
- **Atomicity note on "Refresh the cached length after Fill"**: this item edits two `FillUpToCount` overloads in abstractstring.h and records the counting-semantics distinction in abstractstring.md. The doc mirror lands in the same change (codingConventions.md: a recorded contract is updated with the code that changes it), so it is not a separate item. One file plus its mirror, one landing.

Build, run and test facts (so no research is needed at the gate):

- **Build**: `cmake -S . -B cmakebuild -DCMAKE_BUILD_TYPE=Debug`, then `cmake --build cmakebuild --target QORTest --config Debug`. Re-run the configure step after any CMakeLists.txt change (D78); this plan changes no CMakeLists.txt. `cmakebuild` is the only CMake tree; `build/` holds IDE project files and is never configured or built.
- **Run**: from the exe's own output directory - `cmakebuild\test\Debug\QORTest.exe`. Green = `[OK](n/n)` in the output **and** shell exit code 0 (D8: no ctest, no `add_test`).
- **The gate is the whole suite**: `QORTest` is one executable over the entire test tree (test/CMakeLists.txt:5-81), not just the text tests. A failure in any other area fails this gate - read the failing case name before assuming your edit caused it.
- **Constructing a test case**: a case is `qor_pp_test_case(name) { ... }` from `src/qor/tdd/tdd.h`; the macro auto-registers through `AutoReg` (src/qor/tdd/test/testmacros.h:7-10), so there is no registration list to edit. Case names are camelCase; every assertion chains a proposition (`qor_pp_assert_that(expr).isEqualTo(...)`); assert on observable API state, not internals. A **new** test file goes under `test/text/`, named `test_<thing>.cpp`, added to the `add_executable(QORTest ...)` list at test/CMakeLists.txt:5-81, then reconfigured. Conventions: `memory-bank/codingConventions.md` (## Tests).
- **No new test file is needed here**: `test/text/test_localstring.cpp` (:72), `test/text/test_mutablebuffer.cpp` (:73) and `test/text/test_utf8string.cpp` (:78) are already wired, so both test items edit existing files and need no CMake change.
- **Move-semantics fixtures**: construct an `EncodedBuffer`/`LocalString` with a non-default encoding (ISOLatin1 = Mib 4), move it, then assert the destination keeps that encoding and the source is empty (`Length()` 0) - the RT3 shape. Length-freshness fixtures assert `Length()`/`size()` agree with the buffer after `data()` and after `Fill` - the RT2 shape.

## Fix the EncodedBuffer move constructor and move assignment

Edit encodedbuffer.h per the A5/A6 fix-shape Decisions: private delegating move ctor capturing the encoding, and move assignment grabbing the encoding into a local then forcing `base::operator = (std::move(src))`. Update the encodedbuffer doc mirror if it records the contract. Stop condition: `QORTest` builds via cmakebuild (D78).

## Stop data() mutating the length

Edit mutablebuffer.h: remove the `EnsureNullTermined()` call from `PrepareToModify` (:686) and update its comment (:678-679); leave the `EnsureNullTermined` helper in place. Update the mutablebuffer doc mirror if it records `data()`'s behaviour. Stop condition: `QORTest` builds.

## Refresh the cached length after Fill

Edit abstractstring.h: add `UpdateLength();` at the end of both `FillUpToCount` overloads (:367-378 and :380-396) per the A14 fix-shape Decision; record the counting-semantics distinction in abstractstring.md. Stop condition: `QORTest` builds.

## Add move-semantics tests

Add test cases to test/text/test_localstring.cpp (already wired into QORTest): a `LocalString` move constructor preserves the encoding (the RT3 case - ISOLatin1 stays ISOLatin1, not Mib::C), and an `EncodedBuffer` move assignment empties the source (`Length()` 0, not the old RefCount-2 share) and preserves the encoding. Stop condition: `QORTest` builds.

## Add length-freshness tests, buffer level

Add test cases to test/text/test_mutablebuffer.cpp (already wired into QORTest, test/CMakeLists.txt:73): the RT2 case - "abc" stays Length 3 across `data()` released without Validate, and `ToStdString()` returns 3 chars. Stop condition: `QORTest` builds.

## Add length-freshness tests, UTF-8 string

Add test cases to test/text/test_utf8string.cpp (already wired into QORTest, test/CMakeLists.txt:78): `Fill('x', 5)` leaves `Length()` 5, not the stale pre-Fill count (A14, storage-unit meaning); a `Fill(CodePoint)` case leaves `Length()` equal to the character count (the code-point meaning). Stop condition: `QORTest` builds.

## Run the QORTest gate

Build `QORTest` via cmakebuild (D78) and run the executable (D8: no ctest). Stop condition: exit 0 with the move-semantics and length-freshness fixtures included.