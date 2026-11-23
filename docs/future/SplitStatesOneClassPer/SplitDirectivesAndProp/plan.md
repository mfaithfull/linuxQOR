---
Type: Plan
Title: "Split the directive and property states"
Parent: "../plan.md"
Level: 1
Cursor: 6
Items:
  - Title: Land directive helper bases
    Status: Refined
    Content: ./LandDirectiveHelperBases/plan.md
  - Title: Land property helper bases
    Status: Refined
    Content: ./LandPropertyHelperBases/plan.md
  - Title: Move directive entry and version states
    Status: Atomic
    Content:
  - Title: Move directive tag states
    Status: Atomic
    Content:
  - Title: Move property states
    Status: Atomic
    Content:
  - Title: Delete directive and property sources and run final gate
    Status: Atomic
    Content:
---

# SplitDirectivesAndProp

Slug: `SplitDirectivesAndProp` - from "Split the directive and property states"; `the` is dropped and the remainder is PascalCased to 22 chars.

## Resume

All 6 items landed 23 Nov; plan complete. `directives.{h,cpp}` and `tagprops.{h,cpp}` deleted and removed from `CMakeLists.txt`; the 14 directive classes now sit in `states/directives/entry/` (4), `directives/yamlversion/` (2), `directives/tagdirective/` (5), `directives/tagprefix/` (3), and the 8 property classes in `states/properties/anchor/` (3) and `properties/tag/` (5, plus folder-local `TagPropertyProbeBase`). Helper bases landed first: `DirectiveVersionProbeBase` in `states/base/`, `AnchorPropertyProbeBase` in `states/properties/`, `TagPropertyProbeBase` folder-local in `properties/tag/`. Gate green `Covered: 202/202` exit 0 after each folder. Next in the root plan: `SplitFlowScalarStates`.

## Goal

Move the 14 directive state classes and 8 property state classes out of `directives.{h,cpp}` and `tagprops.{h,cpp}` into grammar subfolders after landing their directive and property helper bases.

## Context

Inherited from `docs/future/SplitStatesOneClassPer/plan.md`:

- `LiftSharedStateBases` and `SplitStructureStates` are planned first; both `states/base/` and `states/structure/context.h` exist by this node.
- Decision 1: one class per `.h` and per `.cpp`; every `.cpp` is listed in `src/components/protocols/yaml/CMakeLists.txt`.
- Decision 2: shared probe machinery belongs in intermediate base classes, not helper headers.
- Decision 3: direct per-class includes, no umbrella or index headers.
- Decision 4: at most seven class pairs per folder.
- Decision 5: verify after each subfolder group with the root gate:
  - `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug`
  - `cmake --build cmakebuild --target QORTestYAML --config Debug`
  - run `QORTestYAML.exe` from `cmakebuild/test/components/protocols/yaml/Debug`
  - green is `Covered: 202/202` and exit `0`.
- Decision 8: behaviour is frozen.

Measured split:

| source | subfolder | pairs | classes |
|---|---|---:|---|
| `directives` | `states/directives/entry/` | 4 | `l_directive`, `ns_reserved_directive`, `ns_directive_name`, `ns_directive_parameter` |
| `directives` | `states/directives/yamlversion/` | 2 | `ns_yaml_directive`, `ns_yaml_version` |
| `directives` | `states/directives/tagdirective/` | 5 | `ns_tag_directive`, `c_tag_handle`, `c_primary_tag_handle`, `c_secondary_tag_handle`, `c_named_tag_handle` |
| `directives` | `states/directives/tagprefix/` | 3 | `ns_tag_prefix`, `c_ns_local_tag_prefix`, `ns_global_tag_prefix` |
| `tagprops` | `states/properties/anchor/` | 3 | `ns_anchor_char`, `ns_anchor_name`, `c_ns_anchor_property` |
| `tagprops` | `states/properties/tag/` | 5 | `c_non_specific_tag`, `c_verbatim_tag`, `c_ns_shorthand_tag`, `c_ns_tag_property`, `c_ns_properties` |

