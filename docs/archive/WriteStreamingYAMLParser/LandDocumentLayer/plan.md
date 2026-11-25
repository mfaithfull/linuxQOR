---
Type: Plan
Title: "Land the document layer and root swap"
Parent: "../plan.md"
Level: 1
Cursor: 3
Items:
  - Title: Land the document stream productions
    Status: Refined
    Content: ./LandDocumentStreamProduc/plan.md
  - Title: Rewrite the root value state as the stream driver
    Status: Refined
    Content: ./RewriteRootValueStateAsS/plan.md
  - Title: Run and record the first full conformance gate
    Status: Refined
    Content: ./RunAndRecordFirstFullCon/plan.md
---

# Land the document layer and root swap

Slug: `LandDocumentLayer` - from "Land the document layer and root swap" (`the` dropped, PascalCased, 17 chars). Siblings: `RebuildComponentSkeleton`, `ExtendPeekAndYamlEnv`, `LandGrammarFoundation`, `LandFlowGrammar`, `LandBlockGrammar`, `SweepGrammarConformance`. Grammar section pinned here: section 9 at `test/data/yaml_grammar.md` lines 1491-1573.

## Goal

Land the ten section-9 productions, then replace the buffered Scanner in `parser/states/_4/value.{h,cpp}` with the streaming root that drives `l-yaml-stream` - the swap where the new parser goes live and every pending grammar fixture starts counting.

## Context

Inherited from `../plan.md` (Level 0): strict conformance (D7); root keeps class `qor::protocols::yaml::value` at `parser/states/_4/value.h`, token `yamlToken::value`, final node `ValueNode` (D6); phase-idempotent states (D3); slot-stack attach (D4); completion detection by flag, never nulling child refs (D5); engine contract re-quoted in parent Context; gates (D9) - after the swap the `Covered:` count is monotone up to full green; JSON exit 0 always.

Section-9 production shapes (quote the RHS while writing, 1491-1573): `l_yaml_stream` is the root's own production - the root state pushes `l_any_document` per document and loops per the grammar until EOS; `l_document_prefix` eats BOM/blank space and comments; `c_directives_end` matches `---` (exactly three, strict: `----` is not a marker), `c_document_end` matches `...`; `l_document_suffix` consumes trailing comments/breaks; `l_directive_document`, `l_explicit_document`, `l_bare_document`, `l_any_document` compose them; `c_forbidden` errors on a BOM appearing inside a stream. Multi-document streams produce the LAST document's node as the final `ValueNode` (matches HEAD observable behavior and the reader's one-node contract).

Root swap facts (from the prior attempt's design, adapted to the grammar decomposition): root members are `YamlEnv m_env` (built from `static_cast<pipeline::BufferContext<uint32_t>*>(GetParser()->GetContext())` on first run), `ref_of<ParserState>::type m_child`, first-run flag, `m_childPending` completion flag, progress guard on `ConsumedTotal()`, `m_lastDoc`. Finish: `PushNode(new_ref<ValueNode>(...))` wrapping the last document (or the env's null when the stream is empty), result SUCCESS (which breaks both engine loops), consumed length `m_env.ConsumedTotal()`, `PopStep`. The `Fail` path keeps the error latch so reject fixtures report `error` status, not crashes. The old buffered scanner body is deleted in this item; `git show HEAD:src/components/protocols/yaml/parser/states/_4/value.cpp` stays the grep-only semantic reference (D11).

## Land the document stream productions

Refined: child plan `./LandDocumentStreamProduc/plan.md` - 10 section-9 classes in new `document.{h,cpp}` plus CMake + gates. Scope addition locked 21 Nov 2026: the section-9 fixture set (`yaml_g_doc_*`) had never been named in this plan; D12 requires it, so the child carries it as its own Refined sub-plan `LandDocumentFixtureSet/` (one fixture action per production cluster).

## Rewrite the root value state as the stream driver

Refined: child plan `./RewriteRootValueStateAsS/plan.md` - rewrite `parser/states/_4/value.{h,cpp}` to the `l-yaml-stream` driver (pair = one artifact, D16) + build + no-crash gate runs.

## Run and record the first full conformance gate

Refined: child plan `./RunAndRecordFirstFullCon/plan.md` - one gate action, then one Edit appending `## Post-swap baseline` to the root `../../plan.md` (records only; the sweep prerequisite).
