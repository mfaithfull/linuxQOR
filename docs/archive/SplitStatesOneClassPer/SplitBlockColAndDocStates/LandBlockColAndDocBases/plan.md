---
Type: Plan
Title: "Land block collection and document bases"
Parent: "../plan.md"
Level: 2
Cursor: 4
Items:
  - Title: Add block folder purposes and shape and indented node bases and CMake entries
    Status: Atomic
    Content:
  - Title: Add collection frame and mapping entry bases and CMake entries
    Status: Atomic
    Content:
  - Title: Add document purposes and marker probe base and CMake entry
    Status: Atomic
    Content:
  - Title: Run block collection and document helper gate
    Status: Atomic
    Content:
---

# LandBlockColAndDocBases

Slug: `LandBlockColAndDocBases` - from "Land block collection and document bases"; `and` is kept, `collection` and `document` are abbreviated to fit the 24-char cap alongside the parent slug.

## Resume

All 4 items landed 23 Nov; plan complete. `purpose.md` written for `states/blocks/{sequence/,mapping/,mapping/{frame,explicit,implicit}}/` and `states/document/{,affix/,stream/}`. Bases in place and compiled, unused until the class moves: `BlockShapeProbeBase` over `IndentShapeProbeBase` (`DashShapeAt`), `BlockIndentedNodeBase` over it (`ESameKind`/`ENextKind`, `m_kind`/`m_sp`/`m_folded`, `SameLineProbe`, `NextLineProbe`, `PropertyStartAt`, `PropsLineEnds`), `BlockCollectionFrameBase` over `PropertyStashBase` + `BlockShapeProbeBase` (`FrameLineProbe`: the shared sibling-loop doc-marker/indent/column compare and close codes), `BlockMappingEntryBase` over `MapPairFrameBase` (+ `IndentShapeProbeBase` for the `ScanIndent` its verbatim `ExplicitValueAhead` needs; owns `m_map` and the shared `FinishEntry` slot pop), and `DocumentMarkerProbeBase` (`DotsMarkerAt`) in `states/base/`. `final` dropped on `c_l_block_seq_entry`, `seq_space`, `ns_l_compact_sequence`, `ns_l_compact_mapping`, `c_l_block_map_explicit_entry`, `c_l_block_map_explicit_key`, `l_block_map_explicit_value`, `ns_l_block_map_implicit_entry`, `c_l_block_map_implicit_value`, `c_document_end`, `c_forbidden`, `l_yaml_stream`. The `block_collections.cpp`/`document.cpp` anon helper blocks stay until their last user moves (Decision 8: behaviour frozen). Gate green `Covered: 202/202` exit 0. Next: SplitBlockColAndDocStates move item 2 (sequence folder).

## Goal

Land the block sequence/mapping and document folder purposes and the five shared block-collection and document bases before any block collection or document state class moves.

## Context

- Inherited from `docs/future/SplitStatesOneClassPer/SplitBlockColAndDocStates/plan.md`: the base set is `BlockShapeProbeBase`, `BlockIndentedNodeBase`, `BlockCollectionFrameBase`, `BlockMappingEntryBase`, `DocumentMarkerProbeBase`; all are cross-folder so they live under `src/components/protocols/yaml/parser/states/base/`.
- Already available before this node: `IndentShapeProbeBase` (owns `ScanIndent`, `MapEntryAt`, props-only-line probe), `PropertyStashBase` (`m_pendingTag`/`m_pendingAnchor` + stash/restore), `MapPairFrameBase` (pair/capture refs, `PairKeyText`, `StartPair`), and the earlier grammar folders' classes.
- Source of the shared machinery: `block_collections.cpp` anonymous namespace lines 25-440 (`ESameKind`/`ENextKind`, `ScanIndent`, `DashShapeAt`, `MapEntryAt`, `PropsOnlyLineAhead`, `SameLineProbe`, `NextLineProbe`, `PropertyStartAt`, `PropsLineEnds`, `BlockJsonKeyAhead`, `PairKeyText`, `ExplicitValueAhead`) and `document.cpp` lines 30-174 (`DotsMarkerAt`, `ScanIndent`, `MapEntryAt`, `PropsOnlyLineAt`, `PushDocSlot`).
- LiftSharedStateBases Decision 2 pattern: add the base `.h`/`.cpp` pair, add the `.cpp` to `src/components/protocols/yaml/CMakeLists.txt`, remove `final` from the classes that will derive, convert only the shared helpers to protected base members, and leave the source TUs' anonymous-namespace blocks in place (they are deleted by the move items once no user remains).
- Decision 8: behaviour is frozen; bases copy the existing helper bodies verbatim.
- Verification gate:
  - `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug`
  - `cmake --build cmakebuild --target QORTestYAML --config Debug`
  - run `QORTestYAML.exe` from `cmakebuild/test/components/protocols/yaml/Debug`
  - green is `Covered: 202/202` and exit `0`.

