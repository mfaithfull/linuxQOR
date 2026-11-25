---
Type: Plan
Title: "Land the block header and chomping productions"
Parent: "../plan.md"
Level: 2
Cursor: 3
Items:
  - Title: Write block_scalars pair part 1
    Status: Atomic
    Content:
  - Title: Land the header fixture set
    Status: Atomic
    Content:
  - Title: Wire block_scalars and run the gates
    Status: Atomic
    Content:
---

# Land the block header and chomping productions

Slug: `LandBlockHeaderChompingP` - from "Land the block header and chomping productions" (`the` dropped, PascalCased, 34 chars, capped at 24: tail `roductions` dropped). Siblings in `../plan.md`: literal/folded, block collection entries.

## Goal

Land the 8 block-header/chomping classes (grammar section 8, lines 1165-1490) as part 1 of `parser/states/block_scalars.{h,cpp}`, plus their fixtures; dead-linked, compile-gated.

## Context

Inherited from `../plan.md` (Level 1): the `n` parameter is current block indentation, handed down by the pushing class; states read column via `YamlEnv::Column()`/`LineIndent()` without backtracking (D2); tab-indented lines are an error (D7) via `s_block_line_prefix`; parameter collapse (D1): `c-chomping-indicator(STRIP/KEEP/CLIP)` -> one class with a chomp-mode arg, likewise `b-chomped-last`, `l-chomped-empty`. Reference (NOT compiled): prior `parser/states/blockscalar.{h,cpp}` chomping behavior - clip one trailing break, strip none, keep all (grep only). Tolerances: root D16, D17, D14 (chunked Write). Pre-swap rule (root D9): new rows logged **pending**; the old suite's `|`/`>` gap rows must be green at the swap.

## Write block_scalars pair part 1

Atomic: one artifact pair `src/components/protocols/yaml/parser/states/block_scalars.{h,cpp}` (chunked per D14); part 2 is sibling `LandLiteralFoldedContent`.

Classes (8 unique): `c_b_block_header(t)`, `c_indentation_indicator`, `c_chomping_indicator(STRIP|KEEP|CLIP)` [3 instances], `b_chomped_last(STRIP|CLIP|KEEP)` [3], `l_chomped_empty(n,STRIP|CLIP|KEEP)` [3], `l_strip_empty(n)`, `l_keep_empty(n)`, `l_trail_comments(n)`. Header parses `[indent][chomp]` in either order, both absent allowed, second indicator character = error (strict, D7); header result (mode, indent, chomp) carried on `YamlEnv` state for the content classes.

Stop condition: 8 classes present in the pair; nothing else touched.

## Land the header fixture set

Atomic: one fixture action (root D17): `test/data/yaml_g_hdr_*.yaml` (empty block scalars with each chomp mode, explicit indentation indicator, both indicators in either order; rejects: second indicator char, tab-indented block line, expecting `error`) + `main.cpp` `fixtures[]` rows (existing rows untouched).

Stop condition: fixture files + rows added; reject rows noted **pending**.

## Wire block_scalars and run the gates

Atomic: one gate action (root D16): CMake `add_library` line for `parser/states/block_scalars.cpp`, build, both exes from their Debug dirs.

Stop condition: error grep empty, `Covered: 40/40` unchanged, JSON exit 0, new `yaml_g_hdr_*` rows logged pending.

Execution (green) 21 Nov 2026: 8 classes landed as part 1 of `parser/states/block_scalars.{h,cpp}` (608-line cpp; header pair included, D16 single artifact): `EChomp` enum (Strip=-1/Clip=0/Keep=1) + `c_b_block_header(n)`, `c_indentation_indicator`, `c_chomping_indicator(mode)`, `b_chomped_last(mode,text)`, `l_chomped_empty(n,mode,text)`, `l_strip_empty(n)`, `l_keep_empty(n,text)`, `l_trail_comments(n)`. Header result carried on `YamlEnv` slots `m_blockScalarParentIndent`/`m_blockScalarExplicitDigit`/`m_blockScalarChomp` for part 2; header chain runs `s-b-comment` via `foundational.h` - a second indicator char is left unconsumed for `s-b-comment` to reject (strict D7). Fixtures `yaml_g_hdr_{clip,strip,keep,indent,indent_chomp,chomp_indent,root_literal,keep_empty}.yaml` parse rows + `yaml_g_hdr_{double_chomp,double_indent,tab_block}.yaml` reject rows, 11 rows total. Gates: build error grep empty; `Covered: 105/124` - all 40 original rows green, all 8 new parse rows green (HEAD scanner); pending rejects (D9, HEAD leniency parses where strict grammar must error): 3 new `yaml_g_hdr_{double_chomp,double_indent,tab_block}` + 16 pre-existing (indent_tab, dir_yaml_bad, dir_yaml_bare, tag_dup, prop_bad_anchor, dq_unclosed, dq_bad_escape, sq_unclosed, plain_reserved, plain_double_colon, seq_unterminated, seq_unknown_anchor, fmap_missing_colon, fmap_unterminated, pair_two_pairs, pair_key_line). JSON exit 0. Child complete; parent LandBlockGrammar Cursor -> 1.
