---
Type: Plan
Title: "Land the block grammar states"
Parent: "../plan.md"
Level: 1
Cursor: 0
Items:
  - Title: Land the block header and chomping productions
    Status: Refined
    Content: ./LandBlockHeaderChompingP/plan.md
  - Title: Land the literal and folded content productions
    Status: Refined
    Content: ./LandLiteralFoldedContent/plan.md
  - Title: Land the block collection entry productions
    Status: Refined
    Content: ./LandBlockCollectionEntry/plan.md
---

# Land the block grammar states

Slug: `LandBlockGrammar` - from "Land the block grammar states" (`the` dropped, PascalCased, 16 chars). Siblings: `RebuildComponentSkeleton`, `ExtendPeekAndYamlEnv`, `LandGrammarFoundation`, `LandFlowGrammar`, `LandDocumentLayer`, `SweepGrammarConformance`. Grammar section pinned here: section 8 at `test/data/yaml_grammar.md` lines 1165-1490.

## Goal

Land the section-8 productions - block scalar header/chomping chain, literal and folded content chains, block sequence/mapping entry productions and compact collections - as dead-linked classes, compile-gated, original 40 rows green.

## Context

Inherited from `../plan.md` (Level 0): strict conformance (D7); one class per unique production with parameter variants collapsed (D1); charclass + section-6 + section-7 classes already landed; phase-idempotent consume-or-pop (D3); slot-stack attach (D4); never null child refs (D5); anchor table + tag field (D8); dead-link compile gating (D15); chunked writes (D14); context discipline (D11).

Indentation is the heart of this section: the `n` parameter is the current block indentation level, handed down by the pushing class through the constructor; states read the column from `YamlEnv::Column()`/`LineIndent()` without backtracking (D2). Tab-indented block lines are an error (D7) - `s_block_line_prefix` (landed in `LandGrammarFoundation`) rejects the tab case; these classes rely on that.

Reference material (NOT compiled): the prior attempt's `parser/states/blockscalar.{h,cpp}` (274 lines) carries proven chomping/folding behavior (clip one trailing break, strip none, keep all; `>` folds same-indent lines to spaces, blank-line runs to breaks) and `parser/states/block.h` (89 lines) the frame/phase shape - grep for behavior; the class decomposition below replaces their shape. `c-chomping-indicator(STRIP/KEEP/CLIP)` collapses to one class with a chomp-mode arg, likewise `b-chomped-last` and `l-chomped-empty`; `seq-space(n,BLOCK-OUT|BLOCK-IN)` collapses with a context flag.

File grouping (D13): `parser/states/block_scalars.{h,cpp}` (items 1-2), `parser/states/block_collections.{h,cpp}` (item 3).

Conformance fixtures (D12): `yaml_g_hdr_*`, `yaml_g_lit_*`, `yaml_g_fold_*`, `yaml_g_bseq_*`, `yaml_g_bmap_*`, `yaml_g_compact_*`; rows added per item, FAIL-pending until the swap (parent D9). Include the old suite's gap cases (`|`, `>` in flow, block mapping/sequence) - their original rows must be green at the swap.

## Land the block header and chomping productions

Refined: child plan `./LandBlockHeaderChompingP/plan.md` - 8 header/chomping classes as `block_scalars.{h,cpp}` part 1, fixture set, CMake + gates.

## Land the literal and folded content productions

Refined: child plan `./LandLiteralFoldedContent/plan.md` - 11 literal/folded classes Edit-appended as part 2, fixture set, gates.

## Land the block collection entry productions

Refined: child plan `./LandBlockCollectionEntry/plan.md` - 11 block-collection entry classes in new `block_collections.{h,cpp}`, fixture set, CMake + gates; closes this plan.
