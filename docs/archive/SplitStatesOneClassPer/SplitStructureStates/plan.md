---
Type: Plan
Title: "Split the structure states"
Parent: "../plan.md"
Level: 1
Cursor: 6
Items:
  - Title: Land the structure helper bases
    Status: Refined
    Content: ./LandStructureHelperBases/plan.md
  - Title: Move structure indent states
    Status: Atomic
    Content:
  - Title: Move structure linebreak states
    Status: Atomic
    Content:
  - Title: Move structure separator states
    Status: Atomic
    Content:
  - Title: Move structure comment states
    Status: Atomic
    Content:
  - Title: Delete foundational states and run final gate
    Status: Atomic
    Content:
---

# SplitStructureStates

Slug: `SplitStructureStates` - from "Split the structure states"; `the` is dropped and the remainder is PascalCased to 18 chars.

## Resume

All 6 items landed 22-23 Nov; plan complete. `foundational.{h,cpp}` deleted and removed from `CMakeLists.txt`; the 19 structure classes now sit in `states/structure/indent/` (6 pairs), `structure/linebreak/` (5 pairs + `BlankLineProbeBase`), `structure/separator/` (3 pairs + `SeparatorLinesPhaseBase`), `structure/comment/` (5 pairs), plus `structure/context.h`. Helper bases landed first: `ExactSpaceRunBase`, `BlankLineProbeBase`, `CommentLineProbeBase`, `SeparatorLinesPhaseBase`. Gate green `Covered: 202/202` exit 0 after each folder. Next in the root plan: `SplitDirectivesAndProp`.

## Goal

Move the 19 section-6 structure state classes out of `src/components/protocols/yaml/parser/states/foundational.{h,cpp}` into `src/components/protocols/yaml/parser/states/structure/` subfolders, after landing the structure-local and cross-folder helper bases those classes need.

## Context

Inherited from `docs/future/SplitStatesOneClassPer/plan.md`:

- All `LiftSharedStateBases` base classes are planned to be terminal before folder splits: `CharRunProbeBase`, `TagHandleProbeBase`, `TextAccumulatorBase`, `DoubleEscapeFrameBase`, `IndentShapeProbeBase`, `PropertyStashBase`, and `MapPairFrameBase`.
- Decision 1: one class per `.h` and per `.cpp`; every `.cpp` appears in `src/components/protocols/yaml/CMakeLists.txt`.
- Decision 2: shared probe machinery belongs in intermediate base classes; a shared anonymous-namespace block is deleted only after every user derives from the base.
- Decision 3: direct per-class includes, no umbrella or index headers.
- Decision 4: at most seven class pairs per folder.
- Decision 5: verify after each subfolder with the root gate:
  - `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug`
  - `cmake --build cmakebuild --target QORTestYAML --config Debug`
  - run `QORTestYAML.exe` from `cmakebuild/test/components/protocols/yaml/Debug`
  - green is `Covered: 202/202` and exit `0`.
- Decision 8: behaviour is frozen.

Measured structure split:

| folder | pairs | classes |
|---|---:|---|
| `states/structure/` | 0 | `EContext` as `structure/context.h`, header-only enum |
| `states/structure/indent/` | 6 | `s_indent`, `s_indent_less_than`, `s_indent_less_or_equal`, `s_line_prefix`, `s_block_line_prefix`, `s_flow_line_prefix` |
| `states/structure/linebreak/` | 5 | `l_empty`, `b_as_space`, `b_l_trimmed`, `b_l_folded`, `s_flow_folded` |
| `states/structure/separator/` | 3 | `s_separate_in_line`, `s_separate`, `s_separate_lines` |
| `states/structure/comment/` | 5 | `c_nb_comment_text`, `b_comment`, `s_b_comment`, `l_comment`, `s_l_comments` |

Additional helper bases discovered in `foundational.cpp`:

