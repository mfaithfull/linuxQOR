---
Type: Plan
Title: "Land the flow grammar states"
Parent: "../plan.md"
Level: 1
Cursor: 0
Items:
  - Title: Land the double-quoted scalar productions
    Status: Refined
    Content: ./LandDoubleQuotedScalarPr/plan.md
  - Title: Land the single-quoted scalar productions
    Status: Refined
    Content: ./LandSingleQuotedScalarPr/plan.md
  - Title: Land the plain scalar productions
    Status: Refined
    Content: ./LandPlainScalarProductio/plan.md
  - Title: Land the alias sequence and content productions
    Status: Refined
    Content: ./LandAliasSequenceAndCont/plan.md
  - Title: Land the flow mapping productions
    Status: Refined
    Content: ./LandFlowMappingProductio/plan.md
  - Title: Land the flow pair productions
    Status: Refined
    Content: ./LandFlowPairProductions/plan.md
---

# Land the flow grammar states

Slug: `LandFlowGrammar` - from "Land the flow grammar states" (`the` dropped, PascalCased, 15 chars). Siblings: `RebuildComponentSkeleton`, `ExtendPeekAndYamlEnv`, `LandGrammarFoundation`, `LandBlockGrammar`, `LandDocumentLayer`, `SweepGrammarConformance`. Grammar section pinned here: section 7 at `test/data/yaml_grammar.md` lines 685-1164.

## Goal

Land the section-7 productions - quoted/plain scalar chains, alias node, `in-flow`, flow sequence/mapping/pair entries, content/node dispatchers - as dead-linked classes, compile-gated, original 40 rows green.

## Context

Inherited from `../plan.md` (Level 0): strict conformance (D7); one class per unique production, parameterized variants collapse to args (D1); charclass predicates (D10) and section-6 foundational/directive/tagprops classes already landed by `LandGrammarFoundation`; phase-idempotent states (D3); slot-stack attach (D4); never null child refs (D5); anchor table + tag field on `model::yaml::Value` (D8); dead-link compile gating (D15); chunked writes (D14); context discipline (D11).

Reference material (NOT compiled): the prior attempt's `parser/states/scalar.{h,cpp}` (484 lines) and `parser/states/flow.{h,cpp}` (582 lines) survive untracked and carry proven semantics for escape handling (`\xNN`/`\uNNNN`, `''` doubling), multiline folding, and attachment - grep them for behavior, but the class decomposition below replaces their shape. Their known fixes stay relevant: the null-container guard in a collection's finish (`Wrap` must create the container if never opened), and value-kind tagging so each resume point is idempotent.

Production shapes to honor (grammar 685-1164, quote the RHS while writing): scalar leaf chains own their text accumulation and, at finish, write a `model::yaml::Value` (string type) into the pending property application on the env (anchor/tag from `c_ns_properties`) and attach through the parent-pushed slot (D4) - never popping it. `e_scalar`/`e_node` are the empty-node productions: they finish with a null value (or empty flow collection per grammar). `c_ns_alias_node` resolves the name through the env anchor table and attaches the SAME model node (D8); unknown anchor = error (D7). Collection entry classes build `model::yaml::Pair`/push into the parent collection through slots; the content/node dispatchers (`ns_flow_content`, `ns_flow_node`, `c-flow-json-node`, `ns-flow-yaml-node`) choose children by lookahead only (D2).

File grouping (D13): `parser/states/flow_quoted.{h,cpp}` (items 1-3), `parser/states/flow_collections.{h,cpp}` (items 4-6).

Conformance fixtures (D12): `yaml_g_dq_*`, `yaml_g_sq_*`, `yaml_g_plain_*`, `yaml_g_seq_*`, `yaml_g_fmap_*`, `yaml_g_pair_*` rows added per item; reject rows (unclosed quote at EOS, bad escape, unterminated flow) expected FAIL-pending until the swap (parent D9).

## Land the double-quoted scalar productions

Refined: child plan `./LandDoubleQuotedScalarPr/plan.md` - 11 DQ classes as `flow_quoted.{h,cpp}` part 1, fixture set, CMake + gates.

## Land the single-quoted scalar productions

Refined: child plan `./LandSingleQuotedScalarPr/plan.md` - 8 SQ classes + `e_scalar`/`e_node` as part 2 (Edit-append), fixture set, gates.

## Land the plain scalar productions

Refined: child plan `./LandPlainScalarProductio/plan.md` - 10 plain classes as part 3 (Edit-append series), fixture set, gates.

## Land the alias sequence and content productions

Refined: child plan `./LandAliasSequenceAndCont/plan.md` - 11 alias/sequence/content/dispatcher classes as new `flow_collections.{h,cpp}` part 1, fixture set, CMake + gates.

## Land the flow mapping productions

Refined: child plan `./LandFlowMappingProductio/plan.md` - 10 flow-mapping classes as part 2 (Edit-append), fixture set, gates.

## Land the flow pair productions

Refined: child plan `./LandFlowPairProductions/plan.md` - 6 flow-pair classes as part 3 (Edit-append), fixture set, gates over both flow files; closes this plan.
