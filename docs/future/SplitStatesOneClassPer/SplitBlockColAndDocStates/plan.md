---
Type: Plan
Title: "Split the block collection and document states"
Parent: "../plan.md"
Level: 1
Cursor: 6
Items:
  - Title: Land block collection and document bases
    Status: Refined
    Content: ./LandBlockColAndDocBases/plan.md
  - Title: Move block sequence states
    Status: Atomic
    Content:
  - Title: Move explicit and implicit mapping states
    Status: Atomic
    Content:
  - Title: Move mapping frame states and delete block collection source
    Status: Atomic
    Content:
  - Title: Move document affix states
    Status: Atomic
    Content:
  - Title: Move document stream states and delete document source
    Status: Atomic
    Content:
---

# SplitBlockColAndDocStates

Slug: `SplitBlockColAndDocStates` - from "Split the block collection and document states"; `the` is dropped, `and` is kept, and the remainder is abbreviated to fit the 24-char cap.

## Goal

Move the 11 block collection state classes out of `block_collections.{h,cpp}` into `states/blocks/{sequence,mapping/{frame,explicit,implicit}}/` and the 10 document state classes out of `document.{h,cpp}` into `states/document/{affix,stream}/`, after landing the block-collection and document helper bases.

## Context

Inherited from `docs/future/SplitStatesOneClassPer/plan.md`:

- `LiftSharedStateBases`, `SplitStructureStates`, `SplitDirectivesAndProp`, `SplitFlowScalarStates`, `SplitFlowCollections`, and `SplitBlockScalarStates` are planned first; by this node the section-6/7/8-prefix classes, flow collection classes, and block scalar classes (including `c_b_block_header`, `l_literal_content`, `l_folded_content`) have already landed in their folders.
- Available bases from earlier nodes: `CharRunProbeBase`, `TagHandleProbeBase`, `TextAccumulatorBase`, `DoubleEscapeFrameBase`, `IndentShapeProbeBase` (owns `ScanIndent`, `MapEntryAt`, and the reconciled props-only-line probe), `PropertyStashBase` (owns `m_pendingTag`/`m_pendingAnchor` with stash/restore), `MapPairFrameBase` (owns the pair/capture refs, `PairKeyText`, and `StartPair`), plus the flow-collection and block-scalar folder bases.
- Decision 1: one class per `.h` and per `.cpp`; every `.cpp` is listed in `src/components/protocols/yaml/CMakeLists.txt`.
- Decision 2: shared probe machinery belongs in intermediate base classes, not helper headers; an anonymous-namespace block is deleted only after every class that used it derives from a base that provides it.
- Decision 3: direct per-class includes, no umbrella or index headers; a `.cpp` includes the headers of every class it constructs.
- Decision 4: at most seven class pairs per folder.
- Decision 5: verify after each move group with the root gate:
  - `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug`
  - `cmake --build cmakebuild --target QORTestYAML --config Debug`
  - run `QORTestYAML.exe` from `cmakebuild/test/components/protocols/yaml/Debug`
  - green is `Covered: 202/202` and exit `0`.
- Decision 6: one class move = its `.h`/`.cpp` pair + include edges + `CMakeLists.txt` line; deleting a vacated source header pair is one gate action taken only when its last class has moved.
- Decision 8: behaviour is frozen; the absorbed `s-l+block-indented` / `s-l+block-node` machines keep their exact probe order and branch decisions.

Grammar reference (`test/data/yaml_grammar.md`, never Read whole; grep the pinned range): section 8 collections at lines 1331-1490, section 9 documents at lines 1491-1573.

Measured split (all folders hold at most five pairs):

