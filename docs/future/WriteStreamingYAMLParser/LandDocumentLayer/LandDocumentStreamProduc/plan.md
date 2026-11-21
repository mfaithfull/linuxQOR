---
Type: Plan
Title: "Land the document stream productions"
Parent: "../plan.md"
Level: 2
Cursor: 0
Items:
  - Title: Write the document pair
    Status: Atomic
    Content:
  - Title: Land the document fixture set
    Status: Refined
    Content: ./LandDocumentFixtureSet/plan.md
  - Title: Wire document cluster and run the gates
    Status: Atomic
    Content:
---

# Land the document stream productions

Slug: `LandDocumentStreamProduc` - from "Land the document stream productions" (`the` dropped, PascalCased, 29 chars, capped at 24: tail `tions` dropped). Siblings in `../plan.md`: root rewrite, first full conformance gate.

## Goal

Land the ten section-9 classes in `parser/states/document.{h,cpp}` plus their conformance fixtures; dead-linked, compile-gated.

## Context

Inherited from `../plan.md` (Level 1): section-9 production shapes - `l_yaml_stream` is the root's own production (root pushes `l_any_document` per document); `l_document_prefix` eats BOM/blank space/comments; `c_directives_end` matches `---` exactly three (strict: `----` is not a marker); `c_document_end` matches `...`; `l_document_suffix` consumes trailing comments/breaks; `l_directive_document`/`l_explicit_document`/`l_bare_document`/`l_any_document` compose them; `c_forbidden` errors on a BOM inside a stream; multi-document streams yield the LAST document's node as the final `ValueNode`. Grammar pinned: section 9 at `test/data/yaml_grammar.md` lines 1491-1573 - Read ONLY that range. Tolerances: root D16, D17, D14. Pre-swap rule (root D9): classes dead-linked (the root does not reference them yet); new fixture rows logged **pending** - they run against the HEAD scanner until the swap (sibling `RewriteRootValueStateAsS`).

## Write the document pair

Atomic: one artifact pair `src/components/protocols/yaml/parser/states/document.{h,cpp}` (single Write - ten small classes).

Classes (10): `l_document_prefix`, `c_directives_end`, `c_document_end`, `l_document_suffix`, `c_forbidden`, `l_bare_document`, `l_explicit_document`, `l_directive_document`, `l_any_document`, `l_yaml_stream`. Semantics per Context, RHS quoted from the pinned grammar range.

Stop condition: 10 classes present in the pair; nothing else touched; dead-linked.

## Land the document fixture set

Refined: child plan `./LandDocumentFixtureSet/plan.md` - the section-9 fixture work is a whole grammar section's set, so it splits into one fixture action per production cluster.

## Wire document cluster and run the gates

Atomic: one gate action (root D16): CMake `add_library` line for `parser/states/document.cpp`, build, both exes from their Debug dirs.

Stop condition: error grep empty, `Covered: 40/40` unchanged, JSON exit 0, new `yaml_g_doc_*` rows logged pending.