- `ConsumeWhiteRun` and `WsRunLen` belong to the already planned `CharRunProbeBase`.
- `ConsumeBlankLines` is used by linebreak classes and needs a `structure/linebreak/` local blank-line probe base.
- `CommentLineUnit` is used by comment and separator classes and needs a cross-folder `states/base/` comment-line probe base.
- `SeparateLinesPhase` is used by separator classes and needs a `structure/separator/` local phase base.
- The exact `m_done` / `m_n` + `charclass::s_space` consume loop is repeated by indent, flow-folded, and separator phases; it should be a `structure/indent/` local base or a `CharRunProbeBase` helper, not copied per class.

Existing `EContext` users outside `foundational` include `tagprops`, `flow_quoted`, `flow_collections`, `block_collections`, `block_scalars`, and `document`. When `foundational.h` is deleted, these users need direct includes of `structure/context.h`.

## Decisions

1. `EContext` moves to `src/components/protocols/yaml/parser/states/structure/context.h`; it is not treated as a class pair.
2. New structure folders get `purpose.md` before or with their first moved class.
3. The helper bases needed by structure classes are landed before any class move that would otherwise copy their helper into multiple new files.
4. Cross-folder structure helpers live under `src/components/protocols/yaml/parser/states/base/`; linebreak-local and separator-local helpers live in their own future folder.
5. Folder moves are Atomic only because each folder has at most seven class pairs and one gate run after the folder is complete.
6. The `foundational.{h,cpp}` pair is deleted only after its last class has moved and every call site has a direct include.

## Land the structure helper bases

Refine this item before moving classes. It should land:

- `structure/context.h` for `EContext`.
- The already planned `CharRunProbeBase` integration for `ConsumeWhiteRun` and `WsRunLen`.
- A blank-line probe base in `structure/linebreak/` for `ConsumeBlankLines`.
- A comment-line probe base in `states/base/` for `CommentLineUnit`.
- A separator phase base in `structure/separator/` for `SeparateLinesPhase`.
- An indent run base or a `CharRunProbeBase` helper for the repeated exact-space consume loop.

This item must remove the shared anonymous-namespace helpers only after every structure class that used them can reach the base. It must not move grammar decision logic into helpers in a way that changes phase order, offsets, or `Serious` throws.

## Move structure indent states

Move these six pairs into `src/components/protocols/yaml/parser/states/structure/indent/`:

- `s_indent`
- `s_indent_less_than`
- `s_indent_less_or_equal`
- `s_line_prefix`
- `s_block_line_prefix`
- `s_flow_line_prefix`

Create `purpose.md` for the new folder, add each `.cpp` to `src/components/protocols/yaml/CMakeLists.txt`, use per-class includes, and run the root gate after the folder is complete.

## Move structure linebreak states

Move these five pairs into `src/components/protocols/yaml/parser/states/structure/linebreak/`:

- `l_empty`
- `b_as_space`
- `b_l_trimmed`
- `b_l_folded`
- `s_flow_folded`

Create `purpose.md` for the new folder, add each `.cpp` to `src/components/protocols/yaml/CMakeLists.txt`, use per-class includes, and run the root gate after the folder is complete.

## Move structure separator states

Move these three pairs into `src/components/protocols/yaml/parser/states/structure/separator/`:

- `s_separate_in_line`
- `s_separate`
- `s_separate_lines`

Create `purpose.md` for the new folder, add each `.cpp` to `src/components/protocols/yaml/CMakeLists.txt`, use per-class includes, and run the root gate after the folder is complete.

## Move structure comment states

Move these five pairs into `src/components/protocols/yaml/parser/states/structure/comment/`:

- `c_nb_comment_text`
- `b_comment`
- `s_b_comment`
- `l_comment`
- `s_l_comments`

Create `purpose.md` for the new folder, add each `.cpp` to `src/components/protocols/yaml/CMakeLists.txt`, use per-class includes, and run the root gate after the folder is complete.

## Delete foundational states and run final gate

Delete:

- `src/components/protocols/yaml/parser/states/foundational.h`
- `src/components/protocols/yaml/parser/states/foundational.cpp`
- the `parser/states/foundational.cpp` line in `src/components/protocols/yaml/CMakeLists.txt`

Regenerate the build and rerun the root gate from the `QORTestYAML` Debug directory. Required result: `Covered: 202/202`, exit `0`, with no fixture-count drift.