| subfolder | pairs | classes |
|---|---:|---|
| `states/blocks/sequence/` | 3 | `c_l_block_seq_entry`, `ns_l_compact_sequence`, `seq_space` |
| `states/blocks/mapping/frame/` | 2 | `ns_l_block_map_entry`, `ns_l_compact_mapping` |
| `states/blocks/mapping/explicit/` | 3 | `c_l_block_map_explicit_entry`, `c_l_block_map_explicit_key`, `l_block_map_explicit_value` |
| `states/blocks/mapping/implicit/` | 3 | `ns_l_block_map_implicit_entry`, `ns_s_block_map_implicit_key`, `c_l_block_map_implicit_value` |
| `states/document/affix/` | 5 | `l_document_prefix`, `c_directives_end`, `c_document_end`, `l_document_suffix`, `c_forbidden` |
| `states/document/stream/` | 5 | `l_bare_document`, `l_explicit_document`, `l_directive_document`, `l_any_document`, `l_yaml_stream` |

Helper disposition (`block_collections.cpp` anonymous namespace lines 25-440, `document.cpp` lines 30-174):

- `ScanIndent`, `MapEntryAt`, `PropsOnlyLineAhead` / `PropsOnlyLineAt`, and `PairKeyText` are already claimed by `IndentShapeProbeBase` and `MapPairFrameBase` in `LiftSharedStateBases`.
- The pending tag/anchor members on `ns_l_compact_sequence` and `ns_l_compact_mapping` come from `PropertyStashBase`.
- `ESameKind`/`ENextKind`, `DashShapeAt`, `SameLineProbe`, `NextLineProbe`, `PropertyStartAt`, and `PropsLineEnds` carry the absorbed `s-l+block-indented` machine shared by `c_l_block_seq_entry`, `c_l_block_map_explicit_key`, `l_block_map_explicit_value`, and `c_l_block_map_implicit_value` (all four repeat the `m_kind`/`m_sp`/`m_folded` member tuple); they need the new `BlockShapeProbeBase` + `BlockIndentedNodeBase`.
- `ExplicitValueAhead` (shared by both block map entry pair owners) goes on the new `BlockMappingEntryBase` above `MapPairFrameBase`.
- The frame open/pending-props/indent-compare loop of `ns_l_compact_sequence` and `ns_l_compact_mapping` needs `BlockCollectionFrameBase` above `PropertyStashBase`.
- `DotsMarkerAt` has three users across the two document subfolders (`c_document_end`, `c_forbidden`, `l_yaml_stream`): `LiftSharedStateBases` left it document-only, so this node lands `DocumentMarkerProbeBase`.
- `BlockJsonKeyAhead` stays a file-local helper in `ns_s_block_map_implicit_key.cpp` (single user; the flow twin `ImplicitEntryBranch`/`FlowPropertyAheadProbeBase` is a different branch set - do not merge, Decision 8). `PropertyStartAt` is used only inside the probe block that `BlockIndentedNodeBase` absorbs.
- `PushDocSlot` stays a file-local helper in `l_yaml_stream.cpp` (single user; it also resets the per-document anchor and directive scope).

Include edges to repoint: `document.h` includes `block_collections.h`; `value.h` includes `document.h`; `document.cpp` constructs the block frame, block scalar, and flow node classes directly. `test/.../yamlreader.h` includes `parser/nodes/document.h` (the model node, unrelated - leave it).

## Decisions

1. New bases landed by this node (cross-folder, so under `states/base/` per `LiftSharedStateBases` Decision 1): `BlockShapeProbeBase`, `BlockIndentedNodeBase` (derives from `BlockShapeProbeBase`, which derives from `IndentShapeProbeBase`), `BlockCollectionFrameBase` (derives from `PropertyStashBase`), `BlockMappingEntryBase` (derives from `MapPairFrameBase`), and `DocumentMarkerProbeBase`.
2. Move order: sequence folder, then mapping `explicit/` + `implicit/`, then mapping `frame/` plus the `block_collections.{h,cpp}` deletion; then document `affix/`, then document `stream/` plus the `document.{h,cpp}` deletion. Frames move last inside their group so their entry/dispatcher children exist when direct includes are written.
3. `BlockJsonKeyAhead` and `PushDocSlot` stay file-local single-user helpers; they are not lifted and not merged with their flow or block twins.
4. Deleting `block_collections.{h,cpp}` also adds the direct per-class block includes to `document.cpp` (which constructs the block frames) and removes the dead `block_collections.h` include from `document.h`; deleting `document.{h,cpp}` gives `value.{h,cpp}` direct per-class includes for the stream classes it constructs.
5. Stale path comments naming `block_collections.{h,cpp}` or `document.{h,cpp}` (grep `parser/` and `states/` at implementation time) are updated when their source header pair is deleted; every new folder gets a `purpose.md`.
6. All remaining items in this plan are Atomic; this plan is terminal once the Land child is Refined.

