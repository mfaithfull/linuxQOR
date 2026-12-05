---
Type: Plan
Title: "Build the qor_css library"
Parent:
Level: 0
Cursor: 6
Items:
  - Title: Module skeleton and build
    Status: Refined
    Content: ./ModuleSkeletonAndBuild/plan.md
  - Title: CSS object model
    Status: Refined
    Content: ./CssObjectModel/plan.md
  - Title: CSS parser
    Status: Refined
    Content: ./CssParser/plan.md
  - Title: CSS generator
    Status: Refined
    Content: ./CssGenerator/plan.md
  - Title: QORTestCSS test app
    Status: Refined
    Content: ./QORTestCSSTestApp/plan.md
  - Title: Round-trip validation
    Status: Refined
    Content: ./RoundTripValidation/plan.md
  - Title: Deferred CSS categories
    Status: Deferred
    Content:
---

## Goal

A new `qor_css` component at `src/components/data/formats/css` that parses CSS stylesheets into an object model and regenerates CSS text from that model, mirroring the parser/generator/model shape of `qor_json`, gated by a `QORTestCSS` test app: parse validation first, then round-trip model-equality validation.

## Resume

Cursor 6: `Deferred CSS categories` is the first unexecuted item (the Round-trip validation child plan is complete — `QORTestCSS.exe` exits 0 with 18/18 fixtures, and main `QORTest.exe` exits 0 with 695/695 tests).

## Context

Origin: user request 4 Dec 2026. The user pointed at MDN's CSS Object Model and `https://drafts.csswg.org/cssom/` for the object-model shape but noted both are abstract and vague on serialization; the concrete grammar/serialization source is **CSS Syntax Module Level 3** (`https://drafts.csswg.org/css-syntax/`, W3C `TR/css-syntax-3/`), confirmed 4 Dec 2026:

- §4 Tokenization: token stream of `ident`, `at-keyword`, `hash`, `string`/`bad-string`, `url`/`bad-url`, `function`, `number`, `percentage`, `dimension`, `whitespace`, `CDO`, `CDC`, `:`, `;`, `,`, `[-token`, `]-token`, `(-token`, `)-token`, `{-token`, `}-token`, `delim`; comments are not preserved by default.
- §5.2 Parsing results: stylesheet = list of rules; rule = at-rule (name + prelude of component values + optional block of declarations/child rules) or qualified rule (prelude + declarations + child rules); declaration = name + value (component values) + important flag.
- §9 Serialization: the only requirement is round-trip — parse(serialize(parse(text))) == parse(text) except collapsed whitespace; a token-adjacency table says where `/**/` must be inserted; identifier/string/number escaping rules are in §5.4.

Evidence of what the library stands on (read 4 Dec 2026):

- `qor_json` shape to mirror (`src/components/data/formats/json`): parser = grammar productions as classes composed from `qor_parser` combinators (`Sequence`/`Optional`/`ZeroOrMore`, e.g. `parser/states/_1/array.cpp`), one directory per grammar nesting level (`states/_1.._4`); `parser/tokens.h` enum extends `eToken::Max`; `parser/nodes/*` are `NodeAdapter`s that build model objects; model = plain classes in `qor::data::model::json` with a `ValueType` enum (`model/valuemodel.h`); generator = states over `qor_generator` that pre-build an escaped ASCII buffer and push `ASCIIChar` states (`generator/states/_string.cpp`, `_object.cpp`).
- The parser engine is item-generic: `pipeline::BufferContext<item_t>`, `AcceptAll<item_t>` (`src/components/data/parser/state.h`); the json pipeline is source -> `UnicodeTextFilter` (code points) -> `ParserSink<start-state>` (`test/components/formats/json/jsonreader.h`).
- `src/components/data/formats/CMakeLists.txt` adds `json`, `sgml`, `html`, `ttf`; `test/components/formats/CMakeLists.txt` adds `json`, `sgml`, `html`. `qor_css` is new in both.
- `QORTestHTML` (`test/components/formats/html`): `main.cpp` AppBuilder + `qor::test::Factory` harness, `*_tests.cpp` files, inline `U"..."` fixtures, build **and run** to exit 0 as the gate (html5dom plan, 4 Dec 2026).
- The user wrote `tests/components/formats/css`; the repo test tree is `test/` — this plan uses `test/` (D119).

