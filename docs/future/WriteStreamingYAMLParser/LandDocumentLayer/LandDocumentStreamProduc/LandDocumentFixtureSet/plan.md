---
Type: Plan
Title: "Land the document fixture set"
Parent: "../plan.md"
Level: 3
Cursor: 7
Items:
  - Title: Land the stream fixtures
    Status: Atomic
    Content:
  - Title: Land the marker fixtures
    Status: Atomic
    Content:
  - Title: Land the prefix and suffix fixtures
    Status: Atomic
    Content:
  - Title: Land the bare document fixtures
    Status: Atomic
    Content:
  - Title: Land the explicit document fixtures
    Status: Atomic
    Content:
  - Title: Land the directive document fixtures
    Status: Atomic
    Content:
  - Title: Land the forbidden fixture
    Status: Atomic
    Content:
---

# Land the document fixture set

Slug: `LandDocumentFixtureSet` - from "Land the document fixture set" (`the` dropped, PascalCased, 22 chars). Siblings in `../plan.md`: document pair write, document-cluster gates.

## Goal

Add the section-9 conformance fixtures - one fixture action per production cluster, each with its `fixtures[]` rows - before the swap, logged pending.

## Context

Inherited from `../plan.md` (Level 2): fixture naming `yaml_g_doc_*` (D12); each item writes its fixture files plus `main.cpp` `fixtures[]` rows with expected status (`parse`/`error`) and expected root type (`null/true/false/number/string/sequence/mapping/-`); existing 40 rows untouched; assertions stop at status + root type. Multi-document streams must expect the LAST document's root type (parent Context). Pre-swap rule (root D9): these rows run on the HEAD scanner until the swap - reject rows expected FAIL, logged **pending**. Grammar pinned: section 9 at `test/data/yaml_grammar.md` lines 1491-1573. Tolerances: root D16/D17.

## Land the stream fixtures

Atomic: one fixture action (root D17): `test/data/yaml_g_doc_stream_*.yaml` - single-document stream; two- and three-document streams (`---` separated); stream ending after `...`; final node = LAST document + rows.

Stop condition: files + rows added; behavior pending pre-swap.

## Land the marker fixtures

Atomic: one fixture action (root D17): `test/data/yaml_g_doc_marker_*.yaml` - valid `---` marker; `----` NOT a marker (error per strict grammar); valid `...` document end + rows.

Stop condition: files + rows added; reject rows pending.

## Land the prefix and suffix fixtures

Atomic: one fixture action (root D17): `test/data/yaml_g_doc_affix_*.yaml` - leading BOM accepted at stream start; blank lines and comments before `---`; trailing comments/breaks after content + rows.

Stop condition: files + rows added.

## Land the bare document fixtures

Atomic: one fixture action (root D17): `test/data/yaml_g_doc_bare_*.yaml` - bare scalar document, bare flow sequence/mapping, no directives, no markers + rows.

Stop condition: files + rows added.

## Land the explicit document fixtures

Atomic: one fixture action (root D17): `test/data/yaml_g_doc_explicit_*.yaml` - `---` + content; empty explicit document (`---` alone then `...`) + rows.

Stop condition: files + rows added.

## Land the directive document fixtures

Atomic: one fixture action (root D17): `test/data/yaml_g_doc_dirdoc_*.yaml` - `%YAML 1.2` then `---` then content; `%TAG` directive document; directives without content error cases + rows.

Stop condition: files + rows added; reject rows pending.

## Land the forbidden fixture

Atomic: one fixture action (root D17): `test/data/yaml_g_doc_forbidden_*.yaml` - BOM appearing inside a stream (after the first document) expecting `error` (c-forbidden) + row.

Stop condition: file + row added; reject row pending - set complete.
