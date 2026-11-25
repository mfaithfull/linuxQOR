---
Type: Plan
Title: "Land the flow pair productions"
Parent: "../plan.md"
Level: 2
Cursor: 3
Items:
  - Title: Append flow pair classes
    Status: Atomic
    Content:
  - Title: Land the pair fixture set
    Status: Atomic
    Content:
  - Title: Run the gates on both flow files
    Status: Atomic
    Content:
---

# Land the flow pair productions

Slug: `LandFlowPairProductions` - from "Land the flow pair productions" (`the` dropped, PascalCased, 23 chars, under the cap). Siblings in `../plan.md`: double-quoted, single-quoted, plain, alias/sequence/content, flow mapping.

## Goal

Land the 6 flow-pair classes (grammar section 7) as part 3 of `parser/states/flow_collections.{h,cpp}`, plus their fixtures; closes the flow-grammar plan.

## Context

Inherited from `../plan.md` (Level 1): a `?` entry may be a flow pair (`? [a,b] : v`); pairs attach a `model::yaml::Pair` whose key half holds the pair node (D4 slot attach); lookahead-only dispatch (D2); grammar range pinned 685-1164. Tolerances: root D16, D17, D14 (Edit-append on part-2 tail). Pre-swap rule (root D9): reject rows logged **pending**.

## Append flow pair classes

Atomic: one Edit-append onto the existing pair `parser/states/flow_collections.{h,cpp}` (parts 1-2 landed by siblings).

Classes (6 unique): `ns_flow_pair(n,c)`, `ns_flow_pair_entry(n,c)`, `ns_flow_pair_yaml_key_entry(n,c)`, `c_ns_flow_pair_json_key_entry(n,c)`, `ns_s_implicit_yaml_key(c)`, `c_s_implicit_json_key(c)`. Semantics per Context.

Stop condition: 6 classes present in the pair; mapping classes untouched.

## Land the pair fixture set

Atomic: one fixture action (root D17): `test/data/yaml_g_pair_*.yaml` (`? [a,b] : v`, implicit single-pair flow forms; rejects expecting `error`) + `main.cpp` `fixtures[]` rows (existing rows untouched).

Stop condition: fixture files + rows added; reject rows noted **pending**.

## Run the gates on both flow files

Atomic: one gate action (root D16): build (no new CMake) + both exes from their Debug dirs - the pass compiles all three `flow_collections` parts and both `flow_quoted` parts together.

Stop condition: error grep empty, `Covered: 40/40` unchanged, JSON exit 0, new `yaml_g_pair_*` rows logged pending - flow grammar complete.
