---
Type: Plan
Title: "Split the block scalar states"
Parent: "../plan.md"
Level: 1
Cursor: 6
Items:
  - Title: Land block scalar bases
    Status: Refined
    Content: ./LandBlockScalarBases/plan.md
  - Title: Move header and chomped states
    Status: Atomic
    Content:
  - Title: Move literal and spaced states
    Status: Atomic
    Content:
  - Title: Move folded text and lines states
    Status: Atomic
    Content:
  - Title: Move folded content state and delete block scalar source
    Status: Atomic
    Content:
---

# SplitBlockScalarStates

Slug: `SplitBlockScalarStates` - from "Split the block scalar states"; `the` is dropped and the remainder is PascalCased to 20 chars.

## Resume

Items 2-5 landed 23 Nov (each group gate green `Covered: 202/202` exit 0). Header/chomped pairs sit in `states/blocks/scalar/header/` and `chomped/` (chomped classes derive from `ChompedEmptyTailBase`). Literal pairs sit in `states/blocks/scalar/literal/`: `l_nb_literal_text` derives `ScalarLineTextBase` + `BlockBlankLineProbeBase`, `l_literal_content` derives `BlockScalarContentFrameBase` + `BlockScalarLineShapeBase` (uses `ScanContentStart`/`ChompMode`/`FinalizeStringNode`), `b_nb_literal_next` stays on `TextAccumulatorBase`. Spaced pairs sit in `states/blocks/scalar/spaced/`: `s_nb_spaced_text` on `ScalarLineTextBase`, `b_l_spaced` on `TextAccumulatorBase` + `BlockBlankLineProbeBase` (`ConsumeBlankBlockLine`), `l_nb_spaced_lines` also on `BlockScalarLineShapeBase`. Folded pairs sit in `states/blocks/scalar/folded/` (`s_nb_folded_text` on `ScalarLineTextBase` via `ProbeIndentChar`/`AppendNbRunToText`, `l_nb_folded_lines` on `TextAccumulatorBase` + `BlockBlankLineProbeBase` + `BlockScalarLineShapeBase` with `m_blanks` from the accumulator base); lines pairs sit in `states/blocks/scalar/lines/` (`l_nb_same_lines` blank loop via `ConsumeBlankBlockLine(e,n,true,m_text)`; `l_nb_diff_lines` uses inherited `ScanBlankLinesAt`/`FoldedLineAt`/`SpacedLineAt`). Item 5: `l_folded_content` moved to `folded/l_folded_content.{h,cpp}` on `BlockScalarContentFrameBase` + `BlockScalarLineShapeBase`; `block_scalars.{h,cpp}` deleted (anon helpers went with their last users; `EmptyBlockLineAt` deleted in item 4); the `parser/states/block_scalars.cpp` CMake line removed and `folded/l_folded_content.cpp` added; `block_collections.h` now includes `../tokens.h` + `../env.h` (the `ParserState` provider that `block_scalars.h` used to carry); `block_collections.cpp` and `document.cpp` include `blocks/scalar/folded/l_folded_content.h` directly; the `parser/env.h` path comment points at `parser/states/blocks/scalar/header/`. Final gate green `Covered: 202/202` exit 0. Plan complete.

## Goal

Move the 19 block scalar state classes out of `block_scalars.{h,cpp}` into block scalar grammar folders after landing the block scalar helper bases.

## Context

Inherited from `docs/future/SplitStatesOneClassPer/plan.md`:

- `LiftSharedStateBases`, `SplitStructureStates`, `SplitDirectivesAndProp`, `SplitFlowScalarStates`, and `SplitFlowCollections` are planned first.
- `TextAccumulatorBase`, `CharRunProbeBase`, `IndentShapeProbeBase`, `BlankLineProbeBase`, comment-line probes, structure indent/comment/linebreak classes, and flow helpers are available before this node.
- Decision 1: one class per `.h` and per `.cpp`; every `.cpp` is listed in `src/components/protocols/yaml/CMakeLists.txt`.
- Decision 2: shared probe machinery belongs in intermediate base classes, not helper headers.
- Decision 3: direct per-class includes, no umbrella or index headers.
- Decision 4: at most seven class pairs per folder.
- Decision 5: verify after each move group with the root gate:
  - `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug`
  - `cmake --build cmakebuild --target QORTestYAML --config Debug`
  - run `QORTestYAML.exe` from `cmakebuild/test/components/protocols/yaml/Debug`
  - green is `Covered: 202/202` and exit `0`.
- Decision 8: behaviour is frozen.

Measured split:

