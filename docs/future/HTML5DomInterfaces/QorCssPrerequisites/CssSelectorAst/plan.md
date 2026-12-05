---
Type: Plan
Title: "CSS selector AST"
Parent: "../plan.md"
Level: 2
Cursor: 3
Items:
  - Title: Selector AST model
    Status: Atomic
    Content:
  - Title: Selector parser
    Status: Atomic
    Content:
  - Title: QORTestCSS selector gate
    Status: Atomic
    Content:
---

## Goal

A Selectors Level 4 subset AST in `qor::data::model::css` with an exported `parseSelector` entry over the existing `CssTokenizerFilter` token stream, so `qor_html` can match DOM elements against it (D136).

## Context

Inherited from the parent plan (4 Dec 2026):

- Parent goal: the two qor_css additions the DOM CSS/selector categories stand on - declaration-list entries (sibling item, Atomic) and this selector AST; the Traversal and selectors root item consumes the AST through `querySelector`/`querySelectorAll`/`matches`.
- Locked decisions: D136 (AST lives in qor_css, parser over the existing token stream), D137 (the `cssparse.h/.cpp` exported-entry file this entry joins), D113 (CSS Syntax L3 normative for tokenization), D114 (qor_css first pass stored selector text raw - this plan replaces that only for the selector entry, not for qualified-rule preludes), D115/D96 (`std::u32string`), D118 (structural `operator==` for fixtures), D122-D124 (POD `cssTokenValue` items in a u32 arena; hand-written tokenizer; `CssTokenContext` decodes spans), D125 (drop-rule is rule-grammar recovery, not selector error policy). Inherited: D69, D78, D86.

Evidence (read 4 Dec 2026):

- Token stream available: `CssTokenizerFilter` emits `cssTokenValue` (kind, flags, arena offset+length) - `ident`, `hash`, `delim`, `[-token`/`]-token`, `:`, `.`, `*`, `,`, `>`, `+`, `~`, `=`, `number`, `dimension`, `whitespace`, `function` etc. (CSS Syntax §4); `parser/states/tokenmatch.h` holds token-match primitives; `parser/helpers.h` decodes arena spans to `std::u32string`.
- `nth-child` argument shape: `2n+1` arrives as `dimension(2n)` `delim(+)` `number(1)`; `odd`/`even` as `ident`; `-n+3` as `delim(-)` `dimension(n)`... - an argument sub-parser is needed regardless of grammar style.
- The tokenizer is hand-written (D124), so a hand-written consumer of its token vector has in-tree precedent.

## Decisions

Choices this plan locks:

- **Subset** (the D136 subset, fixed here): universal `*`; type selectors; `#id`; `.class`; attribute selectors `[attr]`, `[attr=val]`, `[attr~=val]`, `[attr|=val]`, `[attr^=val]`, `[attr$=val]`, `[attr*=val]` with the `i` case-insensitivity flag; combinators descendant, `>`, `+`, `~`; comma-separated selector lists; pseudo-classes `:root`, `:empty`, `:first-child`, `:last-child`, `:only-child`, `:first-of-type`, `:last-of-type`, `:only-of-type`, `:nth-child()`, `:nth-last-child()`, `:nth-of-type()`, `:nth-last-of-type()` (accepting `an+b`, `odd`, `even`), functional `:not()` (complex selector argument) and `:is()` (selector list). Pseudo-elements (`::x`) parse into the AST but are flagged non-matching (the DOM matcher never matches them, per spec). Anything outside the subset is a parse error.
- **Parse errors throw** `qor::Serious` (D102/D103 convention) - selector syntax errors are caller errors, not D125 drop-rule recovery.
- **Parser style**: hand-written recursive descent over the tokenized `cssTokenValue` vector (D124 precedent), reusing `tokenmatch.h` primitives and `helpers.h` span decoding - not `qor_parser` grammar states; the functional pseudo-classes and `an+b` make the state grammar a poor fit.
- **AST shape** (D69: one header): `model/selector.h`, header-only, `qor::data::model::css`: `SelectorList` (vector of `ComplexSelector`), `ComplexSelector` (vector of `CompoundSelector` + parallel combinator vector), `CompoundSelector` (vector of `SimpleSelector`), `SimpleSelector` = kind enum (`Universal`, `Type`, `Id`, `Class`, `Attribute`, `PseudoClass`, `PseudoElement`) + fields (name text, `AttributeSelector{ name, op enum, value, caseSensitive }`, `Nth{ a, b }`, nested `SelectorList` for `:not`/`:is`); immutable after parse; structural `operator==` on every type (D118).
- **Entry point**: `parseSelector(const std::u32string&) -> model::css::SelectorList` exported from `cssparse.h/.cpp` (the D137 file), wiring the same tokenizer chain; text is stored decoded as-is - name case folding is the DOM matcher's job (HTML case-insensitivity), not the AST's.

## Selector AST model

Create `src/components/data/formats/css/model/selector.h` per Decisions (export marker not needed - header-only model classes like the rest of `model/`; license header + `// doc:` mirror line); aggregate it in `css.h`. Stop condition: `qor_css` compiles with the header included.

## Selector parser

Create `src/components/data/formats/css/parser/selectorparser.h/.cpp`: `SelectorParser` recursive descent over a `std::vector<cssTokenValue>` + arena (tokenizer output), covering the Decisions subset incl. the `an+b` argument parser and nested `:not`/`:is`; add `parseSelector` to `cssparse.h/.cpp` (tokenize via the D128 chain, run the parser, throw `qor::Serious` on error); add `selectorparser.cpp` to the `qor_css` sources.

## QORTestCSS selector gate

Add `test/components/formats/css/selector_tests.cpp` (wire into the QORTestCSS `CMakeLists.txt` + `main.cpp` factory): AST-shape fixtures (compound/complex/list, attribute ops + `i` flag, `an+b` forms, nested `:not`/`:is`, pseudo-element flag) and error fixtures (unknown pseudo-class, unclosed `[`, trailing combinator) via try/catch + flag (test_uri precedent). Gate run (D78): build `qor_css QORTestCSS`, run `QORTestCSS.exe`. Stop condition: exit 0 with the selector fixtures included.

Done (5 Dec 2026): all three items landed. Gate green: QORTestCSS 37/37, exit 0 (11 selector fixtures incl. the error set). Implementation notes: the `an+b` sub-parser must absorb the tokenizer's sign folding - `2n+1` arrives as `dimension(2n)` + `number(+1)` (the sign joins the number when no whitespace separates them), and `3+4n` as `number(3)` + `dimension(+4n)`, so a signed number/dimension token also closes the form; the `TokenCollectorSink` (BaseParserSink subclass draining the `CssTokenContext` into a vector) needs the same `SetEOS(true)` + explicit drain as `parseDeclarationList` to catch the EOS-flushed token; out-of-class member definitions in `selectorparser.cpp` need namespace-scope type aliases (the class-scope ones are invisible in the return type).
