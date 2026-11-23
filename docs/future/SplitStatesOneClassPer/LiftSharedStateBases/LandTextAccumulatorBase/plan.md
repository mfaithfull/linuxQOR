---
Type: Plan
Title: "Land the text accumulator base"
Parent: "../plan.md"
Level: 2
Cursor: 0
Items:
  - Title: Add TextAccumulatorBase source pair and CMake entry
    Status: Atomic
    Content:
  - Title: Convert flow quoted scalar text holders
    Status: Atomic
    Content:
  - Title: Convert block scalar text holders
    Status: Atomic
    Content:
  - Title: Run QORTestYAML gate
    Status: Atomic
    Content:
---

# LandTextAccumulatorBase

Slug: `LandTextAccumulatorBase` - from "Land the text accumulator base"; `the` is dropped and the remainder is PascalCased to 23 chars.

## Goal

Introduce `TextAccumulatorBase` for scalar text ownership and blank/fold append behaviour before the flow-scalar and block-scalar splits, so scalar classes do not copy text-accumulation machinery into their new files.

## Context

- `TextAccumulatorBase` is needed by both future flow-scalar and block-scalar grammar groups, so it lives under `src/components/protocols/yaml/parser/states/base/`.
- Existing duplication:
  - `src/components/protocols/yaml/parser/states/flow_quoted.h` and `flow_quoted.cpp` carry repeated `m_text` ownership and scalar append/fold behaviour.
  - `src/components/protocols/yaml/parser/states/block_scalars.h` and `block_scalars.cpp` carry similar text, blank-line, and folded-text append behaviour.
  - The fold append pattern appends a space when no blank line occurred, otherwise one newline per blank line.
- The base must not change which text is appended, when it is appended, or which state owns scalar finalization.
- Verification gate remains the root plan gate:
  - `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug`
  - `cmake --build cmakebuild --target QORTestYAML --config Debug`
  - run `QORTestYAML.exe` from `cmakebuild/test/components/protocols/yaml/Debug`
  - green is `Covered: 202/202` and exit `0`.

## Decisions

1. The base class is `TextAccumulatorBase`.
2. It owns the common scalar text buffer and blank/fold append helper; it does not own state-specific grammar decisions.
3. Conversion is grouped by source TU: flow-quoted first, then block-scalars, so each group can be verified against unchanged fixture counts.
4. Existing local fold helpers are deleted only after every class that used them derives from the base.
5. The plan is terminal; all implementation steps are Atomic.

## Add TextAccumulatorBase source pair and CMake entry

Create:

- `src/components/protocols/yaml/parser/states/base/text_accumulator_base.h`
- `src/components/protocols/yaml/parser/states/base/text_accumulator_base.cpp`

Add the `.cpp` file to `src/components/protocols/yaml/CMakeLists.txt`. Define `qor::protocols::yaml::TextAccumulatorBase` with protected scalar text state and the shared fold-append helper.

## Convert flow quoted scalar text holders

Update quoted and plain scalar state classes in `src/components/protocols/yaml/parser/states/flow_quoted.h` and `flow_quoted.cpp` that carry `m_text`, blank state, or fold append behaviour to derive through the appropriate flow-scalar base chain from `TextAccumulatorBase`.

Remove duplicated flow-quoted text append helpers only after all their call sites use the base. The conversion may keep local wrappers if required by phase handlers, but the state and append semantics must live in the base.

## Convert block scalar text holders

Update literal, folded, blank-line, and next-line scalar state classes in `src/components/protocols/yaml/parser/states/block_scalars.h` and `block_scalars.cpp` to derive through the appropriate block-scalar base chain from `TextAccumulatorBase`.

Remove duplicated block-scalar text append helpers only after all their call sites use the base. Do not change chomp, indentation, or line-splitting decisions.

## Run QORTestYAML gate

Regenerate and build because `src/components/protocols/yaml/CMakeLists.txt` changes:

- `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug`
- `cmake --build cmakebuild --target QORTestYAML --config Debug`
- run `QORTestYAML.exe` from `cmakebuild/test/components/protocols/yaml/Debug`

Required result: `Covered: 202/202`, exit `0`, with no fixture-count drift.
