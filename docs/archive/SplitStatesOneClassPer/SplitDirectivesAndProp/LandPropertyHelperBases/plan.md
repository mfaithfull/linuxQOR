---
Type: Plan
Title: "Land property helper bases"
Parent: "../plan.md"
Level: 2
Cursor: 3
Items:
  - Title: Add property purposes and AnchorPropertyProbeBase source pair and CMake entry
    Status: Atomic
    Content:
  - Title: Add TagPropertyProbeBase source pair and CMake entry
    Status: Atomic
    Content:
  - Title: Run property helper gate
    Status: Atomic
    Content:
---

# LandPropertyHelperBases

Slug: `LandPropertyHelperBases` - from "Land property helper bases"; PascalCased to 23 chars.

## Goal

Land the anchor and tag property probe bases before property state classes move out of `tagprops.{h,cpp}`.

## Context

- `tagprops.cpp` contains anchor peeking, tag-handle table resolution, shorthand tag scanning, and three-alternative tag-property dispatch.
- `TagHandleProbeBase` owns tag-handle shape and namespace suffix scanning, but it does not own full shorthand tag resolution or tag-property alternative dispatch.
- `AnchorPropertyProbeBase` should own `PeekAnchorAt` behaviour and live in `states/properties/` because it is shared by the anchor and tag property subfolders within the same grammar group.
- `TagPropertyProbeBase` should own `ShorthandTagAt`, `PeekTagAt`, and tag-handle resolution behaviour and live in `states/properties/tag/` because its users land there.
- The anchor character validation already assigned to `TagHandleProbeBase` must be reused; do not duplicate it in `AnchorPropertyProbeBase`.
- `ProbeSeparateToProperty` is single-user and stays in `c_ns_properties.cpp`.
- Verification gate remains:
  - `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug`
  - `cmake --build cmakebuild --target QORTestYAML --config Debug`
  - run `QORTestYAML.exe` from `cmakebuild/test/components/protocols/yaml/Debug`
  - green is `Covered: 202/202` and exit `0`.

## Decisions

1. This plan lands infrastructure only; it does not move property state classes.
2. The property probe bases are `AnchorPropertyProbeBase` and `TagPropertyProbeBase`.
3. `TagPropertyProbeBase` derives from `TagHandleProbeBase` and composes with it, rather than copying tag-handle shape scanning.
4. `AnchorPropertyProbeBase` may derive from or compose with `CharRunProbeBase` and `TagHandleProbeBase`, whichever provides the existing character validation without duplicating it.
5. All items are Atomic; the plan is terminal.

## Add property purposes and AnchorPropertyProbeBase source pair and CMake entry

Create:

- `src/components/protocols/yaml/parser/states/properties/purpose.md`
- `src/components/protocols/yaml/parser/states/properties/anchor/purpose.md`
- `src/components/protocols/yaml/parser/states/properties/tag/purpose.md`
- `src/components/protocols/yaml/parser/states/properties/anchor_property_probe_base.h`
- `src/components/protocols/yaml/parser/states/properties/anchor_property_probe_base.cpp`

Add the `.cpp` file to `src/components/protocols/yaml/CMakeLists.txt`. Define `qor::protocols::yaml::AnchorPropertyProbeBase` with protected anchor-peeking helpers that preserve current property order and offset semantics.

## Add TagPropertyProbeBase source pair and CMake entry

Create:

- `src/components/protocols/yaml/parser/states/properties/tag/tag_property_probe_base.h`
- `src/components/protocols/yaml/parser/states/properties/tag/tag_property_probe_base.cpp`

Add the `.cpp` file to `src/components/protocols/yaml/CMakeLists.txt`. Define `qor::protocols::yaml::TagPropertyProbeBase` deriving from `TagHandleProbeBase`, with protected helpers for verbatim tag scanning, shorthand tag scanning, non-specific tag scanning, and handle-table resolution.

## Run property helper gate

Regenerate and build because `src/components/protocols/yaml/CMakeLists.txt` changes:

- `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug`
- `cmake --build cmakebuild --target QORTestYAML --config Debug`
- run `QORTestYAML.exe` from `cmakebuild/test/components/protocols/yaml/Debug`

Required result: `Covered: 202/202`, exit `0`, with no fixture-count drift.
