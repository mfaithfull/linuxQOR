---
Type: Plan
Title: "Sweep fixtures to forty"
Parent: "../plan.md"
Level: 1
Items:
  - Title: Record the fixture status table
    Status: Atomic
    Content:
  - Title: Fix the flow risk cluster
    Status: Atomic
    Content:
  - Title: Fix the block risk cluster
    Status: Atomic
    Content:
  - Title: Close checklist-stray failures
    Status: Atomic
    Content:
  - Title: Gate both suites green
    Status: Atomic
    Content:
  - Title: Retire the legacy state sources
    Status: Atomic
    Content:
  - Title: Update the memory-bank records
    Status: Atomic
    Content:
---

# Sweep fixtures to forty

Slug: `SweepFixturesToForty` - from "Sweep fixtures to forty" (PascalCased, 20 chars). Siblings: `RebuildComponentSkeleton`, `ExtendPeekAndYamlEnv`, `LandScalarLeaves`, `LandFlowCollections`, `LandBlockCollections`, `SwapInRootState`.

## Goal

Drive the streaming parser from its first post-swap `PASS: N` to **`PASS: 40`**, delete the dead HEAD state classes, and land the records - the terminal item of the tree.

## Context

Inherited from `../plan.md` (Level 0): streaming state-per-state parser, end state `PASS: 40` + JSON exit 0. Binding decisions: D3 phase idempotence and progress guard, D4 slot discipline, D7 lenient semantics - most remaining failures trace to a ported semantic that drifted; D9 gates; D10 chunked edits for state files. Prerequisite verified by `SwapInRootState`: streaming root live, first `PASS: N` recorded, no crashes.

Risk checklist derived from the prior session's fixture knowledge (the named areas failures map to):

- **A (flow):** A1 multiline flow collections across lines; A2 nested flow (`{ a: [1, 2] }` and deeper) with slot discipline; A3 raw-text flow keys (props must not be parsed on keys); A4 lenient flow close at EOS.
- **B (block):** B1 `?` explicit keys; B2 anchors/aliases/tags (`&a`/`*a`/`!!` placement, `RegisterAnchor` after attach); B3 block-scalar chomping (`+`/`-`) and `>` folding; B4 blank-line and comment edges (comment-only lines inside collections, trailing comments).

## Decisions

Inherited (D1-D10), not restated. Plan-local locks: fixes go in the owning state class, never in the test app or fixtures; every fix is re-gated by the next item rather than by a hand-count; the checklist drives the order, the recorded table drives the facts.

## Record the fixture status table

Atomic: one run, one written table in this plan file.

Units:
1. `cmake --build cmakebuild --target QORTestYAML QORTestJSON --config Debug`; grep the build log.
2. `.\QORTestYAML.exe`; capture `PASS: <N>` and the failing fixture names.
3. Append a `## Status table` block to this plan: one line per failing fixture mapped to checklist id (A1-A4 / B1-B4) or `stray`.

Stop condition: the table exists and `claimed = F of F` over the failing-fixture count printed by the run.

## Fix the flow risk cluster

Atomic: fixes limited to `parser/states/flow.{h,cpp}` and env probes they call.

Units (only the ones the Status table names; skip untouched rows):
1. A1 multiline flow.
2. A2 nested flow slot discipline.
3. A3 raw flow keys.
4. A4 lenient EOS close.

Stop condition: re-run prints a strictly higher `PASS:` than the table's number (or the cluster's rows are all gone from the table).

## Fix the block risk cluster

Atomic: fixes limited to `parser/states/block.{h,cpp}`, `blockscalar.*`, `scalar.*`, env probes.

Units (skip untouched rows):
1. B1 explicit keys.
2. B2 anchors/aliases/tags.
3. B3 chomping and folding.
4. B4 blank-line/comment edges.

Stop condition: re-run prints a strictly higher `PASS:` (or the cluster's rows are gone); edit of `block.cpp` follows D10 chunking if large.

## Close checklist-stray failures

Atomic: units are exactly the fixtures recorded as `stray` in the Status table at this point (an input verified by the first item's run - list them here when executing).

Units:
1. For each stray fixture (max 10 in this leaf; if more remain, re-cut by appending a sibling item to this plan): reproduce against its `test/data/yaml_<name>.yaml`, fix the owning state, re-run.

Stop condition: re-run prints `PASS:` and every table row is closed or re-claimed by a named cluster item.

## Gate both suites green

Atomic: two runs, no edits allowed in this item except emergency one-liners recorded back into the table.

Units:
1. Rebuild both targets, grep clean.
2. `.\QORTestYAML.exe` expect `PASS: 40`.
3. `.\QORTestJSON.exe` expect exit 0.

Stop condition: `PASS: 40` printed and JSON exit code 0.

## Retire the legacy state sources

Atomic: deletions plus one CMake edit plus one gate re-run.

Units:
1. Delete `parser/states/_1/`, `parser/states/_2/`, `parser/states/_3/` (sources and headers).
2. Delete `parser/states/_4/` leftovers except `value.h`/`value.cpp` (`string.*`, `character.h`, `quotation_mark.h`, `unescaped.h`, `value_separator.h`, `ws.h`).
3. `src/components/protocols/yaml/CMakeLists.txt`: sources now `qor_yaml.cpp yaml.cpp parser/env.cpp parser/states/scalar.cpp parser/states/blockscalar.cpp parser/states/flow.cpp parser/states/block.cpp parser/states/_4/value.cpp`.
4. Rebuild both targets; grep clean.
5. Re-run both gates.

Stop condition: build grep empty, `PASS: 40`, JSON exit 0 - the dead combinator classes are gone and the suite is still green.

## Update the memory-bank records

Atomic: one write to `memory-bank/now.md` (and `memory-bank/systemPatterns.md` only if a pattern line is stale).

Units:
1. `memory-bank/now.md`: current focus line - the streaming parser landed, `PASS: 40`, gate commands, pointer to this tree; drop the pre-swap task note.
2. `docs/future/TODO.md`: mark this entry closed with the final measures (`PASS = 40 of 40`, JSON exit 0).

Stop condition: both files re-read showing the closed state. Commits are the user's call, not an item here.
