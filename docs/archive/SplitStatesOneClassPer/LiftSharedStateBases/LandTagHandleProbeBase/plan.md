---
Type: Plan
Title: "Land the tag-handle probe base"
Parent: "../plan.md"
Level: 2
Cursor: 4
Items:
  - Title: Add TagHandleProbeBase source pair and CMake entry
    Status: Atomic
    Content:
  - Title: Convert directive tag users and delete local TagHandleAt
    Status: Atomic
    Content:
  - Title: Convert tag property users and delete local TagHandleAt
    Status: Atomic
    Content:
  - Title: Run QORTestYAML gate
    Status: Atomic
    Content:
---

# LandTagHandleProbeBase

Slug: `LandTagHandleProbeBase` - from "Land the tag-handle probe base"; `the` is dropped and the remainder is PascalCased to 22 chars.

## Goal

Introduce `TagHandleProbeBase` as the shared tag-handle scanner above `CharRunProbeBase`, then remove duplicated tag-handle and namespace suffix logic from directive and tag property translation units.

## Resume

Items 1-4 landed 23 Nov 2026: item 1 `base/tag_handle_probe_base.{h,cpp}` (`TagHandleProbeBase : CharRunProbeBase`, protected static `TagHandleAt`) with the `CMakeLists.txt` entry and `purpose.md` row; item 2 directive users (`l_directive`/`ns_tag_directive`/`c_tag_handle` derive `TagHandleProbeBase`; the TU-local `DirectiveProbes::TagHandleAt` deleted, call sites resolve through the base); item 3 tag property users (`PropertyProbes` derives `TagHandleProbeBase`; the TU-local copy deleted; `ShorthandTagAt` resolves through the base); item 4 gate green `Covered: 202/202` exit 0. Note for future gates: `QORTestYAML.exe` resolves fixture paths relative to its own directory - run it with the exe directory as the working directory. Plan complete.

## Context

- `TagHandleProbeBase` is needed by both future directive and property grammar groups, so it lives under `src/components/protocols/yaml/parser/states/base/`.
- It derives from `CharRunProbeBase`, whose `RunLenAt` helper is already landed by `./LandCharRunProbeBase/plan.md`.
- Existing duplication:
  - `src/components/protocols/yaml/parser/states/directives.cpp` contains tag-handle scanning used by tag directives.
  - `src/components/protocols/yaml/parser/states/tagprops.cpp` contains a near-copy of the same tag-handle scanning used by tag properties.
  - Namespace URI and ns-tag suffix scanning is also repeated around those tag-handle helpers.
- Verification gate remains the root plan gate:
  - `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug`
  - `cmake --build cmakebuild --target QORTestYAML --config Debug`
  - run `QORTestYAML.exe` from `cmakebuild/test/components/protocols/yaml/Debug`
  - green is `Covered: 202/202` and exit `0`.

## Decisions

1. The base class is `TagHandleProbeBase`, not a helper header.
2. It provides tag-handle shape matching and the namespace URI / ns-tag suffix scanning that both directive and property tag users need.
3. It may reuse `CharRunProbeBase::RunLenAt`; it must not duplicate run-length scanning again.
4. Local anonymous-namespace tag-handle helpers are deleted only after all users in that source group call the base.
5. The plan is terminal; all implementation steps are Atomic.

## Add TagHandleProbeBase source pair and CMake entry

Create:

- `src/components/protocols/yaml/parser/states/base/tag_handle_probe_base.h`
- `src/components/protocols/yaml/parser/states/base/tag_handle_probe_base.cpp`

Add the `.cpp` file to `src/components/protocols/yaml/CMakeLists.txt`. Define `qor::protocols::yaml::TagHandleProbeBase` deriving from `CharRunProbeBase`. The base owns protected tag-handle helpers and namespace suffix helpers only; no state class moves occur in this item.

## Convert directive tag users and delete local TagHandleAt

Update tag-directive state classes in `src/components/protocols/yaml/parser/states/directives.cpp`, and `directives.h` where declarations require it, to use `TagHandleProbeBase` as the shared source for handle matching and namespace suffix scanning.

Remove the TU-local tag-handle helper from `directives.cpp` only after every former call site resolves through the base. Do not change grammar decisions, offsets, or accepted tag-handle shapes.

## Convert tag property users and delete local TagHandleAt

Update tag property state classes in `src/components/protocols/yaml/parser/states/tagprops.cpp`, and `tagprops.h` where declarations require it, to use the same `TagHandleProbeBase` helpers.

Remove the TU-local tag-handle helper from `tagprops.cpp` only after every former call site resolves through the base. Leave anchor-only helpers alone unless they are already shared by both directive and property tag users.

## Run QORTestYAML gate

Regenerate and build because `src/components/protocols/yaml/CMakeLists.txt` changes:

- `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug`
- `cmake --build cmakebuild --target QORTestYAML --config Debug`
- run `QORTestYAML.exe` from `cmakebuild/test/components/protocols/yaml/Debug`

Required result: `Covered: 202/202`, exit `0`, with no fixture-count drift.
