---
Type: Plan
Title: "Land the map pair frame base"
Parent: "../plan.md"
Level: 2
Cursor: 4
Items:
  - Title: Add MapPairFrameBase source pair and CMake entry
    Status: Atomic
    Content:
  - Title: Convert flow mapping pair frame users
    Status: Atomic
    Content:
  - Title: Convert block mapping pair frame users
    Status: Atomic
    Content:
  - Title: Run QORTestYAML gate
    Status: Atomic
    Content:
---

# LandMapPairFrameBase

Slug: `LandMapPairFrameBase` - from "Land the map pair frame base"; `the` is dropped and the remainder is PascalCased to 20 chars.

## Goal

Introduce `MapPairFrameBase` for the pair/capture slot creation and map-pair plumbing repeated by flow mapping entries and block mapping entries.

## Resume

All 4 items landed 23 Nov; plan complete. `states/base/map_pair_frame_base.{h,cpp}` owns protected `m_pair`/`m_capture` refs plus static `PairKeyText`, `StartPair`, `SetPairKeyFromCapture`, and `PushPairSlot`. Flow users converted (`ns_flow_map_explicit_entry`, `ns_flow_map_yaml_key_entry`, `c_ns_flow_map_empty_key_entry`, `c_ns_flow_map_json_key_entry`, `ns_flow_pair_yaml_key_entry`, `c_ns_flow_pair_json_key_entry` derive; local pair/capture refs and key-text helper deleted). Block users converted (`c_l_block_map_explicit_entry`, `ns_l_block_map_implicit_entry` derive; local refs, local `PairKeyText`, and the now-unused `model/string.h`/`model/number.h` includes deleted in both collection TUs). Slot-stack discipline unchanged. Gate green `Covered: 202/202` exit 0.

## Context

- `MapPairFrameBase` is needed by both future flow-collection and block-collection grammar groups, so it lives under `src/components/protocols/yaml/parser/states/base/`.
- Existing duplication:
  - `src/components/protocols/yaml/parser/states/flow_collections.cpp` and `block_collections.cpp` both create a pair node, a capture node, and a map-pair slot, then set the pair key through duplicated text extraction helpers.
  - `PairKeyText` appears as a duplicated local helper across the flow and block collection TUs.
  - Pair creation appears again in flow pair/key/value classes and block map entry classes.
- The base must not duplicate pending-property stash behaviour; that belongs to `PropertyStashBase`.
- Pair/capture plumbing must preserve the existing slot-stack discipline and pending map-pair attach path in `YamlEnv`.
- Verification gate remains the root plan gate:
  - `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug`
  - `cmake --build cmakebuild --target QORTestYAML --config Debug`
  - run `QORTestYAML.exe` from `cmakebuild/test/components/protocols/yaml/Debug`
  - green is `Covered: 202/202` and exit `0`.

## Decisions

1. The base class is `MapPairFrameBase`.
2. It owns pair reference, capture reference, key-text extraction, and a protected `StartPair` helper for pair/capture/map-pair slot creation.
3. Flow mapping entry classes convert before block mapping entry classes to keep the flow pair path stable first.
4. Existing pending-property members stay in `PropertyStashBase` when a class needs both stash and pair-frame behaviour.
5. The plan is terminal; all implementation steps are Atomic.

## Add MapPairFrameBase source pair and CMake entry

Create:

- `src/components/protocols/yaml/parser/states/base/map_pair_frame_base.h`
- `src/components/protocols/yaml/parser/states/base/map_pair_frame_base.cpp`

Add the `.cpp` file to `src/components/protocols/yaml/CMakeLists.txt`. Define `qor::protocols::yaml::MapPairFrameBase` with protected pair/capture plumbing helpers. If a class needs both property stashing and pair plumbing, it should derive through a concrete collection base that combines the two bases rather than copying members.

## Convert flow mapping pair frame users

Update flow pair, key, and mapping-entry classes in `src/components/protocols/yaml/parser/states/flow_collections.h` and `flow_collections.cpp` to use `MapPairFrameBase`.

Move `PairKeyText` and the flow pair/capture/map-pair slot creation sites to the base. Remove duplicated local helpers and members only after all flow call sites use the base. Do not change flow comma, colon, close, empty-key, or pending-property handling.

## Convert block mapping pair frame users

Update block map entry classes in `src/components/protocols/yaml/parser/states/block_collections.h` and `block_collections.cpp` to use `MapPairFrameBase`.

Move `PairKeyText` and the block pair/capture/map-pair slot creation sites to the base. Remove duplicated local helpers and members only after all block call sites use the base. Do not change indentation branching, explicit entry handling, implicit entry handling, or close handling in this item.

## Run QORTestYAML gate

Regenerate and build because `src/components/protocols/yaml/CMakeLists.txt` changes:

- `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug`
- `cmake --build cmakebuild --target QORTestYAML --config Debug`
- run `QORTestYAML.exe` from `cmakebuild/test/components/protocols/yaml/Debug`

Required result: `Covered: 202/202`, exit `0`, with no fixture-count drift.
