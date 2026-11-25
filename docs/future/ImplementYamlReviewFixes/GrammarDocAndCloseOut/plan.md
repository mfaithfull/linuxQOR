---
Type: Plan
Title: "Grammar doc and close-out"
Parent: "../plan.md"
Level: 1
Cursor: 3
Items:
  - Title: Correct the grammar document
    Status: Atomic
    Content:
  - Title: Audit doc-link and contract coverage
    Status: Atomic
    Content:
  - Title: Update records and commit
    Status: Atomic
    Content:
---

# GrammarDocAndCloseOut

Slug: `GrammarDocAndCloseOut` (21 chars; no collision).

## Goal

Correct the three flagged grammar-document deviations (review §3.8 + conformance notes), verify every edited source file carries its `// doc:` link and contract doc, and record the after-state - closing the review effort.

## Context

Inherited from `../plan.md`: this is review §4 stage 5, run after all code plans; gate = build `QORTestYAML` + run from its own Debug directory (grammar-doc edits must not change parser behaviour - fixture count and results unchanged); docs under `docs/src/` follow `docs/src/README.md` (contracts, no metrics).

## Correct the grammar document

In `test/data/yaml_grammar.md` (edit by pinned grep ranges, never whole-file Read): (1) `nb-json ::= x09 | [x20-x10FFFF]` accepts C1 controls (x80-x84, x86-x9F) that YAML 1.2.2 excludes - annotate the document so the accepted set is deliberate; (2) the `l-yaml-stream` tail alternative `| c-byte-order-mark` - annotate as a deliberate c-forbidden deviation (mid-stream BOM throws; matches fixture `yaml_g_doc_forbidden_bom`); (3) `c_flow_indicator` includes `,` (c-collect-entry) where real YAML 1.2.2 excludes it - annotate as deliberate. The code already matches the document on all three; these are doc annotations, not behaviour changes. Gate green, fixture results unchanged.

## Audit doc-link and contract coverage

For every source file under `src/components/protocols/yaml/` touched by this effort (git diff against the pre-effort baseline): assert a `// doc: docs/src/<path>/<name>.md` line after the license header and an existing contract doc at the mirrored path under `docs/src/components/protocols/yaml/`. Fix any gap found. Stop condition: diff-file count equals link-line count equals contract-doc count; deleted files appear in neither.

## Update records and commit

Update `memory-bank/now.md`/`systemPatterns.md` with the after-state (dead census zero, conformance fixes landed with fixture rows, new base classes), mark this tree's TODO row done in `docs/future/TODO.md`, and commit each plan's work per its own item boundaries (deletions in one commit per cluster so the tree is never mid-deletion). Stale `docs/wiki/` pages for `qor_yaml` re-queue through the post-commit hook (`tools/wiki-enqueue`), not by hand.
