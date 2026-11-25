---
Type: Plan
Title: "Land the double-quoted scalar productions"
Parent: "../plan.md"
Level: 2
Cursor: 3
Items:
  - Title: Write flow_quoted pair part 1
    Status: Atomic
    Content:
  - Title: Land the double-quoted fixture set
    Status: Atomic
    Content:
  - Title: Wire flow_quoted and run the gates
    Status: Atomic
    Content:
---

# Land the double-quoted scalar productions

Slug: `LandDoubleQuotedScalarPr` - from "Land the double-quoted scalar productions" (`the` dropped, PascalCased, `-` stripped, 33 chars, capped at 24: tail `oductions` dropped). Siblings in `../plan.md`: single-quoted, plain, alias/sequence/content, flow mapping, flow pair.

## Goal

Land the 11 double-quoted scalar classes (grammar section 7, lines 685-1164) as part 1 of `parser/states/flow_quoted.{h,cpp}`, plus their fixtures; dead-linked, compile-gated.

## Context

Inherited from `../plan.md` (Level 1): scalar leaf chains own their text accumulation and at finish write a string `model::yaml::Value`, apply the env's pending property (anchor/tag), attach through the parent-pushed slot WITHOUT popping (D4); phase-idempotent (D3); never null child refs (D5); strict conformance - invalid escape = error (D7); grammar range pinned 685-1164, quote the RHS while writing; reference (NOT compiled): prior `parser/states/scalar.{h,cpp}` for escape/folding behavior. Tolerances: root D16, D17, D14 (chunked Write + Edit-append). Pre-swap rule (root D9): reject rows (unclosed quote at EOS, bad escape) expected FAIL, logged **pending**.

## Write flow_quoted pair part 1

Atomic: one artifact pair `src/components/protocols/yaml/parser/states/flow_quoted.{h,cpp}` (chunked per D14); parts 2-3 are sibling plans.

Classes (11 unique): `nb_double_char`, `ns_double_char`, `c_double_quoted(n,c)`, `nb_double_text(n,ctx)` [FLOW-OUT/FLOW-IN/BLOCK-KEY/FLOW-KEY instances], `nb_double_one_line`, `s_double_escaped(n)`, `s_double_break(n)`, `nb_ns_double_in_line`, `s_double_next_line(n)`, `nb_double_multi_line(n)`, `c_quoted_quote`. Escape table per grammar (`\a \b \t \n \v \f \r \e \N \_ \L \P \" \/ \\ \0 \x \u \U`, invalid escape = error); break-folding via `s_double_break`/`nb_double_multi_line` collapses to a single space unless the break is escaped.

Stop condition: 11 classes present in the pair; nothing else touched.

## Land the double-quoted fixture set

Atomic: one fixture action (root D17): `test/data/yaml_g_dq_*.yaml` (escapes, `\xNN`/`\uNNNN`, folded multiline, escaped break; rejects: unclosed quote at EOS, bad escape, expecting `error`) + `main.cpp` `fixtures[]` rows (existing rows untouched).

Stop condition: fixture files + rows added; reject rows noted **pending**.

## Wire flow_quoted and run the gates

Atomic: one gate action (root D16): CMake `add_library` line for `parser/states/flow_quoted.cpp`, build, both exes from their Debug dirs.

Stop condition: error grep empty, `Covered: 40/40` unchanged, JSON exit 0, new `yaml_g_dq_*` rows logged pending.

## Notes (executed 21 Nov 2026, green)

Gate run: build error grep empty; `Covered: 68/75` - all 40 original rows green, the 6 new `yaml_g_dq_*` parse rows green via the HEAD scanner; pending rejects (FAIL, D9): `yaml_g_dq_unclosed.yaml` (unclosed quote at EOS), `yaml_g_dq_bad_escape.yaml` (unknown escape) - strict-ness lands at the swap. Pre-existing pending rejects from LandGrammarFoundation unchanged (5 rows). JSON exit 0.
