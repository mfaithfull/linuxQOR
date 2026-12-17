---
Type: Plan
Title: "Fix the Insert(0) crash"
Parent: "../plan.md"
Level: 1
Cursor: 3
Items:
  - Title: Fix the Insert shift loop
    Status: Atomic
    Content:
  - Title: Add Insert regression tests
    Status: Atomic
    Content:
  - Title: Run the QORTest gate
    Status: Atomic
    Content:
---

## Goal

`MutableBuffer::Insert(0, src)` prepends without corrupting memory (review A1): the shift loop in mutablebuffer.h:440-445 no longer underflows `counter` past 0.

## Resume

EXECUTED 16 Dec 2026. `Cursor: 3` equals the item count - all three Atomic items closed: the
shift loop is rewritten in `src/qor/essentials/text/buffers/mutablebuffer.h` (mutablebuffer.h:440-448),
seven Insert regression fixtures are in `test/text/test_mutablebuffer.cpp` (test_mutablebuffer.cpp:920-986),
and the gate ran green - `QORTest` built via cmakebuild and `QORTest.exe` printed `[OK](731/731)`
with exit code 0, all seven fixtures executed. The fix-shape decision graduated to
`docs/agent/decisions/D164.md`, which records one correction to the snippet below: the signed loop
starts at `oldSize - 1`, not `oldSize`. Nothing left in this plan; the parent advances to its next
item, "Fix the unit-count confusion" (`../FixUnitCountConfusion/plan.md`).

## Context

Inherited from the parent plan (15 Dec 2026):

- Parent goal: fix the qor_text review defects (docs/text_review.md sections A-D) in the section E priority order; this is the first item - memory corruption in a shipped buffer API, ranked first because it crashes on a legal call.
- Locked decisions: verification is D3 (compiler as judge), D8 (no ctest), D78 (cmakebuild only), D17 (x64 only); the gate is `QORTest`, which already builds `test/text/test_mutablebuffer.cpp` (test/CMakeLists.txt:72). No D-entry exists for this effort yet; the fix-shape decision below is recorded here and graduates to `docs/agent/DECISIONS.md` when the item executes.
- Sibling root items: Fix the unit-count confusion; Fix the conversion surface; Fix the move and length defects; Fix the codec value defects; Fix the Trim implementation; Add the missing string API.

Evidence (docs/text_review.md A1, runtime probe RT1, re-read 15 Dec 2026):

- `Insert` (mutablebuffer.h:422-460): guard `index < Length()`, `srcLen = src.Length()`, `oldSize = InternalLen()` (both the header `Len`, mutablebuffer.h:252-255 and :582-585 - consistent), CoW/`Reallocate` at :435-438, then the shift loop at :440-445: `size_t counter = oldSize; while (counter >= index) { m_p[counter + srcLen] = m_p[counter]; --counter; }`. With `index == 0` the condition `counter >= 0` is always true for `size_t`; `counter` wraps to SIZE_MAX and writes `m_p[SIZE_MAX + srcLen]` out of bounds. Probe: `Insert(0, "X")` into a 3-unit buffer crashed with 0xC0000005.
- `Insert(0)` into an empty buffer takes the Append path (guard `0 < Length()` false) - already correct; pin it in tests rather than change it.
- `index >= Length()` falls through to `Append` (:455-458) - existing semantics, out of scope; pin in tests.
- Test conventions: `qor_pp_test_case` / `qor_pp_assert_that(...).isEqualTo(...)` from `src/qor/tdd/tdd.h`; runner `qor::test::Factory::Instance().main` (test/test_main.cpp:11).
- Doc mirror `docs/src/qor/essentials/text/buffers/mutablebuffer.md` exists (mutablebuffer.h:3 `// doc:` line). The fix changes no published contract - prepending at index 0 is what Insert already promises - so the mirror needs no update unless it records the broken behaviour.

Build, run and test facts (so no research is needed at the gate):

