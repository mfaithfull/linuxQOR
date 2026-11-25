---
Type: Plan
Title: "Factor the live duplicates"
Parent: "../plan.md"
Level: 1
Cursor: 4
Items:
  - Title: Land the block node chain base
    Status: Atomic
    Content:
  - Title: Unify the quoted scalar wrappers
    Status: Atomic
    Content:
  - Title: Extend the block header scan use
    Status: Atomic
    Content:
  - Title: Collapse the marker probe triplicate
    Status: Atomic
    Content:
---

# FactorLiveDuplicates

Slug: `FactorLiveDuplicates` (20 chars; no collision).

## Goal

Factor the four live duplicate clusters of review §2.1, §2.3-2.5 onto the existing base-class pattern, behaviour frozen, `QORTestYAML` green after each factor - only after the deletion and conformance plans have landed the tree lean (review §4 stage 4). §2.2 (flow key-entry clones) already landed with the SplitStates tree (root decision 8) and is not an item here.

## Context

Inherited from `../plan.md`: behaviour frozen here (pure refactor - any grammar-behaviour change discovered is recorded, not silently fixed); gate = build `QORTestYAML` + run from its own Debug directory; cmake regen after `CMakeLists.txt` changes; `// doc:` line + contract doc for every edited/new source file (new base classes get contract docs recording why the shared machine exists). Base-class pattern already in use: `states/base/flow_entry_chain_base.cpp` (the review's `flow_entry_frame_base.cpp` does not exist), `states/flow/mapping/entry/flow_value_chain_base.cpp`, `states/base/*_probe_base.cpp`, `states/base/flow_key_entry_frame_base.cpp`. Bases live in the folder of the deepest group that needs them, or `parser/states/base/` when more than one group does (SplitStates decision 2).

## Land the block node chain base

§2.1, 4x ~70 lines (~280 total): `states/blocks/mapping/explicit/c_l_block_map_explicit_key.cpp`, `states/blocks/mapping/explicit/l_block_map_explicit_value.cpp`, `states/blocks/mapping/implicit/c_l_block_map_implicit_value.cpp`, `states/blocks/sequence/c_l_block_seq_entry.cpp` repeat the properties -> tag/anchor/alias/e-node chain. Factor into a `BlockNodeChainBase` (pattern: `states/base/flow_entry_chain_base.cpp` / `states/flow/mapping/entry/flow_value_chain_base.cpp`); rebase the four states onto it, delete the duplicated chains. Gate green.

## Unify the quoted scalar wrappers

§2.3: `c_single_quoted` vs `c_double_quoted` (~85 duplicate lines) in `states/flow/quoted/scalar/`. Factor the shared wrapper (open-quote scan, close probe, frame plumbing) into a quoted-scalar base in `states/flow/quoted/`; the escape/fold differences stay in the leaves. Note `states/flow/quoted/single/single_quoted_frame_base.cpp` already exists - extend/reuse that shape rather than inventing a parallel base. Gate green.

## Extend the block header scan use

§2.4: the block-scalar content/line states under `states/blocks/scalar/{folded,literal,spaced,lines}/` (the review's `c_l_block_scalar.cpp` does not exist - re-locate by symbol), `states/base/block_shape_probe_base.cpp`/`block_scalar_line_shape_base.cpp`/`block_scalar_content_frame_base.cpp` (the review's `block_scalar_probe_base.cpp` does not exist) duplicate the indent/header scan. The review's `BlockHeaderLenAt` does not exist - the live header machinery is `states/blocks/scalar/header/c_b_block_header.cpp` + the `states/base/` block-scalar bases: pick the one shared scan there (or add it), then every duplicated scan becomes a call to it. Gate green.

## Collapse the marker probe triplicate

§2.5: `YamlEnv::PeekDocMarker` (`parser/env.cpp:306`), `PeekDashSpace` (:1081) and the private `DotsMarkerAt` (`states/document/stream/l_yaml_stream.cpp:124`) run the same "marker at col 0 + follower check" algorithm three times. Collapse to one implementation (env private helper or `frame_helpers.h`); the three call sites delegate. Line numbers have moved after the deletions - re-locate by symbol. Gate green; §2 live-factor list then closed (§2.6 landed in `../DeleteDeadPredicatesAux/plan.md`, §2.8 resolved by deletion).
