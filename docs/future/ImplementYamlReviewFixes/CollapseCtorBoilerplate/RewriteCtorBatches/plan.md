---
Type: Plan
Title: "Rewrite the ctor batches"
Parent: "../plan.md"
Level: 2
Cursor: 6
Items:
  - Title: Rewrite structure and base ctors
    Status: Atomic
    Content:
  - Title: Rewrite directives and properties ctors
    Status: Atomic
    Content:
  - Title: Rewrite flow scalar ctors
    Status: Atomic
    Content:
  - Title: Rewrite flow collection ctors
    Status: Atomic
    Content:
  - Title: Rewrite block ctors
    Status: Atomic
    Content:
  - Title: Rewrite document and root ctors
    Status: Atomic
    Content:
---

# RewriteCtorBatches

Slug: `RewriteCtorBatches` (18 chars; no collision).

## Goal

Replace the `Enter = [this]{...}; Resume = [this]{...};` boilerplate at every state ctor with the `WireRun` free-function helper from `../plan.md`, in six folder-group batches, gate green per batch, ending at a zero `Resume = [this]` grep count.

## Context

Inherited from `../plan.md` (CollapseCtorBoilerplate): behaviour frozen - lambda bodies move unchanged, only the assignment boilerplate goes; gate = build `QORTestYAML` + run `cmakebuild/test/components/protocols/yaml/Debug/QORTestYAML.exe` from its own Debug directory; `// doc:` line + contract doc for every edited state file (decision 3 of the root plan); batches follow the grammar-group folder layout under `src/components/protocols/yaml/parser/states/`. The helper is already landed; each batch is mechanical and independently gated, so a bad batch reverts alone.

## Rewrite structure and base ctors

`states/structure/**` and `states/base/**`: replace the boilerplate with the helper call at every `Resume = [this]` site. Gate green.

## Rewrite directives and properties ctors

`states/directives/**` and `states/properties/**`. Gate green.

## Rewrite flow scalar ctors

`states/flow/quoted/**` and `states/flow/plain/**` and `states/flow/empty/`. Gate green.

## Rewrite flow collection ctors

`states/flow/{alias,key,mapping,node,pair,sequence}/**`. Gate green.

## Rewrite block ctors

`states/blocks/**` (scalar and collections). Gate green.

## Rewrite document and root ctors

`states/document/**` and `states/value.{h,cpp}`. Gate green; final check: `Resume = [this]` grep returns zero, fixture count unchanged from the pre-batch bar.