- **Build**: `cmake -S . -B cmakebuild -DCMAKE_BUILD_TYPE=Debug`, then `cmake --build cmakebuild --target QORTest --config Debug`. Re-run the configure step after any CMakeLists.txt change (D78). `cmakebuild` is the only CMake tree; `build/` holds IDE project files and is never configured or built.
- **Run**: from the exe's own output directory - `cmakebuild\test\Debug\QORTest.exe`. Green = `[OK](n/n)` in the output **and** shell exit code 0 (D8: no ctest, no `add_test`).
- **The gate is the whole suite**: `QORTest` is one executable over the entire test tree (test/CMakeLists.txt:5-81), not just the text tests. A failure in any other area fails this gate - read the failing case name before assuming your edit caused it.
- **Constructing a test case**: a case is `qor_pp_test_case(name) { ... }` from `src/qor/tdd/tdd.h`; the macro auto-registers through `AutoReg` (src/qor/tdd/test/testmacros.h:7-10), so there is no registration list to edit. Case names are camelCase; every assertion chains a proposition (`qor_pp_assert_that(expr).isEqualTo(...)`); assert on observable API state, not internals. A **new** test file goes under `test/text/`, named `test_<thing>.cpp`, added to the `add_executable(QORTest ...)` list at test/CMakeLists.txt:5-81, then reconfigured. Conventions: `memory-bank/codingConventions.md` (## Tests).
- **No new test file is needed here**: `test/text/test_mutablebuffer.cpp` is already wired (test/CMakeLists.txt:72), so this item edits an existing file and needs no CMake change.

## Decisions

- **Fix shape**: replace the `size_t` shift loop with a signed descending loop so `index == 0` shifts the whole buffer including element 0 to position `srcLen`, and the loop terminates:
  `for (ptrdiff_t counter = static_cast<ptrdiff_t>(oldSize); counter >= static_cast<ptrdiff_t>(index); --counter) { m_p[counter + srcLen] = m_p[counter]; }`
  For `index > 0` the behaviour is identical to today; for `index == 0` it prepends correctly. The guard, the CoW/Reallocate path (:435-438), the insert loop (:447-452), `InternalLen() += srcLen` (:453) and the `index >= Length()` -> Append fallback are unchanged.
- **Scope**: A1 only. The `index >= Length()` append semantics and the `data()` length mutation (A7, sibling item) are out of scope here.

### Correction recorded at execution (16 Dec 2026, D164)

The snippet above starts the signed loop at `oldSize`. That start still writes one unit past the
new content: the first iteration stores to `m_p[oldSize + srcLen]` == `m_p[newSize]`, the slot
after the last inserted unit. For `T = char` with no reallocation slack that slot is the buffer
footer - `Reallocate` sizes the allocation as `(24 + 2 + newSize) | 0x10`, so `newSize = 4` gives
`Alloc = 30` and a 4-unit content region with the footer at byte offset 28, i.e. `m_p[4]`. Writing
it clobbers the footer's `RefCount`, the header and footer disagree, and `~MutableBuffer` reports
`BufferOverrunError` via `IErrorReporting().serious()`, which throws out of the destructor - the
crash moves from the shift loop to teardown. The loop that landed starts at `oldSize - 1`: in
bounds for every index, correct for all of them, and identical content behaviour for `index > 0`.
Full reasoning and evidence: `docs/agent/decisions/D164.md`.

## Fix the Insert shift loop

Edit mutablebuffer.h:440-445 per the fix-shape Decision (signed `ptrdiff_t` descending loop). Stop condition: `QORTest` builds via cmakebuild (D78).

## Add Insert regression tests

Add test cases to `test/text/test_mutablebuffer.cpp` (already wired into QORTest, test/CMakeLists.txt:72 - no CMake change): `Insert(0)` into a 3-unit buffer prepends and preserves contents (the RT1 probe shape, the crashing case); `Insert(0)` with an empty source; insert at mid-index and at `index == Length() - 1`; `Insert(0)` into an empty buffer (Append path); `index >= Length()` appends; insert into a CoW-shared buffer (RefCount > 1 path, mutablebuffer.h:435). Stop condition: `QORTest` builds.

## Run the QORTest gate

Build `QORTest` via cmakebuild (D78) and run the executable (D8: no ctest). Stop condition: exit 0 with the Insert fixtures included.