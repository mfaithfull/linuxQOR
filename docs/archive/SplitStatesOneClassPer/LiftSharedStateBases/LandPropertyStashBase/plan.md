---
Type: Plan
Title: "Land the property stash base"
Parent: "../plan.md"
Level: 2
Cursor: 4
Items:
  - Title: Add PropertyStashBase source pair and CMake entry
    Status: Atomic
    Content:
  - Title: Convert flow collection frame stash users
    Status: Atomic
    Content:
  - Title: Convert block collection frame stash users
    Status: Atomic
    Content:
  - Title: Run QORTestYAML gate
    Status: Atomic
    Content:
---

# LandPropertyStashBase

Slug: `LandPropertyStashBase` - from "Land the property stash base"; `the` is dropped and the remainder is PascalCased to 21 chars.

## Goal

Introduce `PropertyStashBase` for the pending tag and anchor members that flow and block collection frames repeatedly stash and restore.

## Resume

All 4 items landed 23 Nov; plan complete. `states/base/property_stash_base.{h,cpp}` owns protected `m_pendingTag`/`m_pendingAnchor` plus `StashProps`/`RestoreProps` composing with `YamlEnv::m_props` (no property-application duplication). `c_flow_sequence`, `c_flow_mapping`, `ns_l_compact_sequence`, and `ns_l_compact_mapping` derive `PropertyStashBase`; their class-local pending members deleted; the four inline stash/restore pairs replaced by base calls. Gate green `Covered: 202/202` exit 0.

## Context

- `PropertyStashBase` is needed by both future flow-collection and block-collection grammar groups, so it lives under `src/components/protocols/yaml/parser/states/base/`.
- Existing duplication:
  - `src/components/protocols/yaml/parser/states/flow_collections.cpp` repeatedly stashes pending tag and anchor state around flow sequence and flow mapping frames.
  - `src/components/protocols/yaml/parser/states/block_collections.cpp` repeats the same pattern around block sequence and block mapping frames.
- `YamlEnv` in `src/components/protocols/yaml/parser/env.h` already owns property application and pending-property plumbing; the base must compose with it rather than reimplement property application.
- This base does not own pair nodes, capture slots, or child attachment. Those belong to `MapPairFrameBase`.
- Verification gate remains the root plan gate:
  - `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug`
  - `cmake --build cmakebuild --target QORTestYAML --config Debug`
  - run `QORTestYAML.exe` from `cmakebuild/test/components/protocols/yaml/Debug`
  - green is `Covered: 202/202` and exit `0`.

## Decisions

1. The base class is `PropertyStashBase`.
2. It owns only pending tag and anchor stash/restore state for collection frames.
3. It calls the existing `YamlEnv` property mechanism; it must not duplicate property application.
4. The stash/restore pair may be named `StashProps` and `RestoreProps` only if that preserves the current phase behaviour.
5. The plan is terminal; all implementation steps are Atomic.

## Add PropertyStashBase source pair and CMake entry

Create:

- `src/components/protocols/yaml/parser/states/base/property_stash_base.h`
- `src/components/protocols/yaml/parser/states/base/property_stash_base.cpp`

Add the `.cpp` file to `src/components/protocols/yaml/CMakeLists.txt`. Define `qor::protocols::yaml::PropertyStashBase` with protected pending tag and anchor members plus protected stash/restore helpers.

## Convert flow collection frame stash users

Update flow sequence and flow mapping frame classes in `src/components/protocols/yaml/parser/states/flow_collections.h` and `flow_collections.cpp` to use `PropertyStashBase`.

Remove class-local pending tag and anchor members only after the former stash/restore sites call the base helpers. Do not alter pair node creation, capture slots, close handling, or flow grammar decisions.

## Convert block collection frame stash users

Update block sequence and block mapping frame classes in `src/components/protocols/yaml/parser/states/block_collections.h` and `block_collections.cpp` to use `PropertyStashBase`.

Remove class-local pending tag and anchor members only after the former stash/restore sites call the base helpers. Do not alter indentation probes, block-entry branching, map-pair slot creation, or close handling in this item.

## Run QORTestYAML gate

Regenerate and build because `src/components/protocols/yaml/CMakeLists.txt` changes:

- `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug`
- `cmake --build cmakebuild --target QORTestYAML --config Debug`
- run `QORTestYAML.exe` from `cmakebuild/test/components/protocols/yaml/Debug`

Required result: `Covered: 202/202`, exit `0`, with no fixture-count drift.
