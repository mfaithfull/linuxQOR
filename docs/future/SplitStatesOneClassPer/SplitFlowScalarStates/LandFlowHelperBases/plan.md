---
Type: Plan
Title: "Land flow helper bases"
Parent: "../plan.md"
Level: 2
Cursor: 5
Items:
  - Title: Add flow folder purposes and QuotedCharRunBase source pair and CMake entry
    Status: Atomic
    Content:
  - Title: Add FlowLineFoldProbeBase source pair and CMake entry
    Status: Atomic
    Content:
  - Title: Add PlainSafeProbeBase source pair and CMake entry
    Status: Atomic
    Content:
  - Title: Move DoubleEscapeFrameBase into the states base folder
    Status: Atomic
    Content:
  - Title: Run flow helper gate
    Status: Atomic
    Content:
---

# LandFlowHelperBases

Slug: `LandFlowHelperBases` - from "Land flow helper bases"; PascalCased to 19 chars.

## Goal

Land the flow-specific shared bases needed by flow quoted and plain scalar classes before any flow scalar class moves.

## Context

- `flow_quoted.cpp` has three anonymous-namespace helper blocks for double-quoted, single-quoted, and plain scalar scanning.
- Planned shared bases already cover:
  - run scanning in `CharRunProbeBase`
  - text accumulation in `TextAccumulatorBase`
  - double-escape decoder state in `DoubleEscapeFrameBase`
  - blank-line probing in `BlankLineProbeBase`
  - exact-space probing in `ExactSpaceRunBase`
- New bases are required because flow classes repeat char-run loops, foldable-break probes, and plain lookbehind guards.
- `DoubleEscapeFrameBase` was provisionally placed directly under `states/` by `LiftSharedStateBases`; it must move to `states/base/` because this split places some double-quoted users in `double/` and some escape users in `escape/`.
- Verification gate remains:
  - `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug`
  - `cmake --build cmakebuild --target QORTestYAML --config Debug`
  - run `QORTestYAML.exe` from `cmakebuild/test/components/protocols/yaml/Debug`
  - green is `Covered: 202/202` and exit `0`.

## Decisions

1. This plan lands infrastructure only; it does not move state classes.
2. The new bases are `QuotedCharRunBase`, `FlowLineFoldProbeBase`, and `PlainSafeProbeBase`.
3. `DoubleEscapeFrameBase` moves to `src/components/protocols/yaml/parser/states/base/double_escape_frame_base.{h,cpp}` before flow scalar class moves.
4. Helper bases live under `states/base/` because their users span `empty/`, `escape/`, `double/`, `single/`, `scalar/`, `plain/safe/`, and `plain/line/` folders.
5. All items are Atomic; the plan is terminal.

## Add flow folder purposes and QuotedCharRunBase source pair and CMake entry

Create:

- `src/components/protocols/yaml/parser/states/flow/purpose.md`
- `src/components/protocols/yaml/parser/states/flow/quoted/purpose.md`
- `src/components/protocols/yaml/parser/states/flow/quoted/double/purpose.md`
- `src/components/protocols/yaml/parser/states/flow/quoted/single/purpose.md`
- `src/components/protocols/yaml/parser/states/flow/quoted/scalar/purpose.md`
- `src/components/protocols/yaml/parser/states/flow/quoted/escape/purpose.md`
- `src/components/protocols/yaml/parser/states/flow/plain/purpose.md`
- `src/components/protocols/yaml/parser/states/flow/plain/safe/purpose.md`
- `src/components/protocols/yaml/parser/states/flow/plain/line/purpose.md`
- `src/components/protocols/yaml/parser/states/flow/empty/purpose.md`
- `src/components/protocols/yaml/parser/states/base/quoted_char_run_base.h`
- `src/components/protocols/yaml/parser/states/base/quoted_char_run_base.cpp`

Add the `.cpp` file to `src/components/protocols/yaml/CMakeLists.txt`. Define `qor::protocols::yaml::QuotedCharRunBase` as the shared greedy char-run driver for `DoubleRun` and `SingleRun`, composing with `CharRunProbeBase` and `TextAccumulatorBase` and exposing a protected start/commit pair without changing escape, quote, or blank-line semantics.

## Add FlowLineFoldProbeBase source pair and CMake entry

Create:

- `src/components/protocols/yaml/parser/states/base/flow_line_fold_probe_base.h`
- `src/components/protocols/yaml/parser/states/base/flow_line_fold_probe_base.cpp`

Add the `.cpp` file to `src/components/protocols/yaml/CMakeLists.txt`. Define `qor::protocols::yaml::FlowLineFoldProbeBase` as the shared foldable-break probe for `PeekDoubleBreak` and `PeekPlainFold`, composing with `BlankLineProbeBase` and `CharRunProbeBase` and preserving the double-quoted escape discriminator branch.

## Add PlainSafeProbeBase source pair and CMake entry

Create:

- `src/components/protocols/yaml/parser/states/base/plain_safe_probe_base.h`
- `src/components/protocols/yaml/parser/states/base/plain_safe_probe_base.cpp`

Add the `.cpp` file to `src/components/protocols/yaml/CMakeLists.txt`. Define `qor::protocols::yaml::PlainSafeProbeBase` as the shared plain guard base for `PlainSafeAt`, `StartsPlainChar`, `TryPlainChar`, and `PlainInLineRun`, preserving the repeated `prevNs` lookbehind threading.

## Move DoubleEscapeFrameBase into the states base folder

Move the provisional `DoubleEscapeFrameBase` files into `src/components/protocols/yaml/parser/states/base/` and update:

- guards to match the new path
- `src/components/protocols/yaml/CMakeLists.txt`
- any include of the provisional path

Required files:

- `src/components/protocols/yaml/parser/states/base/double_escape_frame_base.h`
- `src/components/protocols/yaml/parser/states/base/double_escape_frame_base.cpp`

Do not move double-quoted state classes in this item.

## Run flow helper gate

Regenerate and build because `src/components/protocols/yaml/CMakeLists.txt` changes:

- `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug`
- `cmake --build cmakebuild --target QORTestYAML --config Debug`
- run `QORTestYAML.exe` from `cmakebuild/test/components/protocols/yaml/Debug`

Required result: `Covered: 202/202`, exit `0`, with no fixture-count drift.
