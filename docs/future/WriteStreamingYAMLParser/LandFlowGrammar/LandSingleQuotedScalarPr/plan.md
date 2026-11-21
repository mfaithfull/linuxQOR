---
Type: Plan
Title: "Land the single-quoted scalar productions"
Parent: "../plan.md"
Level: 2
Cursor: 3
Items:
  - Title: Append single-quoted classes
    Status: Atomic
    Content:
  - Title: Land the single-quoted fixture set
    Status: Atomic
    Content:
  - Title: Run the gates on single-quoted cluster
    Status: Atomic
    Content:
---

# Land the single-quoted scalar productions

Slug: `LandSingleQuotedScalarPr` - from "Land the single-quoted scalar productions" (`the` dropped, PascalCased, `-` stripped, 33 chars, capped at 24: tail `oductions` dropped). Siblings in `../plan.md`: double-quoted, plain, alias/sequence/content, flow mapping, flow pair.

## Goal

Land the 8 single-quoted classes plus the two empty productions (grammar section 7) as part 2 of `parser/states/flow_quoted.{h,cpp}`, plus their fixtures; dead-linked, compile-gated.

## Context

Inherited from `../plan.md` (Level 1): scalar chain semantics (accumulate, finish to string `Value`, apply pending property, attach through parent slot without popping, D4); `''` doubling is the only escape; `e_scalar`/`e_node` finish with a null value (or empty flow collection per grammar); grammar range pinned 685-1164; reference `parser/states/scalar.{h,cpp}` for folding behavior (grep only). Tolerances: root D16, D17, D14 (Edit-append on part-1 tail). Pre-swap rule (root D9): reject rows logged **pending**.

## Append single-quoted classes

Atomic: one Edit-append onto the existing artifact pair `parser/states/flow_quoted.{h,cpp}` (created by sibling `LandDoubleQuotedScalarPr`).

Classes (8 unique + 2 empty): `nb_single_char`, `ns_single_char`, `c_single_quoted(n,c)`, `nb_single_text(ctx)` [3 instances], `nb_single_one_line`, `nb_ns_single_in_line`, `s_single_next_line(n)`, `nb_single_multi_line(n)` - plus `e_scalar`, `e_node` (finish as empty/null per grammar).

Stop condition: all 10 present in the pair; double-quoted classes untouched.

## Land the single-quoted fixture set

Atomic: one fixture action (root D17): `test/data/yaml_g_sq_*.yaml` (`''` doubling, folded multiline, leading/trailing spaces kept; rejects: unclosed quote at EOS expecting `error`) + `main.cpp` `fixtures[]` rows (existing rows untouched).

Stop condition: fixture files + rows added; reject rows noted **pending**.

## Run the gates on single-quoted cluster

Atomic: one gate action (root D16): build (no new CMake) + both exes from their Debug dirs.

Stop condition: error grep empty, `Covered: 40/40` unchanged, JSON exit 0, new `yaml_g_sq_*` rows logged pending.

## Notes

- Built `QORTestJSON` and `QORTestYAML` with no error/fatal/Build FAILED matches.
- `QORTestYAML` reported `Covered: 74/82`; all six `yaml_g_sq_*` parse fixtures passed (`doubling`, `folded`, `spaces`, `backslash`, `in_seq`, `empty`).
- `yaml_g_sq_unclosed.yaml` is pending pre-swap: the fixture parsed as `string` but is declared as an `error` reject row, matching the pre-swap reject rule.
- `QORTestJSON` exited `0`.
