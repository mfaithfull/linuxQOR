---
Type: Plan
Title: "Split the flow collection states"
Parent: "../plan.md"
Level: 1
Cursor: 7
Items:
  - Title: Land flow collection bases
    Status: Refined
    Content: ./LandFlowCollectionBases/plan.md
  - Title: Move alias and sequence states
    Status: Atomic
    Content:
  - Title: Move flow node states
    Status: Atomic
    Content:
  - Title: Move key and pair states
    Status: Atomic
    Content:
  - Title: Move mapping states
    Status: Atomic
    Content:
  - Title: Move mapping entry states
    Status: Atomic
    Content:
  - Title: Delete flow collections source and run final gate
    Status: Atomic
    Content:
---

# SplitFlowCollections

Slug: `SplitFlowCollections` - from "Split the flow collection states"; `the` is dropped and the remainder is PascalCased to 18 chars.

## Resume

All 6 items landed 23 Nov; plan complete. `flow_collections.{h,cpp}` deleted and removed from `CMakeLists.txt`; the 27 classes now sit in `states/flow/alias/` (1), `flow/sequence/` (4), `flow/node/` (6), `flow/key/` (2), `flow/pair/` (4), `flow/mapping/` (4), `flow/mapping/entry/` (6). `PairAhead` stayed private in `ns_flow_seq_entry.cpp`; `NsPlainSafe` stayed in `c_ns_flow_map_separate_value.cpp`; `InFlowCtx` not lifted. The dead `flow_collections.h` include is gone from `block_collections.h` (only prose comments reference the old TU name). Gate green `Covered: 202/202` exit 0 (re-verified 23 Nov). Next in the root plan: `SplitBlockScalarStates`.

## Goal

Move the 27 flow collection state classes out of `flow_collections.{h,cpp}` into flow alias, sequence, node, key, pair, and mapping folders after landing the flow-specific collection bases.

## Context

Inherited from `docs/future/SplitStatesOneClassPer/plan.md`:

- `LiftSharedStateBases`, `SplitStructureStates`, `SplitDirectivesAndProp`, and `SplitFlowScalarStates` are planned first.
- `PropertyStashBase`, `MapPairFrameBase`, `PlainSafeProbeBase`, `structure/context.h`, structure separator classes, flow empty classes, flow quoted scalars, and property tag classes are available before this node.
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
| `states/flow/alias/` | 1 | `c_ns_alias_node` |
| `states/flow/sequence/` | 4 | `in_flow`, `c_flow_sequence`, `ns_s_flow_seq_entries`, `ns_flow_seq_entry` |
| `states/flow/node/` | 6 | `ns_flow_yaml_content`, `c_flow_json_content`, `ns_flow_content`, `ns_flow_yaml_node`, `c_flow_json_node`, `ns_flow_node` |
| `states/flow/key/` | 2 | `ns_s_implicit_yaml_key`, `c_s_implicit_json_key` |
| `states/flow/pair/` | 4 | `ns_flow_pair`, `ns_flow_pair_entry`, `ns_flow_pair_yaml_key_entry`, `c_ns_flow_pair_json_key_entry` |
| `states/flow/mapping/` | 4 | `c_flow_mapping`, `ns_s_flow_map_entries`, `ns_flow_map_entry`, `ns_flow_map_explicit_entry` |
| `states/flow/mapping/entry/` | 6 | `ns_flow_map_implicit_entry`, `ns_flow_map_yaml_key_entry`, `c_ns_flow_map_empty_key_entry`, `c_ns_flow_map_separate_value`, `c_ns_flow_map_json_key_entry`, `c_ns_flow_map_adjacent_value` |

Additional flow collection helpers:

- `StartsSeparate` has many users across every planned folder and needs `SeparateStartProbeBase`.
- `JsonStartAt` and `PropertiesStartAt` need `FlowContentStartProbeBase`.
- `ImplicitEntryBranch` plus its duplicated property-token skip needs `FlowPropertyAheadProbeBase`.
- `ns_s_flow_seq_entries` and `ns_s_flow_map_entries` need `FlowEntryChainBase`.
- `c_flow_sequence` and `c_flow_mapping` need `FlowCollectionFrameBase` above `PropertyStashBase`.
- `c_ns_flow_map_separate_value` and `c_ns_flow_map_adjacent_value` need folder-local `FlowValueChainBase`.
- The repeated key-entry pair wrapper needs `FlowKeyEntryFrameBase` above `MapPairFrameBase`.

