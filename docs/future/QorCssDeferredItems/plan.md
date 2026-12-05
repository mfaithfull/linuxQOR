---
Type: Plan
Title: "qor_css deferred categories"
Parent:
Level: 0
Cursor: 0
Items:
  - Title: Component value model
    Status: Refined
    Content: ./ComponentValueModel/plan.md
  - Title: Comment preservation
    Status: Refined
    Content: ./CommentPreservation/plan.md
  - Title: CSS nesting
    Status: Refined
    Content: ./CssNesting/plan.md
  - Title: Per-at-rule semantics
    Status: Refined
    Content: ./PerAtRuleSemantics/plan.md
  - Title: Selectors Level 4 completion
    Status: Refined
    Content: ./SelectorsLevel4Completion/plan.md
  - Title: cssRules mutation views
    Status: Refined
    Content: ./CssRulesMutationViews/plan.md
  - Title: Error recovery fidelity
    Status: Refined
    Content: ./ErrorRecoveryFidelity/plan.md
---

## Goal

Complete the categories the BuildQorCssLibrary tree deferred, adjusted for what the HTML5DomInterfaces tree already landed: typed component values as a view over canonical text, comment preservation, CSS nesting, per-at-rule semantics, the rest of Selectors Level 4, cssRules mutation with qor_html integration, and bounded spec error-recovery fidelity.

## Context

Origin: user request 5 Dec 2026 - take the `Deferred CSS categories` item of `docs/future/BuildQorCssLibrary/plan.md` (tree terminal, all gates green) and plan its completion as the `QorCssDeferredItems` tree. The user confirmed scope and design choices the same day (D139-D146).

Adjustment for HTML5DomInterfaces (implemented 5 Dec 2026, after the qor_css tree ran): two entries of the deferred list are partly done - D136 landed the Selectors L4 *subset* AST + `parseSelector`, D137 landed `parseDeclarationList`/`serializeDeclarationList`, and `qor_html`'s `CSSStyleDeclaration` live view consumes them. What remains of those entries is the L4 completion beyond the subset and the `cssRules` mutation half of the CSSOM views.

Evidence of what the effort stands on (read 5 Dec 2026):

- Gates green: `QORTestCSS.exe` 37/37 exit 0, `QORTestHTML.exe` 72/72 exit 0, main `QORTest.exe` green.
- Model (`src/components/data/formats/css/model/`): `Stylesheet` (`vector<unique_ptr<Rule>>`), `Rule` base + `RuleType{qualified, at}` with virtual `equals()` + free `operator==` (D118), `QualifiedRule{ m_selector text, m_declarations }`, `AtRule{ m_name, m_prelude text, m_rules, m_declarations }` (D121), `Declaration{ name, value text, important }` defaulted `operator==` (D120/D121); `selector.h` immutable AST (D136 subset) with structural `operator==` on every type.
- Parser: `parser/tokenizerfilter.h/.cpp` `CssTokenizerFilter` hand-written §4 machine (D124) emitting POD `cssTokenValue` (kind, flags, arena offset+length; D123/D126/D132), comments discarded (D116); grammar `states/_1/{stylesheet,declarationlist}`, `states/_2/{qualifiedrule,atrule,declarationlist}`, `states/_3/declaration`, `nodes/` adapters, `states/tokenmatch.h` primitives, `states/recovery.h` drop-rule (D125); `parser/selectorparser.h/.cpp` hand-written recursive descent over the token vector, errors throw `qor::Serious`; `parser/helpers.h` span decoding, `TokenCollectorSink` drains tokens to a vector.
- Generator: `generator/states/{_stylesheet,_qualifiedrule,_atrule,_declaration,_declarationlist,_text}` with D127 context-aware escaping; driven through the D129 Push-pipeline shape.
- Exported entries (`cssparse.h/.cpp`, D136/D137): `parseDeclarationList`, `serializeDeclarationList`, `parseSelector`; the library links `qor_unicodetextfilter qor_stringsource qor_parsersink qor_generatorsource qor_stringsink` for the internal D128 chain; test helpers `cssreader.h`/`csswriter.h` still hand-wire pipelines for whole-stylesheet work.
- `qor_html` consumers: `html/css/cssstyledeclaration.h` live view over the `style` attribute, `html/selectors/` right-to-left matcher over the D136 AST, `html/collections/` live views (D135); `qor_html` links `qor_css`.
- Test app: `test/components/formats/css` (`main.cpp` AppBuilder + `qor::test::Factory`, `parse_tests.cpp roundtrip_tests.cpp selector_tests.cpp`, inline `U"..."` fixtures); gate = build **and run** `QORTestCSS.exe` to exit 0 (D119).

## Decisions

User-confirmed 5 Dec 2026; recorded in `docs/agent/DECISIONS.md`, not restated here:

- D139: scope = the seven deferred categories adjusted for the HTML5DomInterfaces landings - the selector work is the L4 completion beyond the D136 subset, and the CSSOM work is `cssRules` mutation (`CSSStyleDeclaration` already landed via D137).
- D140: component value model keeps text canonical (D114/D126 unchanged) and adds typed `ComponentValue` types, exported `parseComponentValues`/`serializeComponentValues`, and lazily-derived typed views over `Declaration` values and rule preludes.
- D141: per-at-rule semantics land as typed `AtRule` subclasses for `@media`, `@import`, `@font-face`, `@keyframes`, `@supports`; every other at-rule keeps the generic `AtRule`.
- D142: CSS nesting - `QualifiedRule` gains a nested-rules vector and the qualified-rule block parses nested rules; amends D133.
- D143: comment preservation - the tokenizer emits comment tokens, the model stores comments, the generator re-emits them; the round-trip gate now preserves comments; amends D116.
- D144: Selectors L4 completion is bounded to the AST/parser additions (`:where`, `:matches`, `:has`, `:nth-*` with `of S`, the remaining named pseudo-classes) plus the `qor_html` matcher support for them.
- D145: cssRules mutation - `qor_css` gains a model mutation API and exported `parseStylesheet`/`serializeStylesheet`; `qor_html` gains `CSSStyleSheet` and a live `Document.styleSheets` over `<style>` elements.
- D146: error-recovery fidelity is bounded to spec consume-a-rule behavior at top level and in nested blocks, not every §5.4.4 edge; refines D125.