| subfolder | pairs | classes |
|---|---:|---|
| `states/blocks/scalar/header/` | 3 | `c_indentation_indicator`, `c_chomping_indicator`, `c_b_block_header` |
| `states/blocks/scalar/chomped/` | 5 | `b_chomped_last`, `l_chomped_empty`, `l_strip_empty`, `l_keep_empty`, `l_trail_comments` |
| `states/blocks/scalar/literal/` | 3 | `l_nb_literal_text`, `b_nb_literal_next`, `l_literal_content` |
| `states/blocks/scalar/spaced/` | 3 | `s_nb_spaced_text`, `b_l_spaced`, `l_nb_spaced_lines` |
| `states/blocks/scalar/folded/` | 3 | `s_nb_folded_text`, `l_nb_folded_lines`, `l_folded_content` |
| `states/blocks/scalar/lines/` | 2 | `l_nb_same_lines`, `l_nb_diff_lines` |

`EChomp` is a header-only enum at `states/blocks/scalar/header/echomp.h` and is not counted as a class pair.

Additional block scalar helpers:

- `EmptyBlockLineAt`, `EmptyBlockLineOffAt`, and `ScanBlankLinesAt` need a cross-folder blank-line probe/consume base.
- `LiteralLineAt`, `FoldedLineAt`, and `SpacedLineAt` need a predicate-parameterized column-shape probe.
- `l_strip_empty`, `l_keep_empty`, `l_chomped_empty`, `TrailCommentStartAt`, and `CommentLineAt` need a chomped-local tail base.
- `l_literal_content` and `l_folded_content` need a cross-folder content-frame base for the duplicated auto-detect, chomped-tail, and finalization phases.
- `l_nb_literal_text`, `s_nb_folded_text`, and `s_nb_spaced_text` need a scalar line-text base above `TextAccumulatorBase`.

## Decisions

1. Move groups are combined to keep this plan under seven items while preserving a safe order: header/chomped, then literal/spaced, then folded text/lines, then `l_folded_content` plus final source deletion.
2. `l_folded_content` is moved last because it depends on lines, chomped, and header classes.
3. `EChomp` moves with header classes as a header-only enum, not as a class pair.
4. `BlockScalarContentFrameBase` and the blank-line base must be landed before `l_folded_content` moves.
5. The stale comment in `src/components/protocols/yaml/parser/env.h` that points at `block_scalars.{h,cpp}` is updated when the source header is deleted.

## Land block scalar bases

Lands block scalar folder purposes, `header/echomp.h`, and the shared block scalar probe/frame bases. See `./LandBlockScalarBases/plan.md`.

## Move header and chomped states

Move these eight pairs:

- `c_indentation_indicator`
- `c_chomping_indicator`
- `c_b_block_header`
- `b_chomped_last`
- `l_chomped_empty`
- `l_strip_empty`
- `l_keep_empty`
- `l_trail_comments`

Place the first three in `states/blocks/scalar/header/` and the remaining five in `states/blocks/scalar/chomped/`.

Add each `.cpp` to `src/components/protocols/yaml/CMakeLists.txt`, use direct includes, and run the root gate after each subfolder group.

## Move literal and spaced states

Move these six pairs:

- `l_nb_literal_text`
- `b_nb_literal_next`
- `l_literal_content`
- `s_nb_spaced_text`
- `b_l_spaced`
- `l_nb_spaced_lines`

Place the first three in `states/blocks/scalar/literal/` and the remaining three in `states/blocks/scalar/spaced/`.

Add each `.cpp` to `src/components/protocols/yaml/CMakeLists.txt`, use direct includes, and run the root gate after each subfolder group.

## Move folded text and lines states

Move these four pairs:

- `s_nb_folded_text`
- `l_nb_folded_lines`
- `l_nb_same_lines`
- `l_nb_diff_lines`

Place the first two in `states/blocks/scalar/folded/` and the remaining two in `states/blocks/scalar/lines/`.

Add each `.cpp` to `src/components/protocols/yaml/CMakeLists.txt`, use direct includes, and run the root gate after each subfolder group.

## Move folded content state and delete block scalar source

Move `l_folded_content` into `states/blocks/scalar/folded/`.

Then delete:

- `src/components/protocols/yaml/parser/states/block_scalars.h`
- `src/components/protocols/yaml/parser/states/block_scalars.cpp`
- the `parser/states/block_scalars.cpp` line in `src/components/protocols/yaml/CMakeLists.txt`
- the dead `block_scalars.h` include from `src/components/protocols/yaml/parser/states/block_collections.h`

Update the stale `parser/env.h` path comment, give consumer `.cpp` files direct per-class includes, and run the root gate. Required result: `Covered: 202/202`, exit `0`, with no fixture-count drift.
