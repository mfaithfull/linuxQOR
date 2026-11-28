---
Type: Plan
Title: "Land flow collection bases"
Parent: "../plan.md"
Level: 2
Cursor: 5
Items:
  - Title: Add collection purposes and SeparateStartProbeBase source pair and CMake entry
    Status: Atomic
    Content:
  - Title: Add content and property-ahead probe bases and CMake entries
    Status: Atomic
    Content:
  - Title: Add entry chain and collection frame bases and CMake entries
    Status: Atomic
    Content:
  - Title: Add value chain and key entry frame bases and CMake entries
    Status: Atomic
    Content:
  - Title: Run flow collection helper gate
    Status: Atomic
    Content:
---

# LandFlowCollectionBases

Slug: `LandFlowCollectionBases` - from "Land flow collection bases"; PascalCased to 23 chars.

## Resume

All 5 items landed 23 Nov; plan complete. The seven flow collection bases are in place and compiled, unused until the class moves: `SeparateStartProbeBase`, `FlowContentStartProbeBase`, `FlowPropertyAheadProbeBase`, `FlowEntryChainBase`, `FlowCollectionFrameBase` (deriving over `PropertyStashBase`), and `FlowKeyEntryFrameBase` (deriving over `MapPairFrameBase`) in `states/base/`; `FlowValueChainBase` folder-local to `states/flow/mapping/entry/`. Purpose.md written for `states/flow/{alias,sequence,node,key,pair,mapping,mapping/entry}`. `ParserState`/`Parser` come into the yaml namespace via the `parser/tokens.h` using-directives, the established state-header import. The value-chain base .cpp temporarily includes `flow_collections.h` for `ns_flow_node`; swap to `states/flow/node/` when that folder lands. `PairAhead`/`NsPlainSafe` stay private in their single-user classes; `InFlowCtx` not lifted. Gate green `Covered: 202/202` exit 0 after each CMake change. Next: SplitFlowCollections items 1-6 move the 27 classes onto these bases.

## Goal

Land the shared flow collection probe, chain, frame, and pair-wrapper bases before any flow collection state class moves.

## Context

- `flow_collections.cpp` contains one large anonymous-namespace helper block used by the alias, sequence, node, key, pair, mapping, and mapping-entry classes.
- `PropertyStashBase` and `MapPairFrameBase` already exist from `LiftSharedStateBases`, but flow-specific collection patterns still repeat.
- The new bases are:
  - `SeparateStartProbeBase`
  - `FlowContentStartProbeBase`
  - `FlowPropertyAheadProbeBase`
  - `FlowEntryChainBase`
  - `FlowCollectionFrameBase`
  - `FlowValueChainBase`
  - `FlowKeyEntryFrameBase`
- `FlowValueChainBase` is folder-local to `states/flow/mapping/entry/` because both value-chain users land there.
- The remaining bases are cross-folder and live under `src/components/protocols/yaml/parser/states/base/`.
- Verification gate remains:
  - `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug`
  - `cmake --build cmakebuild --target QORTestYAML --config Debug`
  - run `QORTestYAML.exe` from `cmakebuild/test/components/protocols/yaml/Debug`
  - green is `Covered: 202/202` and exit `0`.

## Decisions

1. This plan lands infrastructure only; it does not move flow collection state classes.
2. Single-user helpers stay with their classes: `PairAhead` in `ns_flow_seq_entry.cpp`, `NsPlainSafe` in `c_ns_flow_map_separate_value.cpp`.
3. `InFlowCtx` is not lifted because it has only two users unless a later conversion gives it a third user.
4. `FlowCollectionFrameBase` must derive from or compose with `PropertyStashBase`.
5. `FlowKeyEntryFrameBase` must derive from or compose with `MapPairFrameBase`.
6. All items are Atomic; the plan is terminal.

## Add collection purposes and SeparateStartProbeBase source pair and CMake entry

Create:

- `src/components/protocols/yaml/parser/states/flow/alias/purpose.md`
- `src/components/protocols/yaml/parser/states/flow/sequence/purpose.md`
- `src/components/protocols/yaml/parser/states/flow/node/purpose.md`
- `src/components/protocols/yaml/parser/states/flow/key/purpose.md`
- `src/components/protocols/yaml/parser/states/flow/pair/purpose.md`
- `src/components/protocols/yaml/parser/states/flow/mapping/purpose.md`
- `src/components/protocols/yaml/parser/states/flow/mapping/entry/purpose.md`
- `src/components/protocols/yaml/parser/states/base/separate_start_probe_base.h`
- `src/components/protocols/yaml/parser/states/base/separate_start_probe_base.cpp`

Add the `.cpp` file to `src/components/protocols/yaml/CMakeLists.txt`. Define `qor::protocols::yaml::SeparateStartProbeBase` with the protected `StartsSeparate` probe, preserving white-only key-context rules and comment/break handling.

## Add content and property-ahead probe bases and CMake entries

Create:

- `src/components/protocols/yaml/parser/states/base/flow_content_start_probe_base.h`
- `src/components/protocols/yaml/parser/states/base/flow_content_start_probe_base.cpp`
- `src/components/protocols/yaml/parser/states/base/flow_property_ahead_probe_base.h`
- `src/components/protocols/yaml/parser/states/base/flow_property_ahead_probe_base.cpp`

Add both `.cpp` files to `src/components/protocols/yaml/CMakeLists.txt`. Define:

- `FlowContentStartProbeBase` for `JsonStartAt` and `PropertiesStartAt`.
- `FlowPropertyAheadProbeBase` for the bounded property-token skip and `ImplicitEntryBranch`.

Both must compose with existing property probes and must not alter anchor/tag lookahead offsets.

## Add entry chain and collection frame bases and CMake entries

Create:

- `src/components/protocols/yaml/parser/states/base/flow_entry_chain_base.h`
- `src/components/protocols/yaml/parser/states/base/flow_entry_chain_base.cpp`
- `src/components/protocols/yaml/parser/states/base/flow_collection_frame_base.h`
- `src/components/protocols/yaml/parser/states/base/flow_collection_frame_base.cpp`

Add both `.cpp` files to `src/components/protocols/yaml/CMakeLists.txt`. Define:

- `FlowEntryChainBase` for the repeated sequence/map entry loop with close-predicate and entry-construction hooks.
- `FlowCollectionFrameBase` for open indicator, stash, entries, close, null-container guard, restore, wrap, and attach handling, deriving over `PropertyStashBase`.

## Add value chain and key entry frame bases and CMake entries

Create:

- `src/components/protocols/yaml/parser/states/flow/mapping/entry/flow_value_chain_base.h`
- `src/components/protocols/yaml/parser/states/flow/mapping/entry/flow_value_chain_base.cpp`
- `src/components/protocols/yaml/parser/states/base/flow_key_entry_frame_base.h`
- `src/components/protocols/yaml/parser/states/base/flow_key_entry_frame_base.cpp`

Add both `.cpp` files to `src/components/protocols/yaml/CMakeLists.txt`. Define:

- `FlowValueChainBase` as the folder-local base for separate-value and adjacent-value tails.
- `FlowKeyEntryFrameBase` as the shared key-entry pair wrapper over `MapPairFrameBase`, covering value-slot, capture-slot, key child, `PopSlot`, `SetKey(PairKeyText(...))`, value child, and final slot pop.

## Run flow collection helper gate

Regenerate and build because `src/components/protocols/yaml/CMakeLists.txt` changes:

- `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug`
- `cmake --build cmakebuild --target QORTestYAML --config Debug`
- run `QORTestYAML.exe` from `cmakebuild/test/components/protocols/yaml/Debug`

Required result: `Covered: 202/202`, exit `0`, with no fixture-count drift.
