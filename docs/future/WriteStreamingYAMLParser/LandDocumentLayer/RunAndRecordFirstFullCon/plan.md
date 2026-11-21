---
Type: Plan
Title: "Run and record the first full conformance gate"
Parent: "../plan.md"
Level: 2
Cursor: 2
Items:
  - Title: Run the first full conformance gate
    Status: Atomic
    Content:
  - Title: Record the post-swap baseline block
    Status: Atomic
    Content:
---

# Run and record the first full conformance gate

Slug: `RunAndRecordFirstFullCon` - from "Run and record the first full conformance gate" (`the` dropped, PascalCased, 36 chars, capped at 24: tail `formanceGate` dropped). Siblings in `../plan.md`: document stream productions, root rewrite. Closes the document-layer plan.

## Goal

Capture the first post-swap `Covered: N/M` and the failing-fixture list, and land them as the `## Post-swap baseline` record the sweep plan consumes.

## Context

Inherited from `../plan.md` (Level 1): gates (root D9) - after the swap the `Covered:` count is monotone up to full green; JSON exit 0 always. The sweep sibling in the parent (`../../plan.md`'s `SweepGrammarConformance`) requires this record as its prerequisite. No source edits allowed in this plan - record only.

## Run the first full conformance gate

Atomic: one gate action (root D16): one build, one `.\QORTestYAML.exe` run from `cmakebuild\test\components\protocols\yaml\Debug`, one `.\QORTestJSON.exe` run from its Debug dir. Capture stdout: the `Covered:` line, every failing fixture name, JSON exit code.

Stop condition: all three results captured; JSON exit 0.

## Record the post-swap baseline block

Atomic: one Edit to the ROOT plan `../../plan.md`: append a `## Post-swap baseline` block - the `Covered:` count with original-40 and grammar rows counted separately (e.g. `38/40 originals + 52/73 grammar`), every failing fixture name with its grammar area, JSON exit 0 noted.

Stop condition: the block exists in the root plan; its failing-fixture list matches the captured run exactly - document layer complete.
