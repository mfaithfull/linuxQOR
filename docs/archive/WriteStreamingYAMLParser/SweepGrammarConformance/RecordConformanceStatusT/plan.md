---
Type: Plan
Title: "Record the conformance status table"
Parent: "../plan.md"
Level: 2
Cursor: 2
Items:
  - Title: Rerun the conformance gate
    Status: Atomic
    Content:
  - Title: Append the status table
    Status: Atomic
    Content:
---

# Record the conformance status table

Slug: `RecordConformanceStatusT` - from "Record the conformance status table" (`the` dropped, PascalCased, 28 chars, capped at 24: tail `able` dropped). Siblings in `../plan.md`: the three cluster-fix items (D18), strays, retire-and-records.

## Goal

Refresh the failure picture after the post-swap baseline and land it as this plan's `## Status table` - the work list the three cluster-fix items consume.

## Context

Inherited from `../plan.md` (Level 1): cluster map A (document/properties), B (scalars), C (collections), stray - a failing fixture joins exactly one cluster by its owning grammar area; prerequisite: the `## Post-swap baseline` block in the ROOT plan (`../../plan.md`). Tolerances: root D16.

## Rerun the conformance gate

Atomic: one gate action (root D16): build both targets (grep `"\\): error|fatal error|Build FAILED"` empty), run `.\QORTestYAML.exe` from `cmakebuild\test\components\protocols\yaml\Debug`, capture the `Covered:` line and the full failing-fixture list.

Stop condition: results captured; no source edits made.

## Append the status table

Atomic: one Edit appending `## Status table` to THIS plan `../plan.md`: one line per failing fixture mapped to A/B/C or `stray`.

Stop condition: the table exists and every failing fixture printed by the run has exactly one row.