## Decisions

1. Flow collection helper bases land before flow collection class moves.
2. Move groups are paired to keep this plan under seven items while keeping every destination folder under seven class pairs.
3. `PairAhead` and `NsPlainSafe` stay private to their single-user classes; their reusable property-skip segment composes from `FlowPropertyAheadProbeBase`.
4. `FlowCollectionFrameBase` must be landed after `PropertyStashBase` so the collection frames do not undergo two separate final-removal passes.
5. The final source deletion item also removes the dead `flow_collections.h` include from `block_collections.h`.

## Land flow collection bases

Lands flow collection folder purposes and the new collection probe, chain, frame, and pair wrapper bases. See `./LandFlowCollectionBases/plan.md`.

## Move alias and sequence states

Move these five pairs:

- `c_ns_alias_node`
- `in_flow`
- `c_flow_sequence`
- `ns_s_flow_seq_entries`
- `ns_flow_seq_entry`

Place `c_ns_alias_node` in `states/flow/alias/` and the remaining four in `states/flow/sequence/`.

Add each `.cpp` to `src/components/protocols/yaml/CMakeLists.txt`, create missing folder purposes, use direct includes for constructed children, and run the root gate after each subfolder group.

## Move flow node states

Move these six pairs into `states/flow/node/`:

- `ns_flow_yaml_content`
- `c_flow_json_content`
- `ns_flow_content`
- `ns_flow_yaml_node`
- `c_flow_json_node`
- `ns_flow_node`

Add each `.cpp` to `src/components/protocols/yaml/CMakeLists.txt`, create any missing folder purposes, use direct includes, and run the root gate after the folder is complete.

## Move key and pair states

Move these six pairs:

- `ns_s_implicit_yaml_key`
- `c_s_implicit_json_key`
- `ns_flow_pair`
- `ns_flow_pair_entry`
- `ns_flow_pair_yaml_key_entry`
- `c_ns_flow_pair_json_key_entry`

Place the first two in `states/flow/key/` and the remaining four in `states/flow/pair/`.

Add each `.cpp` to `src/components/protocols/yaml/CMakeLists.txt`, create missing folder purposes, use direct includes, and run the root gate after each subfolder group.

## Move mapping states

Move these four pairs into `states/flow/mapping/`:

- `c_flow_mapping`
- `ns_s_flow_map_entries`
- `ns_flow_map_entry`
- `ns_flow_map_explicit_entry`

Add each `.cpp` to `src/components/protocols/yaml/CMakeLists.txt`, create any missing folder purposes, use direct includes, and run the root gate after the folder is complete.

## Move mapping entry states

Move these six pairs into `states/flow/mapping/entry/`:

- `ns_flow_map_implicit_entry`
- `ns_flow_map_yaml_key_entry`
- `c_ns_flow_map_empty_key_entry`
- `c_ns_flow_map_separate_value`
- `c_ns_flow_map_json_key_entry`
- `c_ns_flow_map_adjacent_value`

Add each `.cpp` to `src/components/protocols/yaml/CMakeLists.txt`, create the folder purpose if missing, use direct includes, and run the root gate after the folder is complete.

## Delete flow collections source and run final gate

Delete:

- `src/components/protocols/yaml/parser/states/flow_collections.h`
- `src/components/protocols/yaml/parser/states/flow_collections.cpp`
- the `parser/states/flow_collections.cpp` line in `src/components/protocols/yaml/CMakeLists.txt`
- the dead `flow_collections.h` include from `src/components/protocols/yaml/parser/states/block_collections.h`

Give consumer `.cpp` files direct per-class includes, especially `block_collections.cpp` and `document.cpp`, then run the root gate. Required result: `Covered: 202/202`, exit `0`, with no fixture-count drift.
