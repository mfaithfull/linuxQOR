---
Type: Plan
Title: "Land the indent shape probe base"
Parent: "../plan.md"
Level: 2
Cursor: 4
Items:
  - Title: Add IndentShapeProbeBase source pair and CMake entry
    Status: Atomic
    Content:
  - Title: Convert document users and remove shared indent probes
    Status: Atomic
    Content:
  - Title: Convert block collection users and remove shared indent probes
    Status: Atomic
    Content:
  - Title: Run QORTestYAML gate
    Status: Atomic
    Content:
---

# LandIndentShapeProbeBase

Slug: `LandIndentShapeProbeBase` - from "Land the indent shape probe base"; `the` is dropped and the remainder is PascalCased to 24 chars.

## Goal

Introduce `IndentShapeProbeBase` for the block indentation and map-entry shape probes shared by document and block-collection frame classes.

## Resume

All 4 items landed 23 Nov; plan complete. `states/base/indent_shape_probe_base.{h,cpp}` owns protected statics `ScanIndent`, `MapEntryAt`, and the reconciled `PropsOnlyLineAt` (the two copies were functionally identical; the charclass-predicate form was kept). `l_bare_document`, `ns_l_compact_sequence`, `seq_space`, and `ns_l_compact_mapping` derive `ParserState, IndentShapeProbeBase`; the TU-local composite free probes in block_collections moved into `CollectionProbes : IndentShapeProbeBase`; all TU-local `ScanIndent`/`MapEntryAt`/`PropsOnlyLine*` copies deleted; `DotsMarkerAt` left document-only. Gate green `Covered: 202/202` exit 0.

## Context

- `IndentShapeProbeBase` is needed by both future document and block-collection grammar groups, so it lives under `src/components/protocols/yaml/parser/states/base/`.
- Existing duplication:
  - `src/components/protocols/yaml/parser/states/document.cpp` and `block_collections.cpp` contain equivalent `ScanIndent` helpers.
  - Both contain equivalent `MapEntryAt` helpers.
  - `document.cpp` has a props-only-line probe and `block_collections.cpp` has a similar props-only-line-ahead probe with a slightly different offset convention.
- `DotsMarkerAt` is currently document-specific and is not lifted unless implementation finds a second user.
- The base must not change indentation decisions, stream/document marker handling, or block-collection attach decisions.
- Verification gate remains the root plan gate:
  - `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug`
  - `cmake --build cmakebuild --target QORTestYAML --config Debug`
  - run `QORTestYAML.exe` from `cmakebuild/test/components/protocols/yaml/Debug`
  - green is `Covered: 202/202` and exit `0`.

## Decisions

1. The base class is `IndentShapeProbeBase`.
2. It owns `ScanIndent`, `MapEntryAt`, and a reconciled props-only-line probe.
3. The two offset conventions in `document.cpp` and `block_collections.cpp` are reconciled by an explicit offset parameter or two thin protected overloads, not by changing call-site offsets.
4. Document-only helpers remain in document classes unless a second user appears.
5. The plan is terminal; all implementation steps are Atomic.

## Add IndentShapeProbeBase source pair and CMake entry

Create:

- `src/components/protocols/yaml/parser/states/base/indent_shape_probe_base.h`
- `src/components/protocols/yaml/parser/states/base/indent_shape_probe_base.cpp`

Add the `.cpp` file to `src/components/protocols/yaml/CMakeLists.txt`. Define `qor::protocols::yaml::IndentShapeProbeBase` with protected block-shape probes only.

## Convert document users and remove shared indent probes

Update document and stream frame classes in `src/components/protocols/yaml/parser/states/document.h` and `document.cpp` to derive from or include `IndentShapeProbeBase` through the appropriate document base chain.

Move the document `ScanIndent`, `MapEntryAt`, and props-only-line probe usage to the base. Remove the corresponding TU-local helpers only after every document call site uses the base. Leave `DotsMarkerAt` in place unless it is now shared.

## Convert block collection users and remove shared indent probes

Update block sequence and block mapping frame classes in `src/components/protocols/yaml/parser/states/block_collections.h` and `block_collections.cpp` to use `IndentShapeProbeBase`.

Move the block-collection `ScanIndent`, `MapEntryAt`, and props-only-line-ahead probe usage to the base. Remove the corresponding TU-local helpers only after every block-collection call site uses the base. Do not move pair/capture slot plumbing in this plan.

## Run QORTestYAML gate

Regenerate and build because `src/components/protocols/yaml/CMakeLists.txt` changes:

- `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug`
- `cmake --build cmakebuild --target QORTestYAML --config Debug`
- run `QORTestYAML.exe` from `cmakebuild/test/components/protocols/yaml/Debug`

Required result: `Covered: 202/202`, exit `0`, with no fixture-count drift.
