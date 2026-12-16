---
Type: Plan
Title: "Comment preservation"
Parent: "../plan.md"
Level: 1
Cursor: 5
Items:
  - Title: Tokenizer comment tokens
    Status: Atomic
    Content:
  - Title: Comment model type and slots
    Status: Atomic
    Content:
  - Title: Generator comment re-emission
    Status: Atomic
    Content:
  - Title: Grammar comment capture
    Status: Atomic
    Content:
  - Title: QORTestCSS comment gate
    Status: Atomic
    Content:
---

## Goal

Comments survive the pipeline end to end (D143 amends D116): the tokenizer emits them, the model stores them in every position they occur, the generator re-emits them verbatim, and the §9 round-trip gate now preserves comments.

## Context

Inherited from the parent plan (5 Dec 2026):

- Parent goal: complete the BuildQorCssLibrary deferred categories on the finished, green `qor_css`; this item makes comments first-class before CSS nesting and per-at-rule semantics build on the block grammar.
- Locked decisions: D139 (scope), D143 (comment preservation - this plan), D140/D141/D142/D144/D145/D146 (siblings). Inherited from qor_css: D112-D133 - especially D116 (comments discarded - amended here), D123/D126 (POD `cssTokenValue` items, arena spans, model text ≈ source minus comments - amended to source including comments), D131 (`!important` detected by the value-run state scanning tokens), D132 (delimiter-inclusive spans), D118 (structural `operator==`), D120 (ownership), D125 (drop-rule), D127 (generator escaping), D128/D129 (pipeline shapes). Inherited from html5dom-interfaces: D135/D137 (`CSSStyleDeclaration` consumes `parseDeclarationList`/`serializeDeclarationList` - its values may now carry comments). Inherited: D69, D78, D84, D86.
- Sibling root items: Component value model (Refined - `parseComponentValues`/`SelectorParser` consume token vectors and must skip comment tokens); CSS nesting; Per-at-rule semantics; Selectors Level 4 completion; cssRules mutation views; Error recovery fidelity.

Evidence of the qor_css state (read 5 Dec 2026):

- `parser/tokenizerfilter.cpp` `CommentHandler` (lines 1021-1066) consumes `/*...*/` code points and emits **no token**; an unterminated comment at EOF emits nothing (spec: parse error, comment runs to EOF).
- Grammar states collect token runs and concatenate arena spans into prelude/value text (`_2/qualifiedrule.cpp` peeks the run, pushes `m_tokens`, `ConsumeItems(decision)`); `states/tokenmatch.h` holds the structural match primitives every state uses.
- Model: `RuleType{qualified, at}` (`model/rulemodel.h`); `Declaration{name, value, important}` defaulted `operator==`; `QualifiedRule{m_selector, m_declarations}`; `AtRule{m_name, m_prelude, m_rules, m_declarations}`; `Stylesheet`/`AtRule` rule vectors hold `unique_ptr<Rule>`.
- Generator: `_stylesheet`/`_atrule` iterate rule vectors, `_declaration` emits `name: value` + ` !important`, `_qualifiedrule`/`_atrule` emit blocks; `_text` carries D127 escaping.
- Gates today: `QORTestCSS.exe` 37/37 (incl. comment-discard parse fixtures), `QORTestHTML.exe` 72/72 (incl. `CSSStyleDeclaration` fixtures over `parseDeclarationList`).

## Decisions

Choices this plan locks:

- **Tokenizer**: `CommentHandler` emits a `comment` token kind (new in `parser/tokens.h`) whose arena span is the whole `/*...*/` text including delimiters (D132 shape); an unterminated comment emits a `comment` token running to EOF (spec parse error tolerated, text preserved).
- **Skip plumbing**: `states/tokenmatch.h` structural match primitives skip `comment` tokens transparently, so existing grammar states see the same structural stream; the hand-written vector consumers (`SelectorParser`, `ComponentValueParser` if landed) skip `comment` entries; the `_3/declaration` value-run state's `!important` scan (D131) skips them too.
- **Storage** (three positions, one new type):
  - rule-list positions (top level, at-rule blocks, and after CSS nesting the qualified blocks): `model/comment.h` `Comment : Rule` with `RuleType::comment` and the full comment text; `RuleType` gains `comment`; `Stylesheet`/`AtRule` rule vectors already hold any `Rule`.
  - between declarations in a block: `Declaration` gains `std::u32string m_comment` - the comment text immediately preceding the declaration, empty when none (defaulted `operator==` still works; the D137 `parseDeclarationList` consumers see it). Several consecutive comments collapse into one string, concatenated in source order with the comment delimiters kept (`/*a*/ /*b*/` -> `/*a*//*b*/`); re-parsing the serialized text yields the same string, so model equality holds.
  - before a block's `}` with no following declaration: `QualifiedRule`/`AtRule` gain `std::u32string m_trailingComment`.
