---
Type: Plan
Title: "Land block scalar bases"
Parent: "../plan.md"
Level: 2
Cursor: 4
Items:
  - Title: Add block scalar purposes, echomp, and blank-line base source pair and CMake entry
    Status: Atomic
    Content:
  - Title: Add column shape and scalar line text bases and CMake entries
    Status: Atomic
    Content:
  - Title: Add chomped tail and content frame bases and CMake entries
    Status: Atomic
    Content:
  - Title: Run block scalar helper gate
    Status: Atomic
    Content:
---

# LandBlockScalarBases

Slug: `LandBlockScalarBases` - from "Land block scalar bases"; PascalCased to 20 chars.

## Resume

All 4 items landed 23 Nov; plan complete. Purpose.md written for `states/blocks/{,scalar/,scalar/{header,chomped,literal,folded,spaced,lines}}`. `EChomp` moved to `states/blocks/scalar/header/echomp.h` (header-only; `block_scalars.h` now includes it). Bases in place and compiled, unused until the class moves: `BlockBlankLineProbeBase` (`EmptyBlockLineAt`, `EmptyBlockLineOffAt`, `ScanBlankLinesAt`, `ConsumeBlankBlockLine`), `BlockScalarLineShapeBase` (`ColumnShapeAt` + `LiteralLineAt`/`FoldedLineAt`/`SpacedLineAt`), and `ScalarLineTextBase` over `TextAccumulatorBase` (`ProbeIndentChar`, `AppendNbRunToText`) in `states/base/`; `ChompedEmptyTailBase` folder-local to `scalar/chomped/` (`EmptyTailPhase`, `TrailCommentStartAt`, `CommentLineAt`) deriving over `BlockBlankLineProbeBase`; `BlockScalarContentFrameBase` in `states/base/` over `BlockBlankLineProbeBase` (`ScanContentStart` auto-detect, `ChompMode`, `FinalizeStringNode`, private `DetectLineAt`/`SpaceRunAt`). The old `block_scalars.cpp` anon helpers stay until their last user moves (Decision 8: behaviour frozen). Gate green `Covered: 202/202` exit 0. Next: SplitBlockScalarStates move items.

## Goal

Land the shared block scalar enum and probe/frame bases before any block scalar state class moves.

## Context

- `block_scalars.cpp` contains a shared anonymous-namespace helper block used by header, chomped, literal, folded, spaced, and lines classes.
- Planned shared bases already cover:
  - text accumulation in `TextAccumulatorBase`
  - run scanning in `CharRunProbeBase`
  - column/indent shape work in `IndentShapeProbeBase`
  - comment-line probing from the structure helper bases
- New block scalar bases are needed for blank-line probing, column-shape predicates, scalar line text prologue, chomped-empty tails, and literal/folded content auto-detect.
- Verification gate remains:
  - `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug`
  - `cmake --build cmakebuild --target QORTestYAML --config Debug`
  - run `QORTestYAML.exe` from `cmakebuild/test/components/protocols/yaml/Debug`
  - green is `Covered: 202/202` and exit `0`.

## Decisions

1. This plan lands infrastructure only; it does not move block scalar state classes.
2. The new bases are `BlockBlankLineProbeBase`, `BlockScalarLineShapeBase`, `ScalarLineTextBase`, `ChompedEmptyTailBase`, and `BlockScalarContentFrameBase`.
3. `EChomp` moves to `states/blocks/scalar/header/echomp.h` and is not counted as a class pair.
4. `ChompedEmptyTailBase` is chomped-local; the other new bases are cross-folder and live under `states/base/`.
5. The old structure `BlankLineProbeBase` and this block blank-line base may share code, but behaviour differences in block indentation must not be collapsed silently.
6. All items are Atomic; the plan is terminal.

## Add block scalar purposes, echomp, and blank-line base source pair and CMake entry

Create:

- `src/components/protocols/yaml/parser/states/blocks/purpose.md`
- `src/components/protocols/yaml/parser/states/blocks/scalar/purpose.md`
- `src/components/protocols/yaml/parser/states/blocks/scalar/header/purpose.md`
- `src/components/protocols/yaml/parser/states/blocks/scalar/chomped/purpose.md`
- `src/components/protocols/yaml/parser/states/blocks/scalar/literal/purpose.md`
- `src/components/protocols/yaml/parser/states/blocks/scalar/folded/purpose.md`
- `src/components/protocols/yaml/parser/states/blocks/scalar/spaced/purpose.md`
- `src/components/protocols/yaml/parser/states/blocks/scalar/lines/purpose.md`
- `src/components/protocols/yaml/parser/states/blocks/scalar/header/echomp.h`
- `src/components/protocols/yaml/parser/states/base/block_blank_line_probe_base.h`
- `src/components/protocols/yaml/parser/states/base/block_blank_line_probe_base.cpp`

Add the `.cpp` file to `src/components/protocols/yaml/CMakeLists.txt`. Move `EChomp` from `block_scalars.h` into `echomp.h`. Define `BlockBlankLineProbeBase` with protected helpers for `EmptyBlockLineAt`, `EmptyBlockLineOffAt`, `ScanBlankLinesAt`, and the repeated blank-star commit loop.

## Add column shape and scalar line text bases and CMake entries

Create:

- `src/components/protocols/yaml/parser/states/base/block_scalar_line_shape_base.h`
- `src/components/protocols/yaml/parser/states/base/block_scalar_line_shape_base.cpp`
- `src/components/protocols/yaml/parser/states/base/scalar_line_text_base.h`
- `src/components/protocols/yaml/parser/states/base/scalar_line_text_base.cpp`

Add both `.cpp` files to `src/components/protocols/yaml/CMakeLists.txt`. Define:

- `BlockScalarLineShapeBase` for the shared column-shape probe covering `LiteralLineAt`, `FoldedLineAt`, and `SpacedLineAt`.
- `ScalarLineTextBase` for the shared scalar line prologue and `nb-char+` text loop, composing with `TextAccumulatorBase` and `CharRunProbeBase`.

## Add chomped tail and content frame bases and CMake entries

Create:

- `src/components/protocols/yaml/parser/states/blocks/scalar/chomped/chomped_empty_tail_base.h`
- `src/components/protocols/yaml/parser/states/blocks/scalar/chomped/chomped_empty_tail_base.cpp`
- `src/components/protocols/yaml/parser/states/base/block_scalar_content_frame_base.h`
- `src/components/protocols/yaml/parser/states/base/block_scalar_content_frame_base.cpp`

Add both `.cpp` files to `src/components/protocols/yaml/CMakeLists.txt`. Define:

- `ChompedEmptyTailBase` for the shared strip/keep empty skeleton and trail-comment probes.
- `BlockScalarContentFrameBase` for the shared literal/folded auto-detect block, chomped-tail phases, and string finalization.

## Run block scalar helper gate

Regenerate and build because `src/components/protocols/yaml/CMakeLists.txt` changes:

- `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug`
- `cmake --build cmakebuild --target QORTestYAML --config Debug`
- run `QORTestYAML.exe` from `cmakebuild/test/components/protocols/yaml/Debug`

Required result: `Covered: 202/202`, exit `0`, with no fixture-count drift.