## Land block collection and document bases

Lands the block mapping/sequence and document folder purposes and the five new bases (`BlockShapeProbeBase`, `BlockIndentedNodeBase`, `BlockCollectionFrameBase`, `BlockMappingEntryBase`, `DocumentMarkerProbeBase`). See `./LandBlockColAndDocBases/plan.md`.

## Move block sequence states

Move these three pairs into `states/blocks/sequence/`:

- `c_l_block_seq_entry` (derives from `BlockIndentedNodeBase`)
- `ns_l_compact_sequence` (derives from `BlockCollectionFrameBase`)
- `seq_space` (derives from `BlockShapeProbeBase`)

Add each `.cpp` to `src/components/protocols/yaml/CMakeLists.txt`, use direct includes for constructed children, and run the root gate after the folder is complete.

## Move explicit and implicit mapping states

Move these six pairs:

- `c_l_block_map_explicit_entry`, `c_l_block_map_explicit_key`, `l_block_map_explicit_value` into `states/blocks/mapping/explicit/` (the entry derives from `BlockMappingEntryBase`, the key and value from `BlockIndentedNodeBase`)
- `ns_l_block_map_implicit_entry`, `ns_s_block_map_implicit_key`, `c_l_block_map_implicit_value` into `states/blocks/mapping/implicit/` (the entry derives from `BlockMappingEntryBase`, the value from `BlockIndentedNodeBase`; `ns_s_block_map_implicit_key` keeps `BlockJsonKeyAhead` file-local)

Add each `.cpp` to `src/components/protocols/yaml/CMakeLists.txt`, use direct includes, and run the root gate after each subfolder group.

## Move mapping frame states and delete block collection source

Move these two pairs into `states/blocks/mapping/frame/`:

- `ns_l_block_map_entry`
- `ns_l_compact_mapping` (derives from `BlockCollectionFrameBase`)

Then delete:

- `src/components/protocols/yaml/parser/states/block_collections.h`
- `src/components/protocols/yaml/parser/states/block_collections.cpp`
- the `parser/states/block_collections.cpp` line in `src/components/protocols/yaml/CMakeLists.txt`
- the dead `block_collections.h` include from `src/components/protocols/yaml/parser/states/document.h`

Add the direct per-class block includes to `document.cpp`, update any stale path comments naming `block_collections.{h,cpp}`, and run the root gate. Required result: `Covered: 202/202`, exit `0`, with no fixture-count drift.

## Move document affix states

Move these five pairs into `states/document/affix/`:

- `l_document_prefix`
- `c_directives_end`
- `c_document_end` (derives from `DocumentMarkerProbeBase`)
- `l_document_suffix`
- `c_forbidden` (derives from `DocumentMarkerProbeBase`)

Add each `.cpp` to `src/components/protocols/yaml/CMakeLists.txt`, use direct includes, and run the root gate after the folder is complete.

## Move document stream states and delete document source

Move these five pairs into `states/document/stream/`:

- `l_bare_document`, `l_explicit_document`, `l_directive_document`, `l_any_document`
- `l_yaml_stream` (derives from `DocumentMarkerProbeBase`, keeps `PushDocSlot` file-local)

Then delete:

- `src/components/protocols/yaml/parser/states/document.h`
- `src/components/protocols/yaml/parser/states/document.cpp`
- the `parser/states/document.cpp` line in `src/components/protocols/yaml/CMakeLists.txt`

Give `states/value.{h,cpp}` direct per-class includes for the stream classes it constructs, update any stale path comments naming `document.{h,cpp}`, and run the root gate. Required result: `Covered: 202/202`, exit `0`, with no fixture-count drift.
