---
Type: Plan
Title: "Lift the shared state bases"
Parent: "../plan.md"
Level: 1
Cursor: 7
Items:
  - Title: Land the char-run probe base
    Status: Refined
    Content: ./LandCharRunProbeBase/plan.md
  - Title: Land the tag-handle probe base
    Status: Refined
    Content: ./LandTagHandleProbeBase/plan.md
  - Title: Land the text accumulator base
    Status: Refined
    Content: ./LandTextAccumulatorBase/plan.md
  - Title: Land the double escape base
    Status: Refined
    Content: ./LandDoubleEscapeBase/plan.md
  - Title: Land the indent shape probe base
    Status: Refined
    Content: ./LandIndentShapeProbeBase/plan.md
  - Title: Land the property stash base
    Status: Refined
    Content: ./LandPropertyStashBase/plan.md
  - Title: Land the map pair frame base
    Status: Refined
    Content: ./LandMapPairFrameBase/plan.md
---

# LiftSharedStateBases

Slug: `LiftSharedStateBases` - from "Lift the shared state bases"; `the` is dropped and the remainder is PascalCased to 20 chars.

## Goal

Replace the duplicated anonymous-namespace probe, stash, accumulator, and slot-plumbing machinery in the existing YAML state translation units with named intermediate base classes before the state classes start moving.

## Resume

