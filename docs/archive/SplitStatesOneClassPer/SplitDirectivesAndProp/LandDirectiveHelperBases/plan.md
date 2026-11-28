---
Type: Plan
Title: "Land directive helper bases"
Parent: "../plan.md"
Level: 2
Cursor: 2
Items:
  - Title: Add directive purposes and DirectiveVersionProbeBase source pair and CMake entry
    Status: Atomic
    Content:
  - Title: Run directive helper gate
    Status: Atomic
    Content:
---

# LandDirectiveHelperBases

Slug: `LandDirectiveHelperBases` - from "Land directive helper bases"; PascalCased to 24 chars.

## Goal

Land the directive version probe base and directive folder purposes before directive state classes move out of `directives.{h,cpp}`.

## Context

- `directives.cpp` contains `DecValueAt` and `VersionAt`, used by `ns_yaml_directive`, `ns_yaml_version`, and the `l_directive` phase machine.
- The planned helper class is `DirectiveVersionProbeBase` in `src/components/protocols/yaml/parser/states/base/`.
- `DirectiveVersionProbeBase` should derive from `CharRunProbeBase` because its scanning uses run-length behaviour already lifted there.
- Directive folders must get `purpose.md` before the move items add class pairs.
- The structure node has already moved `EContext` to `states/structure/context.h`; directive helpers and classes needing context must include that path directly.
- Verification gate remains:
  - `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug`
  - `cmake --build cmakebuild --target QORTestYAML --config Debug`
  - run `QORTestYAML.exe` from `cmakebuild/test/components/protocols/yaml/Debug`
  - green is `Covered: 202/202` and exit `0`.

## Decisions

1. This plan lands infrastructure only; it does not move directive state classes.
2. The only new directive base in this node is `DirectiveVersionProbeBase`.
3. `CommentUnit` in `directives.cpp` remains local for now; it may be reused against `CommentLineProbeBase` during the entry move only if the existing shape matches without behaviour drift.
4. All items are Atomic; the plan is terminal.

## Add directive purposes and DirectiveVersionProbeBase source pair and CMake entry

Create:

- `src/components/protocols/yaml/parser/states/directives/purpose.md`
- `src/components/protocols/yaml/parser/states/directives/entry/purpose.md`
- `src/components/protocols/yaml/parser/states/directives/yamlversion/purpose.md`
- `src/components/protocols/yaml/parser/states/directives/tagdirective/purpose.md`
- `src/components/protocols/yaml/parser/states/directives/tagprefix/purpose.md`
- `src/components/protocols/yaml/parser/states/base/directive_version_probe_base.h`
- `src/components/protocols/yaml/parser/states/base/directive_version_probe_base.cpp`

Add the `.cpp` file to `src/components/protocols/yaml/CMakeLists.txt`. Define `qor::protocols::yaml::DirectiveVersionProbeBase` with protected helpers for decimal value scanning and YAML version scanning, preserving current offsets, starvation handling, and `Serious` throws.

## Run directive helper gate

Regenerate and build because `src/components/protocols/yaml/CMakeLists.txt` changes:

- `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug`
- `cmake --build cmakebuild --target QORTestYAML --config Debug`
- run `QORTestYAML.exe` from `cmakebuild/test/components/protocols/yaml/Debug`

Required result: `Covered: 202/202`, exit `0`, with no fixture-count drift.
