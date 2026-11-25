---
Type: Plan
Title: "Land the literal and folded content productions"
Parent: "../plan.md"
Level: 2
Cursor: 3
Items:
  - Title: Append literal and folded classes
    Status: Atomic
    Content:
  - Title: Land the literal and folded fixture set
    Status: Atomic
    Content:
  - Title: Run the gates on block scalar clusters
    Status: Atomic
    Content:
---

# Land the literal and folded content productions

Slug: `LandLiteralFoldedContent` - from "Land the literal and folded content productions" (`the` dropped, PascalCased, 35 chars, capped at 24: tail `Productions` dropped). Siblings in `../plan.md`: header/chomping, block collection entries.

## Goal

Land the 11 literal/folded content classes (grammar section 8) as part 2 of `parser/states/block_scalars.{h,cpp}`, plus their fixtures; dead-linked, compile-gated.

## Context

Inherited from `../plan.md` (Level 1): content text accumulates into the env-owned string, finishes as a string `Value` through the parent slot (D4); folding tables - more-indented lines keep breaks, blank runs fold to breaks - follow the grammar and prior `blockscalar.cpp` behavior (grep only); trailing comments via `l_trail_comments` (part 1); grammar range pinned 1165-1490. Tolerances: root D16, D17, D14 (Edit-append on part-1 tail). Pre-swap rule (root D9): new rows logged **pending**; old-suite `|`/`>` gap rows must be green at the swap.

## Append literal and folded classes

Atomic: one Edit-append onto the existing pair `src/components/protocols/yaml/parser/states/block_scalars.{h,cpp}` (created by sibling `LandBlockHeaderChompingP`).

Classes (11 unique): `l_nb_literal_text(n)`, `b_nb_literal_next(n)`, `l_literal_content(n,t)`, `s_nb_folded_text(n)`, `l_nb_folded_lines(n)`, `s_nb_spaced_text(n)`, `b_l_spaced(n)`, `l_nb_spaced_lines(n)`, `l_nb_same_lines(n)`, `l_nb_diff_lines(n)`, `l_folded_content(n,t)`. Semantics per Context.

Stop condition: 11 classes present in the pair; header classes untouched.

## Land the literal and folded fixture set

Atomic: one fixture action (root D17): `test/data/yaml_g_lit_*.yaml` + `test/data/yaml_g_fold_*.yaml` (clip/strip/keep on non-empty content, more-indented lines, blank-line runs, trailing comments on the header line) + `main.cpp` `fixtures[]` rows (existing rows untouched).

Stop condition: fixture files + rows added; reject rows noted **pending**.

## Run the gates on block scalar clusters

Atomic: one gate action (root D16): build (no new CMake) + both exes from their Debug dirs - compiles both parts of the pair together.

Stop condition: error grep empty, `Covered: 40/40` unchanged, JSON exit 0, new `yaml_g_lit_*`/`yaml_g_fold_*` rows logged pending.

## Execution (green)

Session ses_e00f2d120ffeCz0r75EnKe683D. All 11 classes appended to
`parser/states/block_scalars.{h,cpp}` (header part-1 classes untouched; the
missing part-1 namespace close was added at the end of part 2). Lookahead
helpers `LiteralLineAt`/`FoldedLineAt`/`SpacedLineAt`/`EmptyBlockLineOffAt`/
`ScanBlankLinesAt` joined the file's anonymous namespace. Content frames
(`l_literal_content`, `l_folded_content`) own the accumulated `std::string`
themselves (flow_quoted precedent) and attach via
`AttachCompleted(MakeString(text))` (D4/D8); chain classes take `std::string*`.
Fold tables: 0 blanks -> one space, k blanks -> k line feeds; spaced joins
and blank lines contribute one line feed each; `b-l-folded` consumed via the
foundational class with the blanks counted by the pusher (flow_quoted
pattern). 18 fixtures added (`yaml_g_lit_*` 9, `yaml_g_fold_*` 9) with rows
appended to `main.cpp fixtures[]`. Gates: QORTestYAML/QORTestJSON built
clean (no new CMake), JSON exit 0; `Covered: 121/142` - 16/18 new rows pass,
the two tab-reject rows (`yaml_g_lit_tab`, `yaml_g_fold_tab`) logged
**pending** like the sibling `yaml_g_hdr_tab_block` (HEAD scanner is lenient);
the 40 original rows unchanged and green.

