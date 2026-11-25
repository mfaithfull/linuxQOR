---
Type: Plan
Title: "Land the separator and comment productions"
Parent: "../plan.md"
Level: 2
Cursor: 3
Items:
  - Title: Append separator and comment classes
    Status: Atomic
    Content:
  - Title: Land the separator fixture set
    Status: Atomic
    Content:
  - Title: Run the gates on separator cluster
    Status: Atomic
    Content:
---

# Land the separator and comment productions

Slug: `LandSeparatorCommentProd` - from "Land the separator and comment productions" (`the` dropped, PascalCased, 31 chars, capped at 24: tail `uctions` dropped). Siblings in `../plan.md`: charclass, indent/line-break, directives, tag handles/prefixes, properties/anchors.

## Goal

Land the 8 separator/comment class cluster (grammar section 6) as part 2 of `parser/states/foundational.{h,cpp}`, plus their fixtures; dead-linked, compile-gated.

## Context

Inherited from `../plan.md` (Level 1): whitespace consumers commit exactly what the production defines, nothing more; comments consume to end-of-line exactly; starvation -> `Ensure` fails -> `MORE_DATA`; parameter collapse (D1): `s-separate`'s six instances -> one class with `EContext { BLOCK_OUT, BLOCK_IN, FLOW_OUT, FLOW_IN, BLOCK_KEY, FLOW_KEY }`. Uses charclass predicates `c_ws`/`c_w` families (landed by sibling `LandCharclassPredicateLa`). Grammar range pinned 393-684 (section 6). Tolerances: root D16, D17, D14 (Edit-append on part-1 tail, not a Write). Pre-swap rule (root D9): new rows logged **pending** against HEAD leniency.

## Append separator and comment classes

Atomic: one Edit-append onto the existing artifact pair `src/components/protocols/yaml/parser/states/foundational.{h,cpp}` (created by sibling `LandIndentAndLineBreakPr`).

Classes (8 unique): `s_separate_in_line`, `s_separate(n,ctx)` [6 instances], `s_separate_lines(n)`, `c_nb_comment_text`, `b_comment`, `s_b_comment`, `l_comment`, `s_l_comments`. Whitespace runs commit via charclass predicates; comments consume to end-of-line exactly.

Stop condition: 8 classes present in the pair; part-1 classes untouched.

## Land the separator fixture set

Atomic: one fixture action (root D17): `test/data/yaml_g_sep_*.yaml` (comment fixtures: inline comment after scalar, comment-only line, trailing spaces before `#`; reject fixtures for comment-before-space cases) + `main.cpp` `fixtures[]` rows (existing rows untouched).

Stop condition: fixture files + rows added; reject rows noted **pending**.

## Run the gates on separator cluster

Atomic: one gate action (root D16): build (no new CMake - pair already wired) + both exes from their Debug dirs.

Stop condition: error grep empty, `Covered: 40/40` unchanged, JSON exit 0, new `yaml_g_sep_*` rows logged pending.

Execution (green): 8 classes Edit-appended as part 2 of `foundational.{h,cpp}` (header + cpp paired, 19/19 classes); helpers `WsRunLen`/`BreakLenAt`/`CommentLineUnit`/`SeparateLinesPhase` file-local peek-then-commit; no CMake change (pair already wired). Fixtures `yaml_g_sep_{inline,line,blank,eof_comment,hash_value}.yaml` + 5 rows. Deviation: the planned "comment-before-space" reject (`a: 1#c`) is valid YAML under the strict grammar (`#` without s-separate is plain-scalar text, value `1#c`), so it is a parse row, not a reject row; no new pending rows in this cluster. Gates: build grep empty; `Covered: 51/52` (only pre-existing `yaml_g_indent_tab.yaml` pending); JSON exit 0. Run exes from their own Debug dirs (fixture paths are relative to the exe).
