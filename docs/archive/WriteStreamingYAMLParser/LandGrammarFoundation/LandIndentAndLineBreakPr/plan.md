---
Type: Plan
Title: "Land the indent and line-break productions"
Parent: "../plan.md"
Level: 2
Cursor: 2
Items:
  - Title: Write foundational pair part 1
    Status: Atomic
    Content:
  - Title: Land the indent fixture set
    Status: Atomic
    Content:
  - Title: Wire foundational and run the gates
    Status: Atomic
    Content:
---

# Land the indent and line-break productions

Slug: `LandIndentAndLineBreakPr` - from "Land the indent and line-break productions" (`the` dropped, PascalCased, `/` -> nothing, 35 chars, capped at 24: tail `oductions` dropped). Siblings in `../plan.md`: charclass, separator/comment, directives, tag handles/prefixes, properties/anchors.

## Goal

Land the 11 indent/line class cluster (grammar section 6, lines 393-684) as part 1 of `parser/states/foundational.{h,cpp}`, plus their conformance fixtures; dead-linked, compile-gated.

## Context

Inherited from `../plan.md` (Level 1): class shape - single-shot or two-phase Fastflow state over the env view; condition productions (`s-indent(n+1)`, `s-indent-less-than(n+1)`, `s-indent-less-or-equal(0)`, ...) read `YamlEnv::Column()`/`LineIndent()` WITHOUT committing, pop on success, latch error on failure per D7 unless the grammar makes failure a normal close (frame-ending conditions return through the parent's phase machine); consumer states commit exactly what the production defines, folding a b-break sequence to one space (or line); starvation -> `Ensure` fails -> `MORE_DATA`. Parameter collapse (D1): `s-indent(0)` + `s-indent(n+1)` -> `s_indent` with `size_t n`; 4 `s-line-prefix` instances -> one class with `EContext`; `l-empty(n,c)` / `b_l_*` forms likewise. Tolerances: root D16, D17 (fixture set + `main.cpp` rows = one action), D14 chunking, D11 grammar range pinned to 393-684. Pre-swap gate rule (root D9): states are dead-linked, HEAD scanner answers fixtures; reject rows expected FAIL, recorded **pending** in these notes.

## Write foundational pair part 1

Atomic: one artifact pair `src/components/protocols/yaml/parser/states/foundational.{h,cpp}` - part 1 = this cluster; separator/comment classes arrive as an Edit-append in sibling plan `LandSeparatorCommentProd`.

Classes (11 unique): `s_indent(n)` [`s-indent(0)`, `s-indent(n+1)`], `s_indent_less_than(n)` [`s-indent-less-than(1)`, `(n+1)`], `s_indent_less_or_equal(n)` [`s-indent-less-or-equal(0)`, `(n+1)`], `s_line_prefix(n,ctx)` [4 instances], `s_block_line_prefix(n)`, `s_flow_line_prefix(n)`, `l_empty(n,c)`, `b_l_trimmed(n,c)`, `b_as_space`, `b_l_folded(n,c)`, `s_flow_folded(n)`. Condition vs consumer semantics per Context. Chunked Write + Edit-append per D14.

Stop condition: 11 classes present in the pair; nothing else touched.

## Land the indent fixture set

Atomic: one fixture action (root D17): `test/data/yaml_g_indent_*.yaml` (valid per unique production, shared fixtures OK for tight chains; reject fixtures for tab-indentation and over-indent cases) + `test/components/protocols/yaml/main.cpp` `fixtures[]` rows (status `parse`/`error` + expected root type; existing 40 rows untouched).

Stop condition: fixture files + rows added; reject rows noted **pending** (dead-linked).

## Wire foundational and run the gates

Atomic: one gate action (root D16): CMake `add_library` line for `parser/states/foundational.cpp`, build, gates.

Build targets + error grep per root D9; run both exes from their Debug dirs.

Stop condition: grep empty, `Covered: 40/40` unchanged, JSON exit 0, new `yaml_g_indent_*` rows logged pending.

Executed green 21 Nov 2026. Gates: build grep empty; `Covered: 46/47` = all 40 original rows green + 6/7 new grammar rows green; JSON exit 0. **Pending**: `yaml_g_indent_tab.yaml` (tab-indentation reject) - HEAD's lenient scanner parses it (root=mapping) where strict conformance must error; resolves at the swap. Note: new source files need `cmake -S . -B cmakebuild` reconfigure before the build (ZERO_CHECK does not reliably pick up added files).
