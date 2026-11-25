---
Type: Plan
Title: "Sweep conformance to green"
Parent: "../plan.md"
Level: 1
Cursor: 6
Items:
  - Title: Record the conformance status table
    Status: Refined
    Content: ./RecordConformanceStatusT/plan.md
  - Title: Fix the document and property cluster
    Status: Atomic
    Content:
  - Title: Fix the scalar and folding cluster
    Status: Atomic
    Content:
  - Title: Fix the collection and attachment cluster
    Status: Atomic
    Content:
  - Title: Close checklist-stray failures
    Status: Atomic
    Content:
  - Title: Retire legacy sources and land the records
    Status: Refined
    Content: ./RetireLegacySourcesAndLa/plan.md
---

# Sweep conformance to green

Slug: `SweepGrammarConformance` - from "Sweep conformance to green" (PascalCased, 23 chars). Siblings: `RebuildComponentSkeleton`, `ExtendPeekAndYamlEnv`, `LandGrammarFoundation`, `LandFlowGrammar`, `LandBlockGrammar`, `LandDocumentLayer`.

## Goal

Drive the swapped parser from its post-swap `Covered: N/M` to every fixture green - the 40 originals plus every grammar row - then retire the legacy state sources and land the records.

## Context

Inherited from `../plan.md` (Level 0): strict conformance (D7 - most failures trace to a grammar rule the states drifted from, not missing features); D3 phase idempotence and progress guard; D4 slot discipline; D9 monotone gate; D11 context discipline; D14 chunked edits. Prerequisite verified by `LandDocumentLayer`: a `## Post-swap baseline` block in the parent plan names the failing fixtures.

Cluster map for the failure list (a failing fixture joins exactly one cluster by its owning grammar area):

- **A (document/properties):** streams, markers, directives, tag handles/prefixes, anchors/aliases, `c-forbidden`, error-latch paths.
- **B (scalars):** plain resolution (core-schema null/bool/int/float incl. the 9 `yaml_number_*` rows), quoted escapes, block-scalar chomping/folding, comment edges.
- **C (collections):** flow entries/pairs/empty-key, block frames/indentation, compact collections, slot attach/pop discipline, guard-forced `Commit(1)` artifacts.
- **stray:** anything else; the item that closes strays caps at 10 and re-claims the remainder into a new cluster item appended here.

Fixes go in the owning state class, never in fixtures or the reader pipeline; re-gate by rerun, never hand-count. Each fix cycle: reproduce against the fixture (Read it - they are tiny), targeted grep of the owning state, edit, rebuild, rerun. A busy-spin (run hangs) means a state consumed nothing without popping - fix per D3, do not add timeouts.

## Record the conformance status table

Refined: child plan `./RecordConformanceStatusT/plan.md` - one rerun gate action, then one Edit appending `## Status table` to this plan.

## Fix the document and property cluster

Atomic under root D18 (bounded repair unit): edits limited to `parser/states/document.{h,cpp}`, `directives.{h,cpp}`, `tagprops.{h,cpp}`, and env property/anchor plumbing; cluster A rows from the table only.

Stop condition: rerun shows strictly more green than the table's count (or all A rows closed), original-40 rows never regress.

## Fix the scalar and folding cluster

Atomic under root D18: edits limited to `flow_quoted.{h,cpp}`, `block_scalars.{h,cpp}`, `charclass.{h,cpp}`, env resolution plumbing; cluster B rows.

Stop condition: rerun strictly more green (or all B rows closed), no regressions.

## Fix the collection and attachment cluster

Atomic under root D18: edits limited to `flow_collections.{h,cpp}`, `block_collections.{h,cpp}`, `foundational.{h,cpp}`; cluster C rows. Slot discipline bugs (double-pop, missing `PopSlot`, null-container `Wrap`) are fixed at the state that owns the slot (D4).

Stop condition: rerun strictly more green (or all C rows closed), no regressions.

## Close checklist-stray failures

Atomic under root D18: units are exactly the `stray` rows current at this point (list them here when executing). Max 10 in this leaf; if more remain, append a sibling item to this plan re-claiming the rest.

Stop condition: rerun prints full green, or the remaining strays are re-claimed by the appended item.

## Retire legacy sources and land the records

Refined: child plan `./RetireLegacySourcesAndLa/plan.md` - four Atomic actions: delete legacy/reference sources, set the final CMake source list, final gate pass, close the `memory-bank/now.md` and `docs/future/TODO.md` records. Commits stay the user's call.

## Status table

Captured 21 Nov 2026 by `RecordConformanceStatusT` (fresh build, clean error grep, run from `cmakebuild\test\components\protocols\yaml\Debug`).

`Covered: 174/174` = 40/40 originals + 134/134 grammar rows. **Zero failing fixtures** - the run printed no `FAIL` lines and an empty "Not matching expectation:" list. Cluster A: empty. Cluster B: empty. Cluster C: empty. Stray: empty. The three cluster-fix items and the stray item have no rows to close.