All 7 child items landed 23 Nov; plan complete. Bases in place: `CharRunProbeBase`, `TagHandleProbeBase`, `TextAccumulatorBase`, `DoubleEscapeFrameBase`, `IndentShapeProbeBase`, `PropertyStashBase`, `MapPairFrameBase` (see each child plan's Resume). Gate green `Covered: 202/202` exit 0 after each landing. Next in the root plan: `SplitStructureStates`.

## Context

Inherited from `docs/future/SplitStatesOneClassPer/plan.md`:

- Root goal: land all remaining YAML parser state classes in one-class-per-file grammar folders with rule-of-seven subdivision and `QORTestYAML` at `Covered: 202/202` after every subfolder.
- Decision 1: one class per `.h` and per `.cpp`; every `.cpp` is listed in `src/components/protocols/yaml/CMakeLists.txt`.
- Decision 2: shared probe machinery belongs in intermediate base classes, not helper headers; a shared anonymous-namespace block is deleted only after every user derives from the base that provides it.
- Decision 3: direct per-class includes, no umbrella or index headers.
- Decision 5: after CMake-visible changes, run `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug`, `cmake --build cmakebuild --target QORTestYAML --config Debug`, then run `QORTestYAML.exe` from `cmakebuild/test/components/protocols/yaml/Debug`; green is `Covered: 202/202` and exit `0`.
- Decision 8: behaviour is frozen; this plan lifts shared machinery without changing grammar decisions, phases, or attaches.

Measured duplication to remove:

- `src/components/protocols/yaml/parser/states/directives.cpp` and `tagprops.cpp` each contain a local `RunLenAt` run-length scanner.
- `src/components/protocols/yaml/parser/states/foundational.cpp` has `ConsumeWhiteRun`, a thin run-scan variant.
- `src/components/protocols/yaml/parser/states/directives.cpp` and `tagprops.cpp` each contain near-identical tag-handle scanning, including `TagHandleAt` and namespace URI/tag suffix scanning.
- `src/components/protocols/yaml/parser/states/block_collections.cpp` and `document.cpp` share block indent and map-entry shape probes: `ScanIndent`, `MapEntryAt`, and a props-only-line probe.
- `src/components/protocols/yaml/parser/states/flow_collections.cpp` and `block_collections.cpp` repeat pending tag/anchor stash and restore around flow/block collection frames.
- `src/components/protocols/yaml/parser/states/flow_collections.cpp` and `block_collections.cpp` repeat pair/capture slot creation, `PairKeyText`, and map-pair plumbing.
- `src/components/protocols/yaml/parser/states/flow_quoted.h`, `flow_quoted.cpp`, `block_scalars.h`, and `block_scalars.cpp` repeat scalar text accumulation and blank/fold-text append behaviour.
- `src/components/protocols/yaml/parser/states/flow_quoted.h` repeats the double-quoted escape decoder tuple `m_state`, `m_hexNeed`, `m_hexGot`, and `m_hex` across six classes.

Ordering:

- All bases must land before the later folder splits so each moved class already sits on the base that provides its shared behaviour.
- The tag-handle base depends on the char-run base.
- The double-escape frame base depends on the text accumulator base.
- The map pair frame base should follow the property stash base when the same collection frame classes need both changes.

## Decisions

1. Bases used by two or more future grammar folders live under `src/components/protocols/yaml/parser/states/base/`; bases used by one future grammar folder live in that folder.
2. A new base is introduced by adding its `.h`/`.cpp` pair, adding the `.cpp` to `src/components/protocols/yaml/CMakeLists.txt`, removing `final` from the future base and derived classes as needed, converting only existing shared helpers to protected base members/functions, deleting each vacated shared anonymous-namespace helper only after no user remains, and rerunning the root verification gate.
3. The first pass accepts these base classes only:
   - `CharRunProbeBase`
   - `TagHandleProbeBase`
   - `TextAccumulatorBase`
   - `DoubleEscapeFrameBase`
   - `IndentShapeProbeBase`
   - `PropertyStashBase`
   - `MapPairFrameBase`
4. `FlowEntryChainBase`, comment-only probes, and similar two-class loop similarities are not lifted in this pass unless implementation exposes a third user; they are deferred to the corresponding split plan.
5. Base placement is an implementation detail only if it matches the existing rule: cross-folder bases under `parser/states/base/`, folder-local bases in the folder where their users will land.

## Land the char-run probe base

Create `CharRunProbeBase` to own run-length scanning that currently appears as duplicated local helpers in `directives.cpp` and `tagprops.cpp`, plus the white-run variant in `foundational.cpp`.

Candidate files:

- `src/components/protocols/yaml/parser/states/base/char_run_probe_base.h`
- `src/components/protocols/yaml/parser/states/base/char_run_probe_base.cpp`

Candidate protected members or statics:

- `RunLenAt`
- `WsRunLen`
- `ConsumeWhiteRun`

Candidate users:

- directive scan classes in `src/components/protocols/yaml/parser/states/directives.cpp`
- anchor/tag property classes in `src/components/protocols/yaml/parser/states/tagprops.cpp`
- foundational whitespace-consuming classes once their shared white-run helper is migrated

Delete each local `RunLenAt` only after its call sites inherit the base. Gate after CMake regeneration and the root verification command sequence.

## Land the tag-handle probe base

Create `TagHandleProbeBase` deriving from `CharRunProbeBase`. It should own tag-handle shape matching and namespace URI/tag suffix scanning that is currently duplicated between `directives.cpp` and `tagprops.cpp`.

Candidate files:

- `src/components/protocols/yaml/parser/states/base/tag_handle_probe_base.h`
- `src/components/protocols/yaml/parser/states/base/tag_handle_probe_base.cpp`

Candidate protected helpers:

- `TagHandleAt`
- anchor-character validation
- namespace URI and ns-tag suffix scanning used by tag directives and tag properties

Candidate users:

- tag directive classes in `src/components/protocols/yaml/parser/states/directives.cpp`
- tag property classes in `src/components/protocols/yaml/parser/states/tagprops.cpp`

Do not move document-only `DotsMarkerAt` or block-only map probes here; those belong to `IndentShapeProbeBase` or stay with their document/block users. Gate after CMake regeneration and the root verification command sequence.

## Land the text accumulator base

Create `TextAccumulatorBase` for scalar text ownership and blank/fold append behaviour. This base should be landed before any flow-scalar or block-scalar split so scalar classes do not copy `m_text` append logic into each new file.

Candidate files:

- `src/components/protocols/yaml/parser/states/base/text_accumulator_base.h`
- `src/components/protocols/yaml/parser/states/base/text_accumulator_base.cpp`

Candidate protected members or helpers:

- `m_text`
- `m_blanks`
- a protected fold-text append helper equivalent to the existing `AppendFoldText` behaviour: append a space when no blanks occurred, otherwise append one newline per blank line.

Candidate users:

- double-quoted and single-quoted character and break classes in `src/components/protocols/yaml/parser/states/flow_quoted.{h,cpp}`
- plain scalar next-line and break classes in `src/components/protocols/yaml/parser/states/flow_quoted.{h,cpp}`
- literal, folded, blank-line, and next-line classes in `src/components/protocols/yaml/parser/states/block_scalars.{h,cpp}`

Keep scalar grammar decisions and phase sequencing unchanged. Gate after CMake regeneration and the root verification command sequence.

## Land the double escape base

Create `DoubleEscapeFrameBase` for the six double-quoted character/break classes that repeat the decoder tuple `m_state`, `m_hexNeed`, `m_hexGot`, and `m_hex` and pass that tuple into the existing escape decode helpers.

Candidate files:

- `src/components/protocols/yaml/parser/states/flow/quoted/double/double_escape_frame_base.h`
- `src/components/protocols/yaml/parser/states/flow/quoted/double/double_escape_frame_base.cpp`

Placement caveat: the final `double` folder may not exist before `SplitFlowScalarStates`; if folder creation is deferred, place the base in the current flow-quoted area or a provisional folder and let the later split move it with its users. The plan's binding rule is one base per class and one base `.cpp` in `CMakeLists.txt`.

Candidate protected members or helpers:

- `m_state`
- `m_hexNeed`
- `m_hexGot`
- `m_hex`
- a protected `DecodeStep` wrapper around the existing `TryDoubleChar` / `DoubleRun` escape decoder

Derivation: derive from `TextAccumulatorBase` because every double-quoted escape class also carries text accumulation. Gate after CMake regeneration and the root verification command sequence.

## Land the indent shape probe base

Create `IndentShapeProbeBase` for block indentation and block-entry shape probes duplicated between `document.cpp` and `block_collections.cpp`.

Candidate files:

- `src/components/protocols/yaml/parser/states/base/indent_shape_probe_base.h`
- `src/components/protocols/yaml/parser/states/base/indent_shape_probe_base.cpp`

Candidate protected helpers:

- `ScanIndent`
- `MapEntryAt`
- a props-only-line probe reconciling `PropsOnlyLineAt` in `document.cpp` with `PropsOnlyLineAhead` in `block_collections.cpp`

Candidate users:

- document and stream frame classes in `src/components/protocols/yaml/parser/states/document.{h,cpp}`
- block sequence and block mapping frame classes in `src/components/protocols/yaml/parser/states/block_collections.{h,cpp}`

Leave `DotsMarkerAt` document-only unless implementation finds a second user. Gate after CMake regeneration and the root verification command sequence.

## Land the property stash base

Create `PropertyStashBase` for pending tag and anchor members that collection frame classes currently stash and restore manually.

Candidate files:

- `src/components/protocols/yaml/parser/states/base/property_stash_base.h`
- `src/components/protocols/yaml/parser/states/base/property_stash_base.cpp`

Candidate protected members or helpers:

- `m_pendingTag`
- `m_pendingAnchor`
- `StashProps`
- `RestoreProps`

Candidate users:

- `c_flow_sequence` and `c_flow_mapping` classes in `src/components/protocols/yaml/parser/states/flow_collections.{h,cpp}`
- block sequence and block mapping frame classes in `src/components/protocols/yaml/parser/states/block_collections.{h,cpp}` that stash pending properties before children and restore them on close

This must compose against the existing `YamlEnv` property mechanism in `src/components/protocols/yaml/parser/env.h`; do not reimplement property application. Gate after CMake regeneration and the root verification command sequence.

## Land the map pair frame base

Create `MapPairFrameBase` for pair/capture slot creation and map-pair plumbing repeated by flow mapping entries and block mapping entries.

Candidate files:

- `src/components/protocols/yaml/parser/states/base/map_pair_frame_base.h`
- `src/components/protocols/yaml/parser/states/base/map_pair_frame_base.cpp`

Candidate protected members or helpers:

- pair node reference
- capture reference
- `PairKeyText`
- `StartPair` for creating a pair node, capture, and map-pair slot push
- key-set helper for `PairKeyText` call sites

Candidate users:

- flow pair, key, and mapping-entry classes in `src/components/protocols/yaml/parser/states/flow_collections.{h,cpp}`
- block map entry classes in `src/components/protocols/yaml/parser/states/block_collections.{h,cpp}`

Land this after `PropertyStashBase` where the same mapping-entry classes need both stash members and pair plumbing, to avoid two separate `final`-removal passes over the same classes. Gate after CMake regeneration and the root verification command sequence.
