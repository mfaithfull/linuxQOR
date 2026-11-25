---
Type: Plan
Title: "Land the flow mapping productions"
Parent: "../plan.md"
Level: 2
Cursor: 3
Items:
  - Title: Append flow mapping classes
    Status: Atomic
    Content:
  - Title: Land the flow mapping fixture set
    Status: Atomic
    Content:
  - Title: Run the gates on flow mapping cluster
    Status: Atomic
    Content:
---

# Land the flow mapping productions

Slug: `LandFlowMappingProductio` - from "Land the flow mapping productions" (`the` dropped, PascalCased, 26 chars, capped at 24: tail `ns` dropped). Siblings in `../plan.md`: double-quoted, single-quoted, plain, alias/sequence/content, flow pair.

## Goal

Land the 10 flow-mapping classes (grammar section 7) as part 2 of `parser/states/flow_collections.{h,cpp}`, plus their fixtures; dead-linked, compile-gated.

## Context

Inherited from `../plan.md` (Level 1): entry classes build `model::yaml::Pair`s / push into the parent collection through slots (D4, `MapPair` slot per entry); null-container guard at finish; dispatch by lookahead only (D2); grammar range pinned 685-1164. Tolerances: root D16, D17, D14 (Edit-append on part-1 tail). Pre-swap rule (root D9): reject rows logged **pending**.

## Append flow mapping classes

Atomic: one Edit-append onto the existing pair `parser/states/flow_collections.{h,cpp}` (created by sibling `LandAliasSequenceAndCont`).

Classes (10 unique): `c_flow_mapping(n,c)`, `ns_s_flow_map_entries(n,c)`, `ns_flow_map_entry(n,c)`, `ns_flow_map_explicit_entry(n,c)`, `ns_flow_map_implicit_entry(n,c)`, `ns_flow_map_yaml_key_entry(n,c)`, `c_ns_flow_map_empty_key_entry(n,c)`, `c_ns_flow_map_separate_value(n,c)`, `c_ns_flow_map_json_key_entry(n,c)`, `c_ns_flow_map_adjacent_value(n,c)`. Explicit `? key : value` entries are first-class here; `:` separation strict at EOS (no lenient close, D7).

Stop condition: 10 classes present in the pair; sequence/content classes untouched.

## Land the flow mapping fixture set

Atomic: one fixture action (root D17): `test/data/yaml_g_fmap_*.yaml` (implicit `{a: 1}`, JSON `{a:1}`, explicit `{? k : v}`, empty-key entry, adjacent-value JSON form; rejects: missing colon, unterminated `{` at EOS, expecting `error`) + `main.cpp` `fixtures[]` rows (existing rows untouched).

Stop condition: fixture files + rows added; reject rows noted **pending**.

## Run the gates on flow mapping cluster

Atomic: one gate action (root D16): build (no new CMake) + both exes from their Debug dirs.

Stop condition: error grep empty, `Covered: 40/40` unchanged, JSON exit 0, new `yaml_g_fmap_*` rows logged pending.
