---
Type: Plan
Title: "Land the structure helper bases"
Parent: "../plan.md"
Level: 2
Cursor: 6
Items:
  - Title: Add structure folder purposes and context header
    Status: Atomic
    Content:
  - Title: Add ExactSpaceRunBase source pair and CMake entry
    Status: Atomic
    Content:
  - Title: Add BlankLineProbeBase source pair and CMake entry
    Status: Atomic
    Content:
  - Title: Add CommentLineProbeBase source pair and CMake entry
    Status: Atomic
    Content:
  - Title: Add SeparatorLinesPhaseBase source pair and CMake entry
    Status: Atomic
    Content:
  - Title: Run structure helper gate
    Status: Atomic
    Content:
---

# LandStructureHelperBases

Slug: `LandStructureHelperBases` - from "Land the structure helper bases"; `the` is dropped and the remainder is PascalCased to 24 chars.

## Goal

Land the header-only structure context and the helper bases needed by the section-6 structure classes before moving any `foundational` state class into a `structure/` folder.

## Resume

All 6 items landed 23 Nov; plan complete. `states/structure/` with `purpose.md` + `context.h` (`EContext` moved out of `foundational.h`, which now includes `structure/context.h`) and purpose.md in `indent/`, `linebreak/`, `separator/`, `comment/`. Bases: `base/exact_space_run_base.{h,cpp}` (protected `m_n`/`m_done` + `ConsumeExactSpaces(e, label)`, exact-space loop semantics preserved); `structure/linebreak/blank_line_probe_base.{h,cpp}` (static `ConsumeBlankLines` verbatim); `base/comment_line_probe_base.{h,cpp}` (static `CommentLineUnit` verbatim); `structure/separator/separator_lines_phase_base.{h,cpp}` (instance `SeparateLinesPhase(e)` composing the other three bases, phase state in members). All four `.cpp` in `CMakeLists.txt`. Gate green `Covered: 202/202` exit 0.

## Context

Inherited from `docs/future/SplitStatesOneClassPer/SplitStructureStates/plan.md`:

- `foundational.{h,cpp}` contains 19 section-6 structure classes and five shared anonymous-namespace helpers: `ConsumeWhiteRun`, `WsRunLen`, `ConsumeBlankLines`, `CommentLineUnit`, and `SeparateLinesPhase`.
- `ConsumeWhiteRun` and `WsRunLen` are already assigned to `CharRunProbeBase` by `../../LiftSharedStateBases/plan.md`.
- Additional helper bases are required because structure split would otherwise copy shared logic into multiple class files:
  - `ConsumeBlankLines` is used by linebreak classes.
  - `CommentLineUnit` is used by comment and separator classes, so it is cross-folder.
  - `SeparateLinesPhase` is used by separator classes and composes comment, whitespace, and exact-space consume phases.
  - The exact `m_done` / `m_n` + `charclass::s_space` consume loop is repeated by indent, linebreak, and separator classes.
- `EContext` is header-only and must be reachable from `structure/context.h` so non-structure consumers can include it directly when `foundational.h` disappears.
- Verification gate remains:
  - `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug`
  - `cmake --build cmakebuild --target QORTestYAML --config Debug`
  - run `QORTestYAML.exe` from `cmakebuild/test/components/protocols/yaml/Debug`
  - green is `Covered: 202/202` and exit `0`.

## Decisions

1. This plan lands helper infrastructure only; it does not move state classes.
2. New base placement follows the existing rule: cross-folder helpers go under `src/components/protocols/yaml/parser/states/base/`, and folder-local helpers go in the folder that will own their users.
3. The exact-space consume loop is lifted into `ExactSpaceRunBase` under `states/base/`, not copied into indent, linebreak, and separator files.
4. `SeparatorLinesPhaseBase` is separator-local and may depend on `CommentLineProbeBase`, `ExactSpaceRunBase`, and `CharRunProbeBase`.
5. The `foundational` anonymous-namespace helpers are removed by the later folder move items, not by this plan, except where a base is created to replace them.
6. All items are Atomic; the plan is terminal.

## Add structure folder purposes and context header

Create:

- `src/components/protocols/yaml/parser/states/structure/purpose.md`
- `src/components/protocols/yaml/parser/states/structure/context.h`
- `src/components/protocols/yaml/parser/states/structure/indent/purpose.md`
- `src/components/protocols/yaml/parser/states/structure/linebreak/purpose.md`
- `src/components/protocols/yaml/parser/states/structure/separator/purpose.md`
- `src/components/protocols/yaml/parser/states/structure/comment/purpose.md`

Move `EContext` from `foundational.h` into `structure/context.h`. Do not move state classes in this item. Direct includes of `structure/context.h` are added only where declarations or constructions need the enum; the old `foundational.h` include may remain temporarily until the move items remove it.

## Add ExactSpaceRunBase source pair and CMake entry

Create:

- `src/components/protocols/yaml/parser/states/base/exact_space_run_base.h`
- `src/components/protocols/yaml/parser/states/base/exact_space_run_base.cpp`

Add the `.cpp` file to `src/components/protocols/yaml/CMakeLists.txt`. Define `qor::protocols::yaml::ExactSpaceRunBase` with the repeated exact-space consume state and helper behaviour, preserving current `m_done`, `m_n`, bounds, and `charclass::s_space` semantics.

## Add BlankLineProbeBase source pair and CMake entry

Create:

- `src/components/protocols/yaml/parser/states/structure/linebreak/blank_line_probe_base.h`
- `src/components/protocols/yaml/parser/states/structure/linebreak/blank_line_probe_base.cpp`

Add the `.cpp` file to `src/components/protocols/yaml/CMakeLists.txt`. Define `qor::protocols::yaml::BlankLineProbeBase` as the shared home for `ConsumeBlankLines` behaviour used by linebreak classes. It may derive from or compose with `CharRunProbeBase`, but it must not change blank-line, linebreak, or fold semantics.

## Add CommentLineProbeBase source pair and CMake entry

Create:

- `src/components/protocols/yaml/parser/states/base/comment_line_probe_base.h`
- `src/components/protocols/yaml/parser/states/base/comment_line_probe_base.cpp`

Add the `.cpp` file to `src/components/protocols/yaml/CMakeLists.txt`. Define `qor::protocols::yaml::CommentLineProbeBase` as the shared home for `CommentLineUnit` behaviour used by comment and separator classes. It is cross-folder because both future grammar groups need it.

## Add SeparatorLinesPhaseBase source pair and CMake entry

Create:

- `src/components/protocols/yaml/parser/states/structure/separator/separator_lines_phase_base.h`
- `src/components/protocols/yaml/parser/states/structure/separator/separator_lines_phase_base.cpp`

Add the `.cpp` file to `src/components/protocols/yaml/CMakeLists.txt`. Define `qor::protocols::yaml::SeparatorLinesPhaseBase` as the separator-local base for the current `SeparateLinesPhase` loop. It should reuse `CommentLineProbeBase`, `ExactSpaceRunBase`, and `CharRunProbeBase` rather than copying their logic.

## Run structure helper gate

Regenerate and build because `src/components/protocols/yaml/CMakeLists.txt` changes:

- `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug`
- `cmake --build cmakebuild --target QORTestYAML --config Debug`
- run `QORTestYAML.exe` from `cmakebuild/test/components/protocols/yaml/Debug`

Required result: `Covered: 202/202`, exit `0`, with no fixture-count drift. If a base does not compile until a structure class is moved, fix the base header/source in this plan rather than moving classes to make it compile.
