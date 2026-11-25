---
Type: Plan
Title: "Fix the three conformance bugs"
Parent: "../plan.md"
Level: 1
Cursor: 3
Items:
  - Title: Fix s-l-comments after a directive
    Status: Atomic
    Content:
  - Title: Fix cross-line properties separate
    Status: Atomic
    Content:
  - Title: Fix the alias-name predicate
    Status: Atomic
    Content:
---

# FixThreeConformanceBugs

Slug: `FixThreeConformanceBugs` (23 chars; no collision).

## Goal

Fix the three probe-confirmed grammar non-conformances of review §3.1-3 (one HIGH, two MEDIUM), each landed with its probe fixture promoted to a permanent `yaml_g_*` regression row expecting `parse`.

## Context

Inherited from `../plan.md`: these are the only behaviour changes in the first two stages; fixtures are the regression record (decision 4) - the review's temporary probe fixtures become permanent rows in `test/data` + a row in `test/components/protocols/yaml/main.cpp`; gate = build `QORTestYAML` + run from its own Debug directory; `// doc:` line + contract doc for every edited source file; grammar reference `test/data/yaml_grammar.md` by pinned grep ranges only. Runs after both deletion plans so the fixes land on the lean tree.

## Fix s-l-comments after a directive

§3.1 HIGH. Grammar: `l-directive ::= c-directive … s-l-comments`; `s-l-comments ::= ( s-b-comment | <start-of-line> ) l-comment*` - comment/blank lines may follow a directive and sit between directives. Code: `states/directives/entry/l_directive.cpp` (single `CommentLineUnit` call, ~:223; the review's :219-242 has drifted) calls `CommentLineUnit` exactly once; `states/document/stream/l_directive_document.cpp` (not `directives/entry/` as the review says) then requires `---` immediately after each directive. Fix: replace the single-unit tail with the existing `l-comment*` greedy loop from `states/structure/separator/separator_lines_phase_base.cpp` (~:45-59); in the directive-document path, skip comment/blank lines before the `---` probe. Fixture: `%YAML 1.2\n#c\n---\nx` parses; add a blank/comment-between-directives fixture. Gate green with the new rows covered.

## Fix cross-line properties separate

§3.2 MEDIUM. Grammar: `s-separate(n,c)` may be `s-l-comments s-flow-line-prefix(n)`; `s-flow-line-prefix(n) ::= s-indent(n) s-separate-in-line?`. Code: `states/properties/tag/c_ns_properties.cpp:77` consumes the whole `s_white` run of the next content line *before* the indent check at :95-103, so `sp = RunLenAt(s_space)` is always 0 and `sp < n -> return 0` fires for every `n >= 1`; only `n == 0` works. Fix: measure the content-line indent *before* consuming white - the review's `IndentAt`/`states/base/frame_helpers.h` do not exist; use the live indent machinery (`states/base/indent_shape_probe_base`, the `s_flow_line_prefix` mirror shape in `states/base/`) - re-locate by symbol. Fixture: `a: !t\n  &b v` parses. Gate green.

## Fix the alias-name predicate

§3.3 MEDIUM. Grammar: `ns-anchor-char ::= ns-char - c-flow-indicator`; `:` is not a flow indicator. Code: `parser/env.cpp` `ReadNameToken` (~:939) with `AliasStop` (~:962) stops at `:` (so `*a:b` reads name `a`) and does not stop at `[`/`{` (so `*a[b]` over-extends); control chars other than white are accepted. `AnchorStop` already exists as an `ENameStop` enum value (`env.h:168`) and `ReadNameToken` branches on it (~:954); the registration path `states/properties/anchor_property_probe_base.cpp` (`AnchorChar` = `ns_char && !c_flow_indicator`, not under `anchor/`) is grammar-faithful, so `&a:b` stores `a:b` while `*a:b` looks up `a` -> unresolved alias -> `Serious`. Fix: align `AnchorStop`'s stop set (white, `[`, `{`, `}`, `,`, EOS) and make `ReadAlias` (~:1050) use `AnchorStop` instead of `AliasStop`, so registration and alias read share one predicate. Fixture: `{a: &a:b 1, b: *a:b}` parses. Gate green; fixture count after this item is the bar for the remaining plans.
