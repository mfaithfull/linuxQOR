---
Type: Plan
Title: "Land the alias sequence and content productions"
Parent: "../plan.md"
Level: 2
Cursor: 3
Items:
  - Title: Write flow_collections pair part 1
    Status: Atomic
    Content:
  - Title: Land the sequence fixture set
    Status: Atomic
    Content:
  - Title: Wire flow_collections and run the gates
    Status: Atomic
    Content:
---

# Land the alias sequence and content productions

Slug: `LandAliasSequenceAndCont` - from "Land the alias sequence and content productions" (`the` dropped, PascalCased, 38 chars, capped at 24: tail `entProductions` dropped). Siblings in `../plan.md`: double-quoted, single-quoted, plain, flow mapping, flow pair.

## Goal

Land alias, `in-flow`, flow-sequence and content/node dispatcher classes (grammar section 7) as part 1 of `parser/states/flow_collections.{h,cpp}`, plus their fixtures; dead-linked, compile-gated.

## Context

Inherited from `../plan.md` (Level 1): `c_ns_alias_node` resolves through the env anchor table and attaches the SAME model node (D8), unknown anchor = error (D7); collection finish wraps with the null-container guard (`Wrap` creates the container if never opened); dispatchers choose children by lookahead only (D2); sequence pushes ONE `SeqItem` slot per sequence, reused across sibling entries (D4); grammar range pinned 685-1164; reference `parser/states/flow.{h,cpp}` for attachment behavior (grep only). Tolerances: root D16, D17, D14 (chunked Write). Pre-swap rule (root D9): reject rows (unterminated flow) logged **pending**.

## Write flow_collections pair part 1

Atomic: one artifact pair `src/components/protocols/yaml/parser/states/flow_collections.{h,cpp}` (chunked per D14); parts 2-3 are sibling plans.

Classes (11 unique): `c_ns_alias_node`, `in_flow(n,ctx)` [4 instances], `c_flow_sequence(n,c)`, `ns_s_flow_seq_entries(n,c)`, `ns_flow_seq_entry(n,c)`, `ns_flow_yaml_content(n,c)`, `c_flow_json_content(n,c)`, `ns_flow_content(n,c)`, `ns_flow_yaml_node(n,c)`, `c_flow_json_node(n,c)`, `ns_flow_node(n,c)`. Sequence flow per Context: `c_flow_sequence` opens `[`, pushes entries, finish wraps with null-container guard; entries push `ns_flow_seq_entry` per comma, each dispatching through the content classes.

Stop condition: 11 classes present in the pair; nothing else touched.

## Land the sequence fixture set

Atomic: one fixture action (root D17): `test/data/yaml_g_seq_*.yaml` (empty `[]`, nested sequences, alias nodes resolving to the same node, JSON-style; rejects: unterminated `[` at EOS, unknown anchor, expecting `error`) + `main.cpp` `fixtures[]` rows (existing rows untouched).

Stop condition: fixture files + rows added; reject rows noted **pending**.

## Wire flow_collections and run the gates

Atomic: one gate action (root D16): CMake `add_library` line for `parser/states/flow_collections.cpp`, build, both exes from their Debug dirs.

Stop condition: error grep empty, `Covered: 40/40` unchanged, JSON exit 0, new `yaml_g_seq_*` rows logged pending.
