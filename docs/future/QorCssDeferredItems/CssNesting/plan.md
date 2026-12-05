---
Type: Plan
Title: "CSS nesting"
Parent: "../plan.md"
Level: 1
Cursor: 0
Items:
  - Title: QualifiedRule nested-rules member
    Status: Atomic
    Content:
  - Title: Qualified-rule block grammar
    Status: Atomic
    Content:
  - Title: Generator nested emission
    Status: Atomic
    Content:
  - Title: QORTestCSS nesting gate
    Status: Atomic
    Content:
---

## Goal

CSS Nesting (D142 amends D133): a qualified rule's block holds nested qualified rules and at-rules beside its declarations - model member, grammar, generator, and round-trip fixtures.

## Context

Inherited from the parent plan (5 Dec 2026):

- Parent goal: complete the BuildQorCssLibrary deferred categories on the finished, green `qor_css`; this item lifts D133's declarations-only qualified block before per-at-rule semantics and cssRules mutation build on the block shape.
- Locked decisions: D139 (scope), D142 (nesting - this plan), D140/D141/D143/D144/D145/D146 (siblings). Inherited from qor_css: D114 (preludes as raw text - `&` is a `delim` token inside prelude text, no special handling), D118 (structural `operator==`), D120 (child rules via `vector<unique_ptr<Rule>>`, move-only), D121 (at-rule blocks keep the two vectors - the shape this plan copies), D122-D125 (grammar shape, drop-rule - amended: a nested rule in a qualified block is no longer a parse error), D126-D127 (arena-span text, generator escaping), D133 (amended here). Inherited: D69, D78, D84, D86.
- Sibling root items: Component value model (Refined); Comment preservation (Refined - comment capture in the block grammar lands before this plan runs); Per-at-rule semantics; Selectors Level 4 completion; cssRules mutation views; Error recovery fidelity.

Evidence of the qor_css state (read 5 Dec 2026):

- `model/qualifiedrule.h`: `QualifiedRule{ m_selector text, m_declarations }` - no rules vector yet; `equals()` compares selector + declarations.
- The mixed-block machinery already exists for at-rules: `parser/states/_2/atrule.cpp` builds a block from nested `qualifiedrule`s, at-rules, and `_3/declaration`s (it includes `nodes/qualifiedrule.h`, `nodes/declaration.h`, `zeroormore.h`, `anyoneof.h`); `_2/qualifiedrule.cpp` peeks the run and fails a rule when a top-level `;` precedes any `{` so "an enclosing mixed list fall[s] through to the declaration" - the disambiguation precedent.
- `generator/states/_atrule.cpp` iterates the two block vectors; `_qualifiedrule.cpp` emits selector + declarations only.
- Gates today: `QORTestCSS.exe` green incl. the D133 drop-rule fixture (a nested rule inside a qualified block currently drops the rule - that fixture flips).

## Decisions

Choices this plan locks:

- **Model**: `QualifiedRule` gains `std::u32string`-free `std::vector<std::unique_ptr<Rule>> m_rules` exactly as `AtRule` has it (D120/D121 shape); `equals()` compares it; the class stays move-only.
- **Grammar**: `_2/qualifiedrule`'s block becomes the same mixed list `_2/atrule` uses - declarations, nested qualified rules, nested at-rules (recursion through the existing states); a nested rule is no longer a D125 drop-rule trigger (D133 amended). Declaration-vs-rule disambiguation per CSS Nesting: an `ident` run followed by `:` is a declaration, otherwise a nested rule - the existing `_2/declarationlist`/`anyoneof` fall-through already encodes this.
- **`&` and nesting selectors**: no special case - `&` is a `delim` token and the prelude-run concatenation (D126) keeps it in the nested rule's selector text verbatim; the library does not resolve `&` (that is a consumer/matcher concern).
- **Generator**: `_qualifiedrule` emits declarations then nested rules (canonical order; the §9 gate is model equality per D118, so source interleaving of declarations and rules is not preserved - same policy as at-rule blocks today).
- **Depth**: nesting is recursive with no depth cap; the grammar recursion is bounded by the block structure.

## QualifiedRule nested-rules member

Add `std::vector<std::unique_ptr<Rule>> m_rules` to `model/qualifiedrule.h` (D120 ownership, move ops, `equals()` comparison); update the `// doc:` mirror doc if it exists. Stop condition: `qor_css` builds.

## Qualified-rule block grammar

Rework `parser/states/_2/qualifiedrule.cpp` and `parser/nodes/qualifiedrule.h` so the block parses the mixed declarations + nested-rules list reusing the `_2/atrule` block machinery (`_3/declaration`, nested `qualifiedrule`/`atrule`, `zeroormore`/`anyoneof`); remove the D133 nested-rule drop path. Update the D133 drop-rule fixture in `test/components/formats/css/parse_tests.cpp` (nested rule in a qualified block now parses) in this item - the gate stays green. Stop condition: `qor_css` builds and `QORTestCSS.exe` exits 0.

## Generator nested emission

Extend `generator/states/_qualifiedrule.cpp` to emit `m_rules` after the declarations (structural `{`/`}`/`;` pushes as in `_atrule`). Stop condition: `qor_css` builds.

## QORTestCSS nesting gate

Add `test/components/formats/css/parse_tests.cpp` fixtures: nested qualified rule, nested at-rule (`@media` inside a rule), `&`-prefixed nested selector, mixed declarations + nested rules, doubly-nested rule; add `roundtrip_tests.cpp` fixtures for each (model equality after serialize + re-parse). Gate run (D78): build `qor_css QORTestCSS`, run `QORTestCSS.exe`. Stop condition: exit 0 with the nesting fixtures included.
