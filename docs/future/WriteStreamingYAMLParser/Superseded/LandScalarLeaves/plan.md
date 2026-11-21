---
Type: Plan
Title: "Land scalar leaves"
Parent: "../plan.md"
Level: 1
Items:
  - Title: Write parser/states/scalar.h
    Status: Atomic
    Content:
  - Title: Write parser/states/scalar.cpp
    Status: Atomic
    Content:
  - Title: Write parser/states/blockscalar.h and .cpp
    Status: Atomic
    Content:
  - Title: Compile-check the leaves through the module
    Status: Atomic
    Content:
---

# Land scalar leaves

Slug: `LandScalarLeaves` - from "Land scalar leaves" (PascalCased, 17 chars). Siblings: `RebuildComponentSkeleton`, `ExtendPeekAndYamlEnv`, `LandFlowCollections`, `LandBlockCollections`, `SwapInRootState`, `SweepFixturesToForty`.

## Goal

Write the scalar leaf states - plain / single-quoted / double-quoted `scalar` and the `|`/`>` `blockscalar` - resumable and phase-based, compiling inert beside the HEAD scanner.

## Context

Inherited from `../plan.md` (Level 0): streaming state-per-state parser, `PASS: 40` + JSON green. Binding parent decisions: phase-based idempotent handlers that always consume-or-pop (D3); no backtracks - lookahead only through `YamlEnv::Ensure/At` (D2); quoted scalars bypass `ResolveScalar` (D7); chunked writes for big files (D10); gates green throughout (D9). Prerequisite verified by sibling `ExtendPeekAndYamlEnv`: `YamlEnv` linked and inert, gates green. Later siblings (`LandFlowCollections`, `LandBlockCollections`) push these leaves as children, so their completion contract must match: **when the leaf has consumed its scalar it attaches through the parent-pushed slot (`e.AttachCompleted(v)`), then `PopStep()`** - never pops the slot itself (D4).

Leaf design settled in the prior session (keep it):

- One `scalar` state covers all three styles, told by an enum passed in at construction: `Plain`, `SingleQuoted`, `DoubleQuoted`. Plain: accumulate until terminator (space/eol/`:`-space/flow indicator when `inFlow`), multiline folding per the HEAD scanner (`git show HEAD:src/components/protocols/yaml/parser/states/_4/value.cpp`), parent column stops continuation; completion calls `e.ResolveScalar(text)` and attaches the resolved value. SingleQuoted: `''` escape; DoubleQuoted: `\` escapes incl. `\xNN`/`\uNNNN`; both attach `e.MakeString(text)` **without** resolve. Each carries the same `Enter`/`Resume` phase-dispatch shape (`Resume = Enter`).
- `blockscalar`: `|` or `>` plus optional explicit-indent digit and chomp indicator (`+`/`-`); content indent from first non-empty line or explicit digit; folding joins lines; chomping: clip (default) one trailing newline, strip none, keep all with `+`; ends at the first line at or below the parent indent (the parent hands it `LineIndent()` at dispatch). Accumulates into a string, attaches `MakeString`, `PopStep`.
- Both files set the `Prepare`-style entry lambdas the Fastflow `State` template needs (as HEAD states do) and are starvation-safe: `Ensure` fails -> return `MORE_DATA`, resume mid-token next pump.

## Decisions

Inherited (D1-D10), not restated. Plan-local locks: one `scalar` class for the three quoted/plain styles (not three classes - the grammar production is one, the style is an argument); leaves attach through the slot stack and pop themselves, never touch `PopSlot` (D4); block-scalar parent indent is captured by the pusher at dispatch time, not re-derived inside the leaf.

## Write parser/states/scalar.h

Atomic: one new file, `src/components/protocols/yaml/parser/states/scalar.h`.

Units:
1. Declare `scalar` (enum style ctor arg, text buffer, phase int, entry lambdas).

Stop condition: file exists; compiles via the fourth item.

## Write parser/states/scalar.cpp

Atomic: one new file, `src/components/protocols/yaml/parser/states/scalar.cpp` (within one Write; D10 split not expected at ~200 lines).

Units:
1. Plain-style accumulation + terminator set + multiline folding + `ResolveScalar` attach.
2. Single/double-quote loops with their escapes + `MakeString` attach.
3. Starvation (`MORE_DATA`) and EOS-lenient exits for every loop.

Stop condition: file exists; zero `"\\): error"` lines in the fourth item's build.

## Write parser/states/blockscalar.h and .cpp

Atomic: two new files, one Write each.

Units:
1. `blockscalar.h`: header (header-line parse state, indent, chomp enum, phase int).
2. `blockscalar.cpp`: header line, content lines vs indent, folding for `>`, chomping, attach + `PopStep`.

Stop condition: both files exist; compile clean in the next item.

## Compile-check the leaves through the module

Atomic: one edit plus one build.

Units:
1. `src/components/protocols/yaml/CMakeLists.txt`: add `parser/states/scalar.cpp` and `parser/states/blockscalar.cpp`.
2. `cmake --build cmakebuild --target QORTestYAML --config Debug`; grep `"\\): error|fatal error|Build FAILED"`.
3. `.\QORTestYAML.exe` from its Debug dir - states are unreferenced, so the number must not move.

Stop condition: grep empty and `PASS: 40` unchanged (dead-linked, compile-proven).