- **Prelude/value text includes comment spans**: the prelude/value run concatenation appends `comment` token spans like any other token, so comments inside preludes and declaration values live in the canonical text for free; D126's "model text ≈ source minus comments" becomes "model text ≈ source including comments". This also covers a comment between a qualified rule's selector and its `{` - it lands in the selector text, and `parseSelector`/`SelectorParser` skipping comment tokens (Tokenizer item) keeps such text re-parseable.
- **Generator**: comment text is emitted verbatim (delimited content needs no D127 escaping) - `_stylesheet`/`_atrule` emit `Comment` rules, `_declaration` emits `m_comment` before the declaration, `_qualifiedrule`/`_atrule` emit `m_trailingComment` before `}`.
- **qor_html impact accepted**: `CSSStyleDeclaration` values may now contain comment text (spec-faithful component values); no `qor_html` code change unless its fixtures fail - the gate re-runs `QORTestHTML.exe` to prove it.

## Tokenizer comment tokens

Change `parser/tokenizerfilter.cpp` `CommentHandler` to emit the `comment` token (full-span, EOF-unterminated case included), add the kind to `parser/tokens.h` + `cssTokenNames`, and make `states/tokenmatch.h` skip `comment` tokens in structural matching; make `parser/selectorparser.cpp` (and `componentvalueparser.cpp` if present) skip `comment` entries in their token vectors. Keep this item behavior-neutral: filter `comment` tokens out of the prelude/value/selector run-text concatenation (the `_2/qualifiedrule`/`_2/atrule`/`_3/declaration` run machinery) so existing text is unchanged - the capture item flips concatenation to include them. Stop condition: `qor_css` builds and `QORTestCSS.exe` exits 0 with the existing fixtures unchanged.

## Comment model type and slots

Create `model/comment.h` (`Comment : Rule`, `RuleType::comment`, full text, `equals()`), add `comment` to `RuleType` in `model/rulemodel.h`, add `Declaration::m_comment` and `QualifiedRule`/`AtRule` `m_trailingComment` (equals()/comparison updated), aggregate `comment.h` in `css.h`. Model-only: no grammar change. Stop condition: `qor_css` builds and `QORTestCSS.exe` exits 0 (behavior unchanged until capture lands).

## Generator comment re-emission

Extend `generator/states/_stylesheet`, `_atrule`, `_qualifiedrule`, `_declaration` to emit `Comment` rules, `m_comment`, and `m_trailingComment` verbatim per Decisions. Behavior-neutral until capture fills the slots. Stop condition: `qor_css` builds and `QORTestCSS.exe` exits 0 with the existing fixtures unchanged.

## Grammar comment capture

Make `_1/stylesheet`, `_2/atrule`, `_2/qualifiedrule`, `_2/declarationlist` capture comments into the new slots (rule-list positions become `Comment` rules; between-declaration and trailing-before-`}` text per Decisions) and flip the run-text concatenation to include comment spans (preludes, declaration values, qualified-rule selectors). Update the comment-discard fixtures in `test/components/formats/css/parse_tests.cpp` to the preservation shape here. Stop condition: `qor_css` builds and `QORTestCSS.exe` exits 0.

## QORTestCSS comment gate

Add fixtures covering every position: top-level comment, comment between rules, comment inside an at-rule block, comment between declarations, trailing comment before `}`, comment inside a prelude, comment inside a declaration value, unterminated comment at EOF; add round-trip fixtures (`parse -> serialize -> parse`, model equality, and serialize output text containing the comment). Gate run (D78): build `qor_css QORTestCSS QORTestHTML`, run `QORTestCSS.exe` then `QORTestHTML.exe`. Stop condition: both exit 0 with the comment fixtures included.