Additional helper machinery:

- Directive `DecValueAt` and `VersionAt` are duplicated between `l_directive` phase handling and YAML-version classes.
- Property `PeekAnchorAt`, `ShorthandTagAt`, `PeekTagAt`, and tag-handle table resolution are not fully covered by `TagHandleProbeBase`.
- `CommentUnit` in `directives.cpp` is single-user but similar to the structure comment probe; it may be reused only if the existing `CommentLineProbeBase` shape matches without behaviour drift.
- `ProbeSeparateToProperty` in `tagprops.cpp` is single-user and should stay in `c_ns_properties.cpp`.

## Decisions

1. `c_ns_properties` lands in `states/properties/tag/`, matching the parent plan's two-subfolder shape and keeping the shared tag probe base folder-local.
2. Directive helper bases land before directive class moves; property helper bases land before property class moves.
3. Move items are grouped for max seven plan items: entry plus yaml-version, tag-directive plus tag-prefix, and all property states.
4. `l_directive` and `c_ns_properties` are the only classes constructed outside their own TU; their consumers need direct includes at construction sites.
5. Deleting `directives.{h,cpp}` and `tagprops.{h,cpp}` is one final gate item because both source headers are fully vacated only after all moves land.

## Land directive helper bases

Lands the directive version probe base and directive folder purposes before directive classes move. See `./LandDirectiveHelperBases/plan.md`.

## Land property helper bases

Lands the anchor and tag property probe bases before property classes move. See `./LandPropertyHelperBases/plan.md`.

## Move directive entry and version states

Move these six pairs:

- `l_directive`
- `ns_reserved_directive`
- `ns_directive_name`
- `ns_directive_parameter`
- `ns_yaml_directive`
- `ns_yaml_version`

Place the first four in `src/components/protocols/yaml/parser/states/directives/entry/` and the last two in `src/components/protocols/yaml/parser/states/directives/yamlversion/`.

Add each `.cpp` to `src/components/protocols/yaml/CMakeLists.txt`, create any missing folder purposes, use direct includes, and run the root gate after each subfolder group.

## Move directive tag states

Move these eight pairs:

- `ns_tag_directive`
- `c_tag_handle`
- `c_primary_tag_handle`
- `c_secondary_tag_handle`
- `c_named_tag_handle`
- `ns_tag_prefix`
- `c_ns_local_tag_prefix`
- `ns_global_tag_prefix`

Place the first five in `states/directives/tagdirective/` and the last three in `states/directives/tagprefix/`.

Add each `.cpp` to `src/components/protocols/yaml/CMakeLists.txt`, create any missing folder purposes, use direct includes, and run the root gate after each subfolder group.

## Move property states

Move these eight pairs:

- `ns_anchor_char`
- `ns_anchor_name`
- `c_ns_anchor_property`
- `c_non_specific_tag`
- `c_verbatim_tag`
- `c_ns_shorthand_tag`
- `c_ns_tag_property`
- `c_ns_properties`

Place the first three in `states/properties/anchor/` and the last five in `states/properties/tag/`.

Add each `.cpp` to `src/components/protocols/yaml/CMakeLists.txt`, create any missing folder purposes, use direct includes, and run the root gate after each subfolder group.

## Delete directive and property sources and run final gate

Delete:

- `src/components/protocols/yaml/parser/states/directives.h`
- `src/components/protocols/yaml/parser/states/directives.cpp`
- `src/components/protocols/yaml/parser/states/tagprops.h`
- `src/components/protocols/yaml/parser/states/tagprops.cpp`
- the `parser/states/directives.cpp` and `parser/states/tagprops.cpp` lines in `src/components/protocols/yaml/CMakeLists.txt`

Regenerate the build and rerun the root gate from the `QORTestYAML` Debug directory. Required result: `Covered: 202/202`, exit `0`, with no fixture-count drift.
