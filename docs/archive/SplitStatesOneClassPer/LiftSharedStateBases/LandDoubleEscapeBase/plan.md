---
Type: Plan
Title: "Land the double escape base"
Parent: "../plan.md"
Level: 2
Cursor: 3
Items:
  - Title: Add DoubleEscapeFrameBase source pair and CMake entry
    Status: Atomic
    Content:
  - Title: Convert double quoted escape holders
    Status: Atomic
    Content:
  - Title: Run QORTestYAML gate
    Status: Atomic
    Content:
---

# LandDoubleEscapeBase

Slug: `LandDoubleEscapeBase` - from "Land the double escape base"; `the` is dropped and the remainder is PascalCased to 20 chars.

## Goal

Introduce `DoubleEscapeFrameBase` for the repeated double-quoted escape decoder state, while deferring the final flow-quoting folder move to `SplitFlowScalarStates`.

## Resume

All 3 items landed 23 Nov; plan complete. `states/double_escape_frame_base.{h,cpp}` holds the decode tuple plus `DecodeStep`/`RunStep`/`StartsDoubleChar`; the six flow_quoted double-quoted classes derive `ParserState, DoubleEscapeFrameBase` and the TU-local `TryDoubleChar`/`DoubleRun`/`StartsDoubleChar` helpers are deleted. Gate green `Covered: 202/202` exit 0.

## Context

- The shared class name remains `DoubleEscapeFrameBase` even though this plan's slug is shortened to fit the 24-character folder slug cap.
- It depends on `TextAccumulatorBase` because every double-quoted escape holder also carries scalar text accumulation.
- Existing duplication in `src/components/protocols/yaml/parser/states/flow_quoted.h` repeats the decoder tuple `m_state`, `m_hexNeed`, `m_hexGot`, and `m_hex` across six double-quoted character or break classes.
- `flow_quoted.cpp` passes that tuple into the existing escape decode helpers `TryDoubleChar` and `DoubleRun`.
- The eventual grammar folder for these classes is `src/components/protocols/yaml/parser/states/flow/quoted/double/`, but creating that whole folder now would create several new folder purposes before the split itself.
- Verification gate remains the root plan gate:
  - `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug`
  - `cmake --build cmakebuild --target QORTestYAML --config Debug`
  - run `QORTestYAML.exe` from `cmakebuild/test/components/protocols/yaml/Debug`
  - green is `Covered: 202/202` and exit `0`.

## Decisions

1. This plan places the base provisionally at `src/components/protocols/yaml/parser/states/double_escape_frame_base.{h,cpp}`.
2. The final move of this base to `states/flow/quoted/double/` belongs to `SplitFlowScalarStates`.
3. The base owns only the double-quoted decoder tuple and a protected decode-step wrapper; escape grammar, code-point validation, and line-fold handling remain unchanged.
4. The six affected classes still own their grammar phases and token decisions.
5. The plan is terminal; all implementation steps are Atomic.

## Add DoubleEscapeFrameBase source pair and CMake entry

Create:

- `src/components/protocols/yaml/parser/states/double_escape_frame_base.h`
- `src/components/protocols/yaml/parser/states/double_escape_frame_base.cpp`

Add the `.cpp` file to `src/components/protocols/yaml/CMakeLists.txt`. Define `qor::protocols::yaml::DoubleEscapeFrameBase` deriving from `TextAccumulatorBase`. The base owns `m_state`, `m_hexNeed`, `m_hexGot`, `m_hex`, and a protected decode-step helper around the existing `TryDoubleChar` / `DoubleRun` path.

## Convert double quoted escape holders

Update the six double-quoted character or break classes in `src/components/protocols/yaml/parser/states/flow_quoted.h` and `flow_quoted.cpp` to derive from `DoubleEscapeFrameBase`.

Remove repeated `m_state`, `m_hexNeed`, `m_hexGot`, and `m_hex` members from those classes only after their call sites use the base-owned decoder state. Do not change escape predicates, hex digit requirements, line-fold behaviour, or output text.

## Run QORTestYAML gate

Regenerate and build because `src/components/protocols/yaml/CMakeLists.txt` changes:

- `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug`
- `cmake --build cmakebuild --target QORTestYAML --config Debug`
- run `QORTestYAML.exe` from `cmakebuild/test/components/protocols/yaml/Debug`

Required result: `Covered: 202/202`, exit `0`, with no fixture-count drift.
