---
Type: Plan
Title: "Land the text accumulator base"
Parent: "../plan.md"
Level: 2
Cursor: 4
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

## Resume

All 4 items landed; plan complete.

1. `base/text_accumulator_base.{h,cpp}` created: `TextAccumulatorBase` mixin (not `ParserState`-derived) with protected `std::string* m_text`, `size_t m_blanks{0}`, protected ctor `TextAccumulatorBase(std::string*)`, and member `AppendFoldText(size_t blanks)` (space for zero blanks, one `'\n'` per blank). CMakeLists entry added; purpose.md row added.
2. All 22 flow-quoted pointer-holder classes in `flow_quoted.{h,cpp}` (`nb_double_char` .. `ns_plain_multi_line`) now `final : public ParserState, public TextAccumulatorBase`; their `m_text`/`m_blanks` members removed; ctors initialize the base (`ParserState(parser), TextAccumulatorBase(text), ...`). The TU-local static `AppendFoldText` and the inline fold loop in `s_double_break` replaced by the base call. The value-owning owners (`c_double_quoted`, `c_single_quoted`, `ns_plain`) keep their own `std::string m_text` buffers untouched.
3. All 12 block-scalar pointer holders in `block_scalars.{h,cpp}` converted the same way (including the dead `m_blanks` members of `l_nb_folded_lines`/`l_nb_spaced_lines` lifted to the base); the inline fold loop in `l_nb_folded_lines` replaced by `AppendFoldText(m_blanks)`. `l_literal_content`/`l_folded_content` keep their value buffers.
4. Gate green after `cmake -B cmakebuild` + build: `Covered: 202/202`, exit 0 (run from `cmakebuild/test/components/protocols/yaml/Debug`).

Gate CWD note: `QORTestYAML.exe` must run from its own Debug directory (relative fixture paths); wrong CWD reproduces false failures (CreateFileA err=3). Also: do not pipe `cmake --build` output through a capped background-process monitor — the pipe backpressure stalls msbuild; redirect to a file instead.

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
