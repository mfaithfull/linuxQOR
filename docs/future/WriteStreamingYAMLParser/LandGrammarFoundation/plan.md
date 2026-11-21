---
Type: Plan
Title: "Land the grammar foundation"
Parent: "../plan.md"
Level: 1
Cursor: 0
Items:
  - Title: Land the charclass predicate layer
    Status: Refined
    Content: ./LandCharclassPredicateLa/plan.md
  - Title: Land the indent and line-break productions
    Status: Refined
    Content: ./LandIndentAndLineBreakPr/plan.md
  - Title: Land the separator and comment productions
    Status: Refined
    Content: ./LandSeparatorCommentProd/plan.md
  - Title: Land the directive productions
    Status: Refined
    Content: ./LandDirectiveProductions/plan.md
  - Title: Land the tag handle and prefix productions
    Status: Refined
    Content: ./LandTagHandlePrefixProdu/plan.md
  - Title: Land the property and anchor productions
    Status: Refined
    Content: ./LandPropertyAnchorProdu/plan.md
---

# Land the grammar foundation

Slug: `LandGrammarFoundation` - from "Land the grammar foundation" (`the` dropped, PascalCased, 21 chars). Siblings: `RebuildComponentSkeleton`, `ExtendPeekAndYamlEnv`, `LandFlowGrammar`, `LandBlockGrammar`, `LandDocumentLayer`, `SweepGrammarConformance`. Grammar section pinned here: section 5 at `test/data/yaml_grammar.md` lines 26-392, section 6 at lines 393-684.

## Goal

Land the section-5 character predicate layer and the section-6 structural productions (indent/line machinery, separators/comments, directives, tag handles/prefixes, properties/anchors) as dead-linked classes, compile-gated, gates green.

## Context

Inherited from `../plan.md` (Level 0): strict full-grammar conformance; ~139 structural classes, one per unique section 6-9 production (D1); charclass predicates named after the 62 section-5 productions (D10); phase-idempotent consume-or-pop states (D3); slot-stack attach (D4); never null child refs (D5); anchors table + model tag field already landed by `ExtendPeekAndYamlEnv`; dead-linked compile gating until the document layer (D15); chunked writes (D14); context discipline (D11). Prerequisites verified by siblings: baseline `Covered: 40/40`, peek trio + `YamlEnv` (view/probes/slot stack/anchor table) inert and green.

Class shape for section-6 leaf/condition productions (locked here): each class is a single-shot or two-phase Fastflow state over the env view. Condition productions (`s-indent(n+1)`, `s-indent-less-than(n+1)`, `s-indent-less-or-equal(0)`, ...) read current line/column via `YamlEnv::Column()`/`LineIndent()` without committing, pop on success; on failure they latch the parser error path per strict conformance (D7) unless the grammar makes failure a normal close (frame-ending conditions return through the parent's phase machine instead - see per-item notes). Whitespace consumers (`s-line-prefix`, `s-separate`, comments) commit exactly what the production defines, nothing more. Starvation anywhere: `Ensure` fails -> `MORE_DATA`.

Parameter collapse (D1): `s-indent(0)`+`s-indent(n+1)` -> class `s_indent` with `size_t n`; the three `s-line-prefix` context instances -> one class with an `EContext` arg; `s-separate`'s six instances -> one class with `EContext { BLOCK_OUT, BLOCK_IN, FLOW_OUT, FLOW_IN, BLOCK_KEY, FLOW_KEY }`; the three `s-separate-lines(n)` and `l-empty(n,c)` forms follow the same pattern.

File grouping (D13): `parser/states/foundational.{h,cpp}` (items 2-3), `parser/states/directives.{h,cpp}` (item 4), `parser/states/tagprops.{h,cpp}` (items 5-6), `parser/charclass.{h,cpp}` (item 1).

Conformance fixtures (D12): `yaml_g_indent_*.yaml`, `yaml_g_sep_*.yaml`, `yaml_g_dir_*.yaml`, `yaml_g_tag_*.yaml`, `yaml_g_prop_*.yaml` (char predicates are exercised through these clusters, not their own rows); each item extends `main.cpp`'s `fixtures[]` with its rows (status + expected root type). Until the document layer (parent item 6) these states are dead-linked and the HEAD scanner answers the fixture - reject-case rows (malformed directive, bad anchor char) will FAIL against HEAD's leniency; that is expected and they are recorded as **pending** in the item notes, per the parent D9 pre-swap gate.

## Land the charclass predicate layer

Refined: child plan `./LandCharclassPredicateLa/plan.md` - write the 62-predicate `charclass.{h,cpp}` pair, then CMake + gates.

## Land the indent and line-break productions

Refined: child plan `./LandIndentAndLineBreakPr/plan.md` - 11 indent/line classes as `foundational.{h,cpp}` part 1, fixture set, CMake + gates.

## Land the separator and comment productions

Refined: child plan `./LandSeparatorCommentProd/plan.md` - 8 separator/comment classes Edit-appended as part 2 of the pair, fixture set, gates.

## Land the directive productions

Refined: child plan `./LandDirectiveProductions/plan.md` - 7 directive classes in new `directives.{h,cpp}`, fixture set, CMake + gates.

## Land the tag handle and prefix productions

Refined: child plan `./LandTagHandlePrefixProdu/plan.md` - 7 tag-handle/prefix classes Edit-appended as part 2 of `directives.{h,cpp}`, fixture set, gates.

## Land the property and anchor productions

Refined: child plan `./LandPropertyAnchorProdu/plan.md` - 8 property/anchor classes in new `tagprops.{h,cpp}`, fixture set, CMake + gates; closes this plan.
