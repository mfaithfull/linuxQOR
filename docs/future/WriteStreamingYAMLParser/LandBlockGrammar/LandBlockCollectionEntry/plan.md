---
Type: Plan
Title: "Land the block collection entry productions"
Parent: "../plan.md"
Level: 2
Cursor: 3
Items:
  - Title: Write block_collections pair
    Status: Atomic
    Content:
  - Title: Land the block collection fixture set
    Status: Atomic
    Content:
  - Title: Wire block_collections and run the gates
    Status: Atomic
    Content:
---

# Land the block collection entry productions

Slug: `LandBlockCollectionEntry` - from "Land the block collection entry productions" (`the` dropped, PascalCased, 34 chars, capped at 24: tail `Productions` dropped). Siblings in `../plan.md`: header/chomping, literal/folded. Closes the block-grammar plan.

## Goal

Land the 11 block-collection entry classes (grammar section 8) in `parser/states/block_collections.{h,cpp}`, plus their fixtures; dead-linked, compile-gated.

## Context

Inherited from `../plan.md` (Level 1): entry classes own one frame position (column `n` from the parent), dispatch key/value nodes through the flow content classes and section-9 node dispatchers with `MapPair`/`SeqItem` slots (D4), end the frame on a line whose column is below `n` (strict: column mismatch inside a block scalar is text, not structure); parameter collapse: `seq-space(n,BLOCK-OUT|BLOCK-IN)` -> one class with a context flag (D1); explicit `?`/`:` block entries are first-class; reference `parser/states/block.h` frame/phase shape (grep only); grammar range pinned 1165-1490. Tolerances: root D16, D17, D14. Pre-swap rule (root D9): new rows logged **pending**; old-suite block mapping/sequence gap rows must be green at the swap.

## Write block_collections pair

Atomic: one artifact pair `src/components/protocols/yaml/parser/states/block_collections.{h,cpp}` (single Write).

Classes (11 unique): `c_l_block_seq_entry(n)`, `ns_l_compact_sequence(n)`, `seq_space(n,BLOCK-OUT|BLOCK-IN)`, `ns_l_block_map_entry(n)`, `c_l_block_map_explicit_entry(n)`, `c_l_block_map_explicit_key(n)`, `l_block_map_explicit_value(n)`, `ns_l_block_map_implicit_entry(n)`, `ns_s_block_map_implicit_key`, `c_l_block_map_implicit_value(n)`, `ns_l_compact_mapping(n)`. Frame semantics per Context.

Stop condition: 11 classes present in the pair; nothing else touched.

## Land the block collection fixture set

Atomic: one fixture action (root D17): `test/data/yaml_g_bseq_*.yaml` + `yaml_g_bmap_*.yaml` + `yaml_g_compact_*` (nested block sequences/mappings, explicit `? k`/`: v` entries with no old-suite coverage, compact `- ` entries under a key, sibling-at-same-column; rejects: bad indentation continuation, tab-indented entry, expecting `error`) + `main.cpp` `fixtures[]` rows (existing rows untouched).

Stop condition: fixture files + rows added; reject rows noted **pending**.

Done 21 Nov 2026: 12 fixtures (`yaml_g_bseq_{basic,nested,bad_indent,tab}`, `yaml_g_bmap_{basic,explicit,explicit_novalue,explicit_collkey,empty_value}`, `yaml_g_compact_{seq,map,seqvalue}`) + `fixtures[]` rows. Run: `Covered: 130/154`, no old-row regressions. **Pending**: `yaml_g_bseq_bad_indent` + `yaml_g_bseq_tab` (HEAD lenient parse) and `yaml_g_compact_seq` (HEAD drops the key, yields `sequence` not `mapping` - D7 fix at swap).

## Wire block_collections and run the gates

Atomic: one gate action (root D16): CMake `add_library` line for `parser/states/block_collections.cpp`, build (compiles both block pairs), both exes from their Debug dirs.

Stop condition: error grep empty, `Covered: 40/40` unchanged, JSON exit 0, new `yaml_g_bseq_*`/`yaml_g_bmap_*`/`yaml_g_compact_*` rows logged pending - block grammar complete.

Done 21 Nov 2026: CMake `add_library` gained `parser/states/block_collections.cpp` after `block_scalars.cpp`; build error grep empty (block pairs compile). YAML `Covered: 130/154` - all 24 FAILs are `yaml_g_*` grammar rows (21 prior pending + 3 logged above), original 40 rows green. QORTestJSON exit 0 (~105 s).
