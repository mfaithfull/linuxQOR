---
Type: Plan
Title: "Rebuild the component skeleton"
Parent: "../plan.md"
Level: 1
Cursor: 0
Items:
  - Title: Restore the module tree from HEAD
    Status: Atomic
    Content:
  - Title: Configure and build both test targets
    Status: Atomic
    Content:
  - Title: Run the baseline gates
    Status: Atomic
    Content:
---

# Rebuild the component skeleton

Slug: `RebuildComponentSkeleton` - from "Rebuild the component skeleton" (`the` dropped, PascalCased, 24 chars, at the cap). Siblings in `../plan.md`: `ExtendPeekAndYamlEnv`, `LandScalarLeaves`, `LandFlowCollections`, `LandBlockCollections`, `SwapInRootState`, `SweepFixturesToForty`. No collision.

## Goal

Put a buildable `qor_yaml` module plus its test app back on disk from git HEAD - baseline gates green - before any new streaming code is written.

## Context

Inherited from `../plan.md` (Level 0). Parent goal: strict full-grammar-conformant streaming YAML parser (one class per structural production) keeping the 40 original fixtures green plus a growing grammar-conformance suite, JSON green. Parent decisions that bind here: the reader pipeline (`yamlreader.h`) is fixed while `main.cpp`'s fixture table may later be extended; gates are fixed commands; the model/node plumbing is reused from HEAD (plus the one tag-field change in `ExtendPeekAndYamlEnv`); gates stay green from this item onward (D9). Sibling items in order: **this one**, then peek+YamlEnv, grammar foundation, flow grammar, block grammar, document layer, sweep.

State at chart time (21 Nov 2026): the working tree held a half-migrated module - `parser/env.{h,cpp}`, `parser/states/scalar.*`, `blockscalar.*`, `flow.*`, `block.h` new; `block.cpp` and the `value` swap missing; `CMakeLists.txt` still listing only the old sources. That state may or may not still exist. The module at git HEAD is the buffered Scanner that passes 40/40; the test app files `test/components/protocols/yaml/{main.cpp,yamlreader.h,CMakeLists.txt}` are tracked and expected unchanged.

## Decisions

Inherited from `../plan.md`'s `## Decisions` (1-10), not restated. Plan-local cut: three Atomic items - one restore (one `git checkout` over the folder), one build, one gate run - so the skeleton is proven, not assumed, before item 2 of the parent writes code against it.

## Restore the module tree from HEAD

Atomic: one command over one named artifact.

Units:
1. `git status --short -- src/components/protocols/yaml test/components/protocols/yaml` - record what exists and what is missing.
2. `git checkout HEAD -- src/components/protocols/yaml` (whole folder, restoring anything deleted or half-migrated; leftover new files like `parser/env.cpp` come back to HEAD shape or stay untracked-unused - either is fine, CMake decides what builds).
3. Confirm the expected shape: `src/components/protocols/yaml/{CMakeLists.txt,qor_yaml.cpp,yaml.cpp}`, `model/` (11 headers), `parser/{tokens.h,yamlparser.h}`, `parser/nodes/` (9 headers), `parser/states/{_1,_2,_3,_4}/...` with `_4/value.cpp` the buffered Scanner.

Stop condition: `git diff --stat HEAD -- src/components/protocols/yaml` prints nothing (no tracked deviation).

## Configure and build both test targets

Atomic: one build run.

Units:
1. If `cmakebuild` is absent or stale, configure as the repo normally does (existing `cmakebuild` cache if present).
2. `cmake --build cmakebuild --target QORTestJSON QORTestYAML --config Debug`.
3. On error, fix by restoring the offending file from HEAD too - never hand-patch model or test files.

Stop condition: grep of the build log for `"\\): error|fatal error|Build FAILED"` is empty and both `QORTestYAML.exe` and `QORTestJSON.exe` exist under `cmakebuild\test\...\Debug\`.

## Run the baseline gates

Atomic: two exec runs, both must pass before any parent child-plan starts writing.

Units:
1. From `cmakebuild\test\components\protocols\yaml\Debug` (cwd matters - fixture paths are relative): `.\QORTestYAML.exe` - record the `Covered: <N>/<M>` summary line (the prebuilt binary was re-measured 21 Nov 2026 at `Covered: 40/40`; prove it from a fresh build).
2. From `cmakebuild\test\components\formats\json\Debug`: `.\QORTestJSON.exe` with a raised timeout (~120-240s) - record exit code.

Stop condition: `Covered: 40/40` printed and JSON exit code 0. If not, the skeleton is not rebuilt - fix before closing this item (this is the item that verifies its own inputs for every later plan).
