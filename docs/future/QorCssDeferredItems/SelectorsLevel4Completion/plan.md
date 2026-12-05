---
Type: Plan
Title: "Selectors Level 4 completion"
Parent: "../plan.md"
Level: 1
Cursor: 0
Items:
  - Title: Selector AST additions
    Status: Atomic
    Content:
  - Title: Selector parser additions
    Status: Atomic
    Content:
  - Title: qor_html matcher additions
    Status: Atomic
    Content:
  - Title: Selector completion gates
    Status: Atomic
    Content:
---

## Goal

Complete Selectors Level 4 beyond the D136 subset (D144): `:where`, `:matches`, `:has`, `:nth-*` with `of <S>`, and the remaining named pseudo-classes in the qor_css AST/parser, plus `qor_html` matcher support for them.

## Context

Inherited from the parent plan (5 Dec 2026):

- Parent goal: complete the BuildQorCssLibrary deferred categories on the finished, green `qor_css`; the selector half of the deferred list landed as the D136 subset in the HTML5DomInterfaces tree - this item completes it.
- Locked decisions: D139 (scope - selector work is the L4 completion), D144 (bounded addition set - this plan), D140/D141/D142/D143/D145/D146 (siblings). Inherited from qor_css: D136 (AST in qor_css, hand-written recursive descent over the token vector, errors throw `qor::Serious`), D115/D96 (`std::u32string`, case folding is the matcher's job), D118 (structural `operator==`); from html5dom-interfaces: D135 (live `NodeList` for `querySelectorAll`), the TraversalAndSelectors landing (right-to-left matcher + structural pseudos in `html/selectors/`). Inherited: D69, D78, D84, D86.
- Sibling root items: cssRules mutation views; Error recovery fidelity.

Evidence of the selector state (read 5 Dec 2026):

- `model/selector.h`: `SelectorList`/`ComplexSelector` (compounds + parallel combinator vector)/`CompoundSelector`/`SimpleSelector{ kind, name, AttributeSelector, Nth, m_arguments vector<SelectorList> }` - `:not()` holds one `ComplexSelector` wrapped in a list, `:is()` the full list; every type has defaulted `operator==`; `ComplexSelector` has no leading-combinator slot (relative selectors unrepresentable).
- `parser/selectorparser.h/.cpp`: recursive descent over the token vector; implemented subset per the CssSelectorAst plan Decisions (incl. `an+b` absorbing the tokenizer's sign folding); anything outside the subset is a parse error (`qor::Serious`).
- `html/selectors/`: right-to-left matcher over the AST - case-insensitive HTML tag names, id/class/attribute matching over the sgml attribute accessors, structural pseudos (`:first-child`, `:nth-*` etc.); `querySelector`/`querySelectorAll`/`matches` on `Document`/`Element`/`DocumentFragment`.
- Gates today: `QORTestCSS.exe` green incl. 11 selector fixtures; `QORTestHTML.exe` 72/72 incl. selector matcher fixtures.

## Decisions

Choices this plan locks:

- **AST additions** (minimal, `model/selector.h`): `ComplexSelector` gains a leading-combinator slot (`bool m_hasLeading` + `SelectorCombinator m_leading`) so `:has()`'s relative selectors (`> .x`, `+ .x`, `~ .x`, descendant) are representable - unused elsewhere; `:where`/`:matches` reuse the `:is()` argument mechanism (`m_arguments`), `:nth-*` with `of S` stores `Nth` + `m_arguments[0] = S`, `:has(S)` stores the relative list in `m_arguments` - no new classes. All functional and named pseudo-classes stay `SimpleSelectorKind::PseudoClass` discriminated by `m_name` (stored as parsed, case preserved - the matcher folds), exactly how `:is`/`:not` work today; no new `SimpleSelectorKind` values, so `:is(a)` vs `:where(a)` stay distinguishable by name.
- **Parser additions** (`parser/selectorparser.cpp`): accept functional `:where`/`:matches` (alias of `:is`), `:has` (relative selector list - leading combinator allowed), `of <S>` on the four `:nth-*` functional pseudos; accept the named set `:any-link`, `:link`, `:visited`, `:focus`, `:focus-visible`, `:focus-within`, `:hover`, `:active`, `:target`, `:checked`, `:disabled`, `:enabled`, `:read-only`, `:read-write`, `:placeholder-shown`, `:default`, `:valid`, `:invalid`, `:in-range`, `:out-of-range`, `:required`, `:optional`, `:current`, `:past`, `:future` as zero-argument `PseudoClass` entries; unknown pseudo-classes still throw. Functional `:lang()`/`:dir()` and `:nth-col`/`:nth-last-col` stay out of scope (still parse errors).
- **Matcher support** (`html/selectors/`): `:where`/`:matches` match like `:is` (specificity is not modeled); `:has(S)` matches when any descendant (or the leading-combinator-restricted relation) matches the relative list; `:nth-*(an+b of S)` indexes among siblings matching `S`; state-backed pseudos map to DOM state - `:checked`/`:default` via the input/option checked state, `:disabled`/`:enabled`/`:required`/`:optional`/`:read-only`/`:read-write` via the disabled/readonly/required attributes and control element kinds, `:any-link`/`:link` via `a`/`link`/`area` with `href`; stateless-in-this-model pseudos (`:visited`, `:focus*`, `:hover`, `:active`, `:target`, `:valid`-family, `:placeholder-shown`, `:current`/`:past`/`:future`) parse but never match (documented in the matcher header).
- **No specificity model**: the AST stays specificity-free; `:where`'s zero specificity is unobservable without one.

## Selector AST additions

Add the leading-combinator slot to `ComplexSelector` in `model/selector.h` (comparison updated); note the `:has`/`of S` argument conventions in the header comment. Stop condition: `qor_css` and `qor_html` build.

## Selector parser additions

Extend `parser/selectorparser.cpp` per Decisions: `:where`/`:matches`/`:has` functional handling (relative list with leading combinator), `of <S>` on the `:nth-*` pseudos, the named pseudo-class acceptance set. Stop condition: `qor_css` builds.

## qor_html matcher additions

Extend the `html/selectors/` matcher per Decisions: `:where`/`:matches`, `:has` with the relative-combinator subtree search, `of S` nth indexing, the state-backed pseudo-class set, and the never-match set with the header comment; keep the right-to-left structure. Stop condition: `qor_html` builds.

## Selector completion gates

Add `test/components/formats/css/selector_tests.cpp` fixtures: `:where(a, b)`, `:matches(...)`, `:has(> .x)`/`:has(.y)` AST shape, `:nth-child(2n of .x)`, named pseudo-class acceptance, unknown-pseudo still throws; add `test/components/formats/html/` selector fixtures for the matcher set (`:has` both directions, `of S`, `:checked`/`:disabled`/`:any-link` on fixture DOM, never-match pseudos). Gate run (D78): build `qor_css QORTestCSS qor_html QORTestHTML`, run `QORTestCSS.exe` then `QORTestHTML.exe`. Stop condition: both exit 0 with the new fixtures included.