Inherited, linked not restated: D112-D133 (qor_css: CSS Syntax L3, model/parser/generator shape, arena spans, drop-rule, exported entries), D134-D138 (html5dom-interfaces: live views, selector AST split, declaration-list entries, hybrid events), D69 (one substantial class per file), D78 (`cmakebuild` only), D84 (parse -> model -> emit), D86 (component pattern), D96 (`std::u32string`).

## Component value model

D140: typed component values per CSS Syntax §5.3.10 as a *view*, not a replacement: `model/componentvalue.h` `ComponentValue` types (simple components, `Function{name, args}`, `SimpleBlock{kind, value}`), exported `parseComponentValues`/`serializeComponentValues` in `cssparse.h/.cpp` over the existing tokenizer chain, and lazily-derived typed accessors over `Declaration` value text and rule prelude text. Text stays canonical, so the §9 round-trip gate and D126 whitespace preservation are unchanged. Child plan: `./ComponentValueModel/plan.md`.

## Comment preservation

D143 amends D116: the tokenizer stops discarding comments and emits them (token or side-channel - child plan settles), the model stores them where they occur (rule-list `Comment` entries and/or declaration-block slots - child plan settles), and the generator re-emits them verbatim; the existing round-trip fixtures flip from discard to preservation. Child plan: `./CommentPreservation/plan.md`.

## CSS nesting

D142 amends D133: `QualifiedRule` gains `std::vector<std::unique_ptr<Rule>> m_rules` (D120 ownership), `_2/qualifiedrule` parses nested qualified rules and at-rules per CSS Nesting (including `&`), `_qualifiedrule` emits them, and nesting round-trip fixtures land. Child plan: `./CssNesting/plan.md`.

## Per-at-rule semantics

D141: typed `AtRule` subclasses - `MediaRule` (media-query prelude + nested rules), `ImportRule` (prelude parts), `FontFaceRule` (descriptor declarations), `KeyframesRule` (name + keyframe rules), `SupportsRule` (condition + nested rules); `_2/atrule` dispatches on the at-keyword name and parses the typed prelude/block through the D140 component-value view; unknown at-rules keep the generic `AtRule` and the D125 recovery. Child plan: `./PerAtRuleSemantics/plan.md`.

## Selectors Level 4 completion

D144: extend `model/selector.h` + `parser/selectorparser` beyond the D136 subset - `:where`, `:matches`, `:has`, `:nth-*` with `of <S>`, and the remaining named pseudo-classes - and extend the `qor_html` `html/selectors/` matcher to support the additions (`:has` needs the subtree search). Gates: `QORTestCSS.exe` (AST fixtures) and `QORTestHTML.exe` (matcher fixtures). Child plan: `./SelectorsLevel4Completion/plan.md`.

## cssRules mutation views

D145: `qor_css` model mutation API (`insertRule`/`deleteRule`/clear on `Stylesheet`, `QualifiedRule`, `AtRule` - D120 ownership) plus exported `parseStylesheet`/`serializeStylesheet` entries (the D137 shape for whole stylesheets, replacing the test-helper hand-wiring as the public entry); `qor_html` gains a `CSSStyleSheet` wrapper and a live `Document.styleSheets` collection over `<style>` elements with write-back to the element text. Gates: `QORTestCSS.exe` and `QORTestHTML.exe`. Child plan: `./CssRulesMutationViews/plan.md`.

## Error recovery fidelity

D125 refined by D146: spec consume-a-rule behavior per CSS Syntax §5.4.4/§5.4.15 - malformed at-rule preludes and blocks, unbalanced-block handling at top level and inside nested blocks - with drop-rule staying the base recovery; fixtures pin the bounded behavior. Child plan: `./ErrorRecoveryFidelity/plan.md`.

## Handoff

The tree is terminal: every root item is Refined (child plan written, subtree terminal - each child holds only Atomic items with per-item stop conditions). Execution order is the item order above (root `Cursor: 0`); run `/implement` (or `/to-tickets` to fan out) against the chosen child plan:

1. `./ComponentValueModel/plan.md` - foundation: the typed preludes in Per-at-rule semantics ride its view.
2. `./CommentPreservation/plan.md` - tokenizer/model/generator comment plumbing before the block grammar changes; its gate re-runs `QORTestHTML.exe`.
3. `./CssNesting/plan.md` - amends D133; block mutation and nested recovery build on it.
4. `./PerAtRuleSemantics/plan.md` - needs item 1 landed.
5. `./SelectorsLevel4Completion/plan.md` - independent of 1-4; touches `qor_html`, gate runs both test apps.
6. `./CssRulesMutationViews/plan.md` - needs item 3 (nested-block mutation); gate runs both test apps.
7. `./ErrorRecoveryFidelity/plan.md` - last: pins recovery after all grammar changes.

Gates: `QORTestCSS.exe` exit 0 throughout (D119); `QORTestHTML.exe` exit 0 additionally for items 2, 5, and 6.
