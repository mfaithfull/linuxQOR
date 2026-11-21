---
Type: Plan
Title: "Land the property and anchor productions"
Parent: "../plan.md"
Level: 2
Cursor: 0
Items:
  - Title: Write tagprops pair
    Status: Atomic
    Content:
  - Title: Land the property fixture set
    Status: Atomic
    Content:
  - Title: Wire tagprops and run the gates
    Status: Atomic
    Content:
---

# Land the property and anchor productions

Slug: `LandPropertyAnchorProdu` - from "Land the property and anchor productions" (`the` dropped, PascalCased, 29 chars, capped at 24: tail `ctions` dropped). Siblings in `../plan.md`: charclass, indent/line-break, separator/comment, directives, tag handles/prefixes.

## Goal

Land the 8 property/anchor classes (grammar section 6) in `parser/states/tagprops.{h,cpp}`, plus their fixtures; dead-linked, compile-gated. Closes the grammar-foundation plan.

## Context

Inherited from `../plan.md` (Level 1) and root D8: `c_ns_properties` reads anchor-then-tag or tag-then-anchor per grammar and writes both into the env's pending property (anchor string, tag string) that node classes later apply - the property classes do NOT attach values. Anchor names validate charset via `ns_anchor_char`; tag resolution (shorthand handle lookup, verbatim URI, `!!` core-schema) consults the env handle table (landed by `LandTagHandlePrefixProductions`) and stores the resolved tag string on the finished node's model `Value` (tag field from `ExtendPeekAndYamlEnv`). Grammar range pinned 393-684. Tolerances: root D16, D17, D14 (single chunk). Pre-swap rule (root D9): reject rows logged **pending**.

## Write tagprops pair

Atomic: one artifact pair `src/components/protocols/yaml/parser/states/tagprops.{h,cpp}`.

Classes (8 unique): `c_ns_properties(n,c)`, `c_ns_tag_property`, `c_verbatim_tag`, `c_ns_shorthand_tag`, `c_non_specific_tag`, `c_ns_anchor_property`, `ns_anchor_char`, `ns_anchor_name`. Semantics per Context.

Stop condition: 8 classes present in the pair; nothing else touched.

## Land the property fixture set

Atomic: one fixture action (root D17): `test/data/yaml_g_prop_*.yaml` (`&a`-anchored nodes, verbatim `!<tag>`, `!` non-specific, bad anchor char expecting `error`) + `main.cpp` `fixtures[]` rows (existing rows untouched).

Stop condition: fixture files + rows added; reject rows noted **pending**.

## Wire tagprops and run the gates

Atomic: one gate action (root D16): CMake `add_library` line for `parser/states/tagprops.cpp`, build, both exes from their Debug dirs.

Stop condition: error grep empty, `Covered: 40/40` unchanged, JSON exit 0, new `yaml_g_prop_*` rows logged pending - grammar foundation complete.
