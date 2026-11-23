---
Type: Plan
Title: "Land the char-run probe base"
Parent: "../plan.md"
Level: 2
Cursor: 5
Items:
  - Title: Add CharRunProbeBase folder purpose, source pair, and CMake entry
    Status: Atomic
    Content:
  - Title: Convert directive users and delete local RunLenAt
    Status: Atomic
    Content:
  - Title: Convert tag property users and delete local RunLenAt
    Status: Atomic
    Content:
  - Title: Fold foundational ConsumeWhiteRun into the base
    Status: Atomic
    Content:
  - Title: Run QORTestYAML gate
    Status: Atomic
    Content:
---

# LandCharRunProbeBase

Slug: `LandCharRunProbeBase` - from "Land the char-run probe base"; `the` is dropped and the remainder is PascalCased to 20 chars.

## Goal

Introduce `CharRunProbeBase` as the first shared YAML state base, move all existing duplicated run-length and white-run helpers into it, and keep `QORTestYAML` green before the next shared base is landed.

## Resume

Items 1-5 landed 23 Nov 2026: item 1 `parser/states/base/` with `purpose.md`, `char_run_probe_base.{h,cpp}` and the `CMakeLists.txt` entry; item 2 directive users (10 classes derive `ParserState, CharRunProbeBase`; `TagHandleAt`/`DecValueAt`/`VersionAt` now statics of TU-local `DirectiveProbes : CharRunProbeBase`; local `RunLenAt` deleted); item 3 tag property users (`ns_anchor_name`/`c_verbatim_tag` derive; five composite probes now statics of TU-local `PropertyProbes : CharRunProbeBase`; local `RunLenAt` deleted); item 4 foundational users (`s_line_prefix`, `s_flow_line_prefix`, `l_empty`, `s_flow_folded`, `s_separate_in_line`, `s_separate` derive; `ConsumeWhiteRun` now a base protected static; `SeparateLinesPhase` now a static of TU-local `FoundationalProbes : CharRunProbeBase`; local `WsRunLen` and `ConsumeWhiteRun` deleted); item 5 gate green `Covered: 202/202` exit 0. Plan complete.

## Context

Inherited from `docs/future/SplitStatesOneClassPer/plan.md` and `docs/future/SplitStatesOneClassPer/LiftSharedStateBases/plan.md`:

- Bases used by two or more future grammar folders live under `src/components/protocols/yaml/parser/states/base/`.
- A base is landed by adding its `.h`/`.cpp` pair, adding the `.cpp` to `src/components/protocols/yaml/CMakeLists.txt`, removing `final` from the future base and derived classes as needed, converting only existing shared helpers to protected base members or functions, and deleting each vacated shared anonymous-namespace helper only after no user remains.
- This base is needed by directive classes, tag property classes, and foundational whitespace-consuming classes, so it must be cross-folder under `parser/states/base/`.
- Existing duplication:
  - `src/components/protocols/yaml/parser/states/directives.cpp` has a local `RunLenAt`.
  - `src/components/protocols/yaml/parser/states/tagprops.cpp` has a near-copy of the same `RunLenAt`.
  - `src/components/protocols/yaml/parser/states/foundational.cpp` has `ConsumeWhiteRun`, a thin white-run scan variant.
- Existing conventions still apply: BSL header first, guard is `QOR_PP_H_` plus the src-root-relative path upper-cased, `#endif//<guard>` with no space, `.cpp` starts with `"src/configuration/configuration.h"`, and comments remain at most two lines.
- Verification gate after each CMake-visible step:
  - `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug`
  - `cmake --build cmakebuild --target QORTestYAML --config Debug`
  - run `QORTestYAML.exe` from `cmakebuild/test/components/protocols/yaml/Debug`
  - green is `Covered: 202/202` and exit `0`.

## Decisions

1. The base is named `CharRunProbeBase` and lives in `src/components/protocols/yaml/parser/states/base/`.
2. The base owns only run-length scanning and whitespace-run scanning; tag-handle semantics stay in the later `TagHandleProbeBase`.
3. Helper conversion is mechanical and behaviour-preserving: no predicate, offset, bounds, or consume semantics may change.
4. Each vacated anonymous-namespace helper is deleted only after all call sites in that source group use the base.
5. All five items are Atomic and terminal; no folder or class move happens in this plan.

## Add CharRunProbeBase folder purpose, source pair, and CMake entry

Create:

- `src/components/protocols/yaml/parser/states/base/purpose.md`
- `src/components/protocols/yaml/parser/states/base/char_run_probe_base.h`
- `src/components/protocols/yaml/parser/states/base/char_run_probe_base.cpp`

Add the `.cpp` file to `src/components/protocols/yaml/CMakeLists.txt`.

The header defines `qor::protocols::yaml::CharRunProbeBase` with protected helpers for the run scanner and white-run scanner. The `.cpp` may initially be mostly inline or small helper bodies, but the CMake entry is required because the pair follows the one-class-per-file source model.

## Convert directive users and delete local RunLenAt

Update the classes in `src/components/protocols/yaml/parser/states/directives.cpp` and, where declarations require it, `src/components/protocols/yaml/parser/states/directives.h` to derive from `CharRunProbeBase` through the appropriate directive-state chain.

Remove the local anonymous-namespace `RunLenAt` from `src/components/protocols/yaml/parser/states/directives.cpp` only after its call sites resolve to the base helper. Do not convert tag-handle helpers yet; this item only removes the run scanner duplication.

## Convert tag property users and delete local RunLenAt

Update the classes in `src/components/protocols/yaml/parser/states/tagprops.cpp` and, where declarations require it, `src/components/protocols/yaml/parser/states/tagprops.h` to derive from `CharRunProbeBase` through the property-state chain.

Remove the local anonymous-namespace `RunLenAt` from `src/components/protocols/yaml/parser/states/tagprops.cpp` only after its call sites resolve to the base helper. Tag-handle matching stays unchanged.

## Fold foundational ConsumeWhiteRun into the base

Move the foundational white-run helper in `src/components/protocols/yaml/parser/states/foundational.cpp` into `CharRunProbeBase` as a protected helper, preserving the current predicate and consume semantics.

Update foundational classes that used `ConsumeWhiteRun` to inherit it instead of calling the TU-local anonymous helper. Delete the vacated `ConsumeWhiteRun` helper only after no call site remains.

## Run QORTestYAML gate

Regenerate and build because `src/components/protocols/yaml/CMakeLists.txt` changes:

- `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug`
- `cmake --build cmakebuild --target QORTestYAML --config Debug`
- run `QORTestYAML.exe` from `cmakebuild/test/components/protocols/yaml/Debug`

Required result: `Covered: 202/202`, exit `0`, with no fixture-count drift.
