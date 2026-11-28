---
Type: Plan
Title: "Split the flow scalar states"
Parent: "../plan.md"
Level: 1
Cursor: 7
Items:
  - Title: Land flow helper bases
    Status: Refined
    Content: ./LandFlowHelperBases/plan.md
  - Title: Move empty and escape states
    Status: Atomic
    Content:
  - Title: Move double quoted states
    Status: Atomic
    Content:
  - Title: Move single quoted states
    Status: Atomic
    Content:
  - Title: Move flow scalar dispatch states
    Status: Atomic
    Content:
  - Title: Move plain safe states
    Status: Atomic
    Content:
  - Title: Move plain line states and delete flow quoted source
    Status: Atomic
    Content:
---

# SplitFlowScalarStates

Slug: `SplitFlowScalarStates` - from "Split the flow scalar states"; `the` is dropped and the remainder is PascalCased to 19 chars.

## Resume

All 7 items landed 23 Nov; plan complete. `flow_quoted.{h,cpp}` deleted and removed from `CMakeLists.txt`; its 31 classes now sit in `states/flow/empty/` (2), `states/flow/quoted/escape/` (4), `states/flow/quoted/double/` (5), `states/flow/quoted/single/` (6 + folder-local `SingleQuotedFrameBase`), `states/flow/quoted/scalar/` (4), `states/flow/plain/safe/` (5), `states/flow/plain/line/` (5). All anon helpers deleted: fold/blank/verbatim helpers on `FlowLineFoldProbeBase`, plain-safe guards and run on `PlainSafeProbeBase`, `PlainContinuesNextLine` kept as a private static of `ns_plain_multi_line`. Dead `flow_quoted.h` includes removed from `flow_collections.h` and `block_collections.h`; `flow_collections.cpp` gained direct scalar/plain includes. Gate green `Covered: 202/202` exit 0 after each folder. Next in the root plan: `SplitFlowCollections`.

## Goal

Move the 31 flow scalar state classes out of `flow_quoted.{h,cpp}` into flow scalar grammar folders after landing the flow run, fold, plain-safe, and double-escape bases those classes need.

## Context

Inherited from `docs/future/SplitStatesOneClassPer/plan.md`:

- `LiftSharedStateBases`, `SplitStructureStates`, and `SplitDirectivesAndProp` are planned first.
- `EContext`, structure linebreak classes, `CharRunProbeBase`, `TextAccumulatorBase`, `DoubleEscapeFrameBase`, `BlankLineProbeBase`, and `ExactSpaceRunBase` are available before this node.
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

| subfolder | pairs | classes |
|---|---:|---|
| `states/flow/empty/` | 2 | `e_scalar`, `e_node` |
| `states/flow/quoted/escape/` | 4 | `nb_double_char`, `ns_double_char`, `s_double_escaped`, `c_quoted_quote` |
| `states/flow/quoted/double/` | 5 | `nb_double_one_line`, `nb_ns_double_in_line`, `nb_double_multi_line`, `s_double_break`, `s_double_next_line` |
| `states/flow/quoted/single/` | 6 | `nb_single_char`, `ns_single_char`, `nb_single_one_line`, `nb_ns_single_in_line`, `nb_single_multi_line`, `s_single_next_line` |
| `states/flow/quoted/scalar/` | 4 | `c_double_quoted`, `c_single_quoted`, `nb_double_text`, `nb_single_text` |
| `states/flow/plain/safe/` | 5 | `ns_plain_first`, `ns_plain_safe_out`, `ns_plain_safe_in`, `ns_plain_safe`, `ns_plain_char` |
| `states/flow/plain/line/` | 5 | `nb_ns_plain_in_line`, `ns_plain_one_line`, `s_ns_plain_next_line`, `ns_plain_multi_line`, `ns_plain` |

Shared helper machinery in `flow_quoted.cpp`:

- `BlankLineAt`, `CommitBlankLines`, and `CommitWhiteRunVerbatim` need blank-line, fold, and verbatim white append reuse.
- `TryDoubleChar`, `DoubleRun`, and the escape decoder belong on `DoubleEscapeFrameBase` and the new `QuotedCharRunBase`.
- `PeekDoubleBreak` and `PeekPlainFold` are cross-folder fold probes and need `FlowLineFoldProbeBase`.
- `PlainSafeAt`, `StartsPlainChar`, `TryPlainChar`, and `PlainInLineRun` carry the plain lookbehind state and need `PlainSafeProbeBase`.
- `PlainContinuesNextLine` has one user and stays private to `ns_plain_multi_line.cpp`.

## Decisions

1. `DoubleEscapeFrameBase` belongs under `states/base/` for this split because double-quoted line classes and escape classes are in different future folders.
2. New flow helper bases are `QuotedCharRunBase`, `FlowLineFoldProbeBase`, and `PlainSafeProbeBase`.
3. The final source deletion item is combined with `plain/line` moves to keep this plan under seven items.
4. Classes with no external `new_ref<>` sites still move because the one-class census includes them.
5. Two-class twins and borderline context-dispatch patterns stay local unless a third user appears.

## Land flow helper bases

Lands flow folder purposes, moves the provisional `DoubleEscapeFrameBase` into `states/base/`, and adds `QuotedCharRunBase`, `FlowLineFoldProbeBase`, and `PlainSafeProbeBase`. See `./LandFlowHelperBases/plan.md`.

## Move empty and escape states

Move these six pairs:

- `e_scalar`
- `e_node`
- `nb_double_char`
- `ns_double_char`
- `s_double_escaped`
- `c_quoted_quote`

Place `e_scalar` and `e_node` in `states/flow/empty/`; place the remaining four in `states/flow/quoted/escape/`.

Add each `.cpp` to `src/components/protocols/yaml/CMakeLists.txt`, use direct includes, create missing folder purposes, and run the root gate after each subfolder group.

## Move double quoted states

Move these five pairs into `states/flow/quoted/double/`:

- `nb_double_one_line`
- `nb_ns_double_in_line`
- `nb_double_multi_line`
- `s_double_break`
- `s_double_next_line`

Add each `.cpp` to `src/components/protocols/yaml/CMakeLists.txt`, use direct includes, and run the root gate after the folder is complete.

## Move single quoted states

Move these six pairs into `states/flow/quoted/single/`:

- `nb_single_char`
- `ns_single_char`
- `nb_single_one_line`
- `nb_ns_single_in_line`
- `nb_single_multi_line`
- `s_single_next_line`

Add each `.cpp` to `src/components/protocols/yaml/CMakeLists.txt`, use direct includes, and run the root gate after the folder is complete.

## Move flow scalar dispatch states

Move these four pairs into `states/flow/quoted/scalar/`:

- `c_double_quoted`
- `c_single_quoted`
- `nb_double_text`
- `nb_single_text`

Add each `.cpp` to `src/components/protocols/yaml/CMakeLists.txt`, use direct includes for any constructed child classes, and run the root gate after the folder is complete.

## Move plain safe states

Move these five pairs into `states/flow/plain/safe/`:

- `ns_plain_first`
- `ns_plain_safe_out`
- `ns_plain_safe_in`
- `ns_plain_safe`
- `ns_plain_char`

Add each `.cpp` to `src/components/protocols/yaml/CMakeLists.txt`, use direct includes, and run the root gate after the folder is complete.

## Move plain line states and delete flow quoted source

Move these five pairs into `states/flow/plain/line/`:

- `nb_ns_plain_in_line`
- `ns_plain_one_line`
- `s_ns_plain_next_line`
- `ns_plain_multi_line`
- `ns_plain`

Then delete:

- `src/components/protocols/yaml/parser/states/flow_quoted.h`
- `src/components/protocols/yaml/parser/states/flow_quoted.cpp`
- the `parser/states/flow_quoted.cpp` line in `src/components/protocols/yaml/CMakeLists.txt`
- dead `flow_quoted.h` includes from `flow_collections.h` and `block_collections.h`

Add each moved `.cpp` to `src/components/protocols/yaml/CMakeLists.txt`, give consumer `.cpp` files direct per-class includes, and run the root gate. Required result: `Covered: 202/202`, exit `0`, with no fixture-count drift.