## Decisions

1. This plan lands infrastructure only; it does not move block collection or document state classes.
2. The new bases are exactly the five named in the parent Context; `BlockJsonKeyAhead` and `PushDocSlot` are not lifted (single users, stay file-local at move time).
3. `BlockIndentedNodeBase` owns `ESameKind`, `ENextKind`, `SameLineProbe`, `NextLineProbe`, `PropertyStartAt`, `PropsLineEnds`, and the `m_kind`/`m_sp`/`m_folded` tuple; it derives from `BlockShapeProbeBase`, which owns `DashShapeAt` and the frame line-shape probes over `IndentShapeProbeBase`.
4. `BlockCollectionFrameBase` derives from `PropertyStashBase`; `BlockMappingEntryBase` derives from `MapPairFrameBase` and owns `ExplicitValueAhead` plus the pair/capture member wiring.
5. All items are Atomic; the plan is terminal.

## Add block folder purposes and shape and indented node bases and CMake entries

Create:

- `src/components/protocols/yaml/parser/states/blocks/sequence/purpose.md`
- `src/components/protocols/yaml/parser/states/blocks/mapping/purpose.md`
- `src/components/protocols/yaml/parser/states/blocks/mapping/frame/purpose.md`
- `src/components/protocols/yaml/parser/states/blocks/mapping/explicit/purpose.md`
- `src/components/protocols/yaml/parser/states/blocks/mapping/implicit/purpose.md`
- `src/components/protocols/yaml/parser/states/base/block_shape_probe_base.h`
- `src/components/protocols/yaml/parser/states/base/block_shape_probe_base.cpp`
- `src/components/protocols/yaml/parser/states/base/block_indented_node_base.h`
- `src/components/protocols/yaml/parser/states/base/block_indented_node_base.cpp`

Add both `.cpp` files to `src/components/protocols/yaml/CMakeLists.txt`. Define `BlockShapeProbeBase` over `IndentShapeProbeBase` with protected `DashShapeAt` and the frame line-shape probes, and `BlockIndentedNodeBase` deriving from it with the absorbed `s-l+block-indented` probe machinery per Decision 3. Remove `final` from the classes the parent plan will derive: `c_l_block_seq_entry`, `c_l_block_map_explicit_key`, `l_block_map_explicit_value`, `c_l_block_map_implicit_value`, `seq_space`.

## Add collection frame and mapping entry bases and CMake entries

Create:

- `src/components/protocols/yaml/parser/states/base/block_collection_frame_base.h`
- `src/components/protocols/yaml/parser/states/base/block_collection_frame_base.cpp`
- `src/components/protocols/yaml/parser/states/base/block_mapping_entry_base.h`
- `src/components/protocols/yaml/parser/states/base/block_mapping_entry_base.cpp`

Add both `.cpp` files to `src/components/protocols/yaml/CMakeLists.txt`. Define:

- `BlockCollectionFrameBase` deriving from `PropertyStashBase` and `BlockShapeProbeBase` for the shared frame open, pending-props capture/restore, indent compare, and close conditions of `ns_l_compact_sequence` and `ns_l_compact_mapping`.
- `BlockMappingEntryBase` deriving from `MapPairFrameBase` for the pair/capture members, `ExplicitValueAhead`, and the entry finish of `c_l_block_map_explicit_entry` and `ns_l_block_map_implicit_entry`.

Remove `final` from those four classes as needed.

## Add document purposes and marker probe base and CMake entry

Create:

- `src/components/protocols/yaml/parser/states/document/purpose.md`
- `src/components/protocols/yaml/parser/states/document/affix/purpose.md`
- `src/components/protocols/yaml/parser/states/document/stream/purpose.md`
- `src/components/protocols/yaml/parser/states/base/document_marker_probe_base.h`
- `src/components/protocols/yaml/parser/states/base/document_marker_probe_base.cpp`

Add the `.cpp` to `src/components/protocols/yaml/CMakeLists.txt`. Define `DocumentMarkerProbeBase` with a protected `DotsMarkerAt` copied verbatim from `document.cpp`. Remove `final` from `c_document_end`, `c_forbidden`, and `l_yaml_stream`.

## Run block collection and document helper gate

Regenerate and build because `src/components/protocols/yaml/CMakeLists.txt` changes:

- `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug`
- `cmake --build cmakebuild --target QORTestYAML --config Debug`
- run `QORTestYAML.exe` from `cmakebuild/test/components/protocols/yaml/Debug`

Required result: `Covered: 202/202`, exit `0`, with no fixture-count drift.