## Decisions

Locked by this plan 4 Dec 2026; recorded in `docs/agent/DECISIONS.md`, not restated here:

- D112: `qor_css` at `src/components/data/formats/css`, CMake component per the D86 pattern, target `qor_css`, namespaces `qor::data::{model,parser,generator}::css` mirroring `qor_jsondata`.
- D113: CSS Syntax Level 3 is normative for tokenization, parsing, and serialization; CSSOM (user's references) shapes the object model only.
- D114: first-pass scope = stylesheet -> rules (qualified/style rules + generic at-rules) -> declarations (name, value, important); selectors and declaration values stored as decoded raw text, not component-value lists.
- D115: model text is `std::u32string` (D96 precedent); generator output is ASCII-only via CSS escape serialization, so `qor_generator`'s `ASCIIChar` suffices.
- D116: parser mirrors the json parser: `qor_parser` grammar states over the `UnicodeTextFilter` code-point stream, `tokens.h` enum, `nodes/` adapters; comments discarded.
- D117: generator mirrors the json generator states; canonical serialization per CSS Syntax §9 — minimal whitespace, no pretty-printing, `/**/` where the adjacency table requires.
- D118: model classes carry structural `operator==`; the round-trip gate is `model == reparsed_model`, the §9 round-trip property.
- D119: test app `QORTestCSS` at `test/components/formats/css` mirroring `QORTestHTML`; gate = build and run to exit 0; parse-validation fixtures first, round-trip equality fixtures last.
- D120: model ownership — text and `Declaration`s by value, child rules via `std::vector<std::unique_ptr<Rule>>`, move-only (CssObjectModel child plan).
- D121: `AtRule` block content is two vectors; `Declaration` standalone (CssObjectModel child plan).
- D122–D125: parser architecture — two-stage tokenizer filter + token-stream rule grammar, POD token items over a text arena, hand-written tokenizer, drop-rule recovery (CssParser child plan, 4 Dec 2026; D122 refines D116: the json mirror now governs the rule grammar shape, `tokens.h` and `nodes/` only).
- D126–D127: generator serialization — whitespace-token characters live in arena spans so model text preserves inter-token whitespace (refines D123), and `_text` uses context-aware passthrough escaping with `ident`/`run`/`value` modes, §5.4 hex escapes with trailing space (CssGenerator child plan, 4 Dec 2026; D127 refines D117: the §9 adjacency table only governs hex-escape trailing spaces).
- D128: the test pipeline chains `UnicodeTextFilter` and `CssTokenizerFilter` with the existing `qor_pipeline` `CopyFilter` pass-through element in the element chain; no new framework component (QORTestCSSTestApp child plan, 4 Dec 2026; refines D122; amended by D130).
- D129: the test writer drives the generator through a Push pipeline `GeneratorSource<_stylesheet>` -> `StringSink` over one shared `PODBuffer<byte>`, elements wired by hand; ASCII result widened to `std::u32string` for re-parsing (RoundTripValidation child plan, 4 Dec 2026; refines D119).
- D130: the `CopyFilter` memcpy is fixed in the framework to use the sink buffer's unit size — `UnicodeTextFilter` reports its *input* unit size (1 byte) while handing out 4-byte code points, so the D128 hop would otherwise copy 1/4 of the stream (plan review, 4 Dec 2026; amends D128).
- D131: `!important` is detected by the declaration value-run state, not a tokenizer flag — the `importantBang` bit is dropped and the tokenizer stays context-free (plan review, 4 Dec 2026; refines D123/D124).
- D132: url/function/hash arena spans include their delimiters (`url(...)` whole, name + `(`, `#` included) so concatenated prelude/value text re-parses faithfully (plan review, 4 Dec 2026; refines D123/D126).
- D133: the qualified-rule block is declarations only — a nested rule inside it fails into D125 drop-rule; at-rule blocks keep the D121 vectors; CSS Nesting stays deferred (plan review, 4 Dec 2026; refines D114/D121).

Inherited, linked not restated: D69 (one substantial class per file), D78 (`cmakebuild` only), D84 (parse -> model -> emit), D86 (component pattern), D96 (`std::u32string` text).

## Module skeleton and build

`CMakeLists.txt` (`set(target qor_css)`, SHARED, links `qor_module qor_host qor_current qor_sync qor_injection qor_workflow qor_pipeline qor_parser qor_issue qor_error qor_log qor_generator`), the module stamp TU (`css.cpp`, `ThisModule`, `QOR_CSS` token, `qor_pp_module_interface(QOR_CSS)` exports), `purpose.md`, `add_subdirectory(css)` in `src/components/data/formats/CMakeLists.txt`, and the directory layout mirroring json (`model/`, `parser/`, `generator/`). Settled by the child plan (4 Dec 2026): `./ModuleSkeletonAndBuild/plan.md`.

## CSS object model

`model/` classes in `qor::data::model::css` (D114): `Stylesheet` (list of rules), `Rule` base with a `RuleType` enum (`qualified`, `at`), `QualifiedRule` (selector prelude text + declarations), `AtRule` (name + prelude text + two block vectors: nested rules and declarations, D121), `Declaration` (property name, value text, important flag; standalone, not a `Rule` subtype, D121). Text is `std::u32string` (D115). Value-semantics ownership — Declarations by value, child rules via `std::vector<std::unique_ptr<Rule>>`, move-only (D120). Structural `operator==` on every class (D118): defaulted for `Declaration`, virtual `equals()` + free `operator==` for `Rule`. Header-only, aggregated in `css.h` so the library build compile-checks them. Settled by the child plan (4 Dec 2026): `./CssObjectModel/plan.md`.

## CSS parser

Two-stage per D122 (user-confirmed 4 Dec 2026): `parser/tokenizerfilter.h/.cpp` — `CssTokenizerFilter : pipeline::InlineProcessor<cssTokenValue, uint32_t>`, a hand-written §4 state machine (D124) in the `UnicodeTextFilter` handler-table shape, emitting POD `cssTokenValue` items (D123) with decoded text in a filter-owned arena and comments discarded (D116) — then the §5 rule grammar over `BufferContext<cssTokenValue>`: `states/tokenmatch.h` primitives, `_1/stylesheet`, `_2/{qualifiedrule,atrule,declarationlist}`, `_3/declaration`, `nodes/` adapters building the model, drop-rule recovery (D125). The shared `ParserSink` is untouched; `parser/tokensink.h` adds `ParserTokenSink` deriving from `BaseParserSink`. Settled by the child plan (4 Dec 2026): `./CssParser/plan.md`.

## CSS generator

`generator/` states mirroring json (D117/D127): `_stylesheet`, `_qualified_rule`, `_at_rule`, `_declaration`, plus a `_text` state that pre-builds the escaped ASCII buffer like json's `_string` — context-aware passthrough escaping (D127): name code points, safe structural ASCII, and preserved whitespace (D126) verbatim; `; { } " ' \`, control, and non-ASCII escaped per §5.4 with hex escapes carrying a trailing space; `ident` mode for property/at-keyword names. Structural characters are raw `ASCIIChar` pushes from the parent states. Driven by model pointers, same push-state shape as `_object.cpp`; the library ships states only. Settled by the child plan (4 Dec 2026): `./CssGenerator/plan.md`.

## QORTestCSS test app

`test/components/formats/css/` mirroring `QORTestHTML` (D119): own `CMakeLists.txt` (target `QORTestCSS`, framework link set + `qor_css` and the pipeline/parser/generator libs), `main.cpp` AppBuilder harness, `cssreader.h` `CSSReader` helper feeding inline `U"..."` CSS fixtures through the element chain `StringSource` -> `UnicodeTextFilter` -> `CopyFilter` -> `CssTokenizerFilter` -> `ParserTokenSink<css::stylesheet>` (D128 — the existing `qor_pipeline` `CopyFilter` bridges the two inline filters; D130 fixes its unit-size memcpy in the framework); `parse_tests.cpp` with model-shape fixtures (qualified rules, at-rule blocks, `!important`, comment discard, preserved whitespace, D125 drop-rule); `add_subdirectory(css)` in `test/components/formats/CMakeLists.txt`. Gate: build **and run** `QORTestCSS.exe` to exit 0. Settled by the child plan (4 Dec 2026): `./QORTestCSSTestApp/plan.md`. Executed 4 Dec 2026: `QORTestCSS.exe` exits 0 with 7/7 parse-validation fixtures.

## Round-trip validation

The final gate (D118): fixtures that build or parse a model, generate text, re-parse, and compare `model == reparsed_model` with the structural `operator==`. Generation is driven by the test writer `csswriter.h` `CSSWriter` — `GeneratorSource<_stylesheet>` -> `StringSink` over one shared `PODBuffer<byte>` in a hand-wired Push pipeline (D129), ASCII result widened to `std::u32string` for re-parsing. Coverage: qualified rules and `!important`, at-rules with blocks (both D121 vectors) and without, comment discard, preserved whitespace, escape round-trips (non-ASCII names/values, `\hex` in source, ident-mode leading digit), the §9 hex-escape adjacency case, the lossy-but-model-equal `@charset` case, and one constructed-model fixture. Gate: `QORTestCSS.exe` exit 0 with the round-trip fixtures included. Settled by the child plan (4 Dec 2026): `./RoundTripValidation/plan.md`. Executed 4 Dec 2026: `QORTestCSS.exe` exits 0 with 18/18 fixtures (7 parse-validation + 11 round-trip); main `QORTest.exe` exits 0 with 695/695 tests after generator fixes.

## Deferred CSS categories

Out of this effort, each its own future plan when picked up: the component-value model (typed tokens, functions, simple blocks in preludes/values), selector parsing (Selectors Level 4 AST), per-at-rule semantics (`@media`, `@import`, `@font-face`, `@keyframes`, `@supports`), comment preservation and re-emission, CSSOM mutation views (`CSSStyleDeclaration` live views, `cssRules` mutation), full spec error-recovery fidelity beyond drop-rule, and CSS Nesting.

Picked up 5 Dec 2026 as the `../QorCssDeferredItems/plan.md` tree (D139-D146); the selector-AST and `CSSStyleDeclaration` halves landed earlier in the `../HTML5DomInterfaces/plan.md` tree (D136/D137), so that tree covers the component-value model, comment preservation, CSS nesting, per-at-rule semantics, the Selectors L4 completion, `cssRules` mutation with `qor_html` integration, and bounded error-recovery fidelity.

## Handoff

The tree is terminal: every item is Refined (child plan written, subtree terminal) or Deferred. Execution order is the item order above (root `Cursor: 0`); each child plan holds only Atomic items with per-item stop conditions, so `/implement` (or `/to-tickets` to fan out) runs against the chosen child plan:

- Module skeleton and build -> `./ModuleSkeletonAndBuild/plan.md`
- CSS object model -> `./CssObjectModel/plan.md`
- CSS parser -> `./CssParser/plan.md`; deepest plans: `./CssParser/TokenizerFilter/plan.md`, `./CssParser/RuleGrammar/plan.md`
- CSS generator -> `./CssGenerator/plan.md`
- QORTestCSS test app -> `./QORTestCSSTestApp/plan.md`
- Round-trip validation -> `./RoundTripValidation/plan.md`

Start with `./ModuleSkeletonAndBuild/plan.md`: every later plan compiles only once the component and its directory layout exist.
