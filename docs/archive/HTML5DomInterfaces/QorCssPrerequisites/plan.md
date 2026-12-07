---
Type: Plan
Title: "qor_css prerequisites"
Parent: "../plan.md"
Level: 1
Cursor: 3
Items:
  - Title: CSS declaration-list entry
    Status: Atomic
    Content:
  - Title: CSS selector AST
    Status: Refined
    Content: ./CssSelectorAst/plan.md
  - Title: Build gate qor_css
    Status: Atomic
    Content:
---

## Goal

The two `qor_css` additions the DOM CSS and selector categories stand on: exported `parseDeclarationList`/`serializeDeclarationList` convenience entries (D137) and a Selectors Level 4 subset AST with a parser over the existing token stream (D136).

## Context

Inherited from the parent plan (4 Dec 2026):

- Parent goal: complete the D100-deferred HTML5 DOM interface categories on the finished `qor_html` module; this plan is the qor_css prerequisite item, executed first (mirrors how D101/D104 sgml engine changes front-loaded the html5dom tree).
- Locked decisions: D134 (scope incl. textContent/innerHTML), D135 (live collections), D136 (selector AST in qor_css), D137 (declaration-list entries; `qor_html` links `qor_css`), D138 (hybrid events). Inherited from qor_css: D112 (component at `src/components/data/formats/css`, namespaces `qor::data::{model,parser,generator}::css`), D113 (CSS Syntax L3 normative), D114 (selectors/values stored as decoded raw text), D115/D96 (`std::u32string` model text), D116/D122-D125 (two-stage tokenizer filter + token-stream grammar, POD `cssTokenValue` items in a u32 arena, hand-written tokenizer, drop-rule), D126-D127/D131-D132 (arena spans preserve whitespace, `!important` via value-run state, delimiter-inclusive spans), D128-D130 (test pipeline element chain `StringSource -> UnicodeTextFilter -> CopyFilter -> CssTokenizerFilter -> ParserTokenSink`; `CopyFilter` unit-size fix), D129 (generator driven through a hand-wired Push pipeline `GeneratorSource` -> `StringSink` over one `PODBuffer<byte>`, ASCII widened to u32). Inherited from html5dom: D69, D78, D84, D86, D96.
- Sibling root items: Collections and DOM views; Node text and markup; CSS style attribute (consumes the declaration-list entries); Traversal and selectors (consumes the selector AST); Range and Selection; Events and dispatch.

Evidence of the qor_css state (read 4 Dec 2026):

- Model (`model/`): `Declaration{ std::u32string name, value; bool important; }` with defaulted `operator==` (D118/D121); `Stylesheet`/`QualifiedRule`/`AtRule` with `std::vector<std::unique_ptr<Rule>>` children.
- Parser: `parser/tokenizerfilter.h` `CssTokenizerFilter : pipeline::InlineProcessor<cssTokenValue, uint32_t>`; `parser/tokensink.h` `ParserTokenSink : BaseParserSink` templated on the start state over `BufferContext<cssTokenValue>` (`CssTokenContext` decodes arena spans); grammar `states/_1/stylesheet`, `states/_2/{qualifiedrule,atrule,declarationlist}`, `states/_3/declaration`, `nodes/` adapters, `states/tokenmatch.h` primitives, `states/recovery.h` drop-rule.
- Generator: `generator/states/{_text,_declaration,_qualifiedrule,_atrule,_stylesheet}`; `_declaration` emits `name: value` + ` !important` per D127 escaping.
- No exported convenience entry exists: `css.h` aggregates model headers only; `cssparser.h`/`cssgenerator.h` are include umbrellas. The QORTestCSS helpers (`test/components/formats/css/cssreader.h`, `csswriter.h`) hand-wire both pipelines and are the working precedent for the wiring the new library functions encapsulate.
- `qor_css` `CMakeLists.txt` links `qor_module qor_host qor_current qor_sync qor_injection qor_workflow qor_pipeline qor_parser qor_issue qor_error qor_log qor_generator`; the target exports via the `QOR_CSS` token (`css.cpp` stamp TU).

## Decisions

Choices this plan locks (D136/D137 recorded in `docs/agent/DECISIONS.md`):

- **Declaration-list entries** (D137): new `parser/states/_1/declarationlist.h/.cpp` - a start state that runs the existing `_2/declarationlist` production at top level (no braces, EOF-terminated) and builds `std::vector<model::css::Declaration>` through the existing `nodes/declaration.h` adapter; new exported functions in `src/components/data/formats/css/cssparse.h/.cpp` (aggregated by `css.h`): `parseDeclarationList(const std::u32string&) -> std::vector<model::css::Declaration>` wiring the D128 element chain inside the library, and `serializeDeclarationList(const std::vector<model::css::Declaration>&) -> std::u32string` driving a new `generator/states/_declarationlist.h/.cpp` (iterates declarations through `_declaration`, `"; "` separators) through the D129 Push-pipeline shape. Parse failure of the *list* follows D125: malformed declarations drop, the rest parse; empty input yields an empty vector.
- **Selector AST** (D136): lives in qor_css (`model/selector*.h`, `parser/selector*`), immutable AST, parser over the same `CssTokenizerFilter` token stream; the subset and file layout are settled by the child plan `./CssSelectorAst/plan.md`.
- **No qor_html involvement here**: this plan touches only `src/components/data/formats/css` and `test/components/formats/css`; the `qor_html` link change lands in the CssStyleAttribute root item.
- New `.cpp` files join the `qor_css` target sources; every new/edited file keeps the license header and `// doc:` mirror line.

## CSS declaration-list entry

Create `parser/states/_1/declarationlist.h/.cpp` (start state over the `_2/declarationlist` production + `nodes/` reuse), `generator/states/_declarationlist.h/.cpp` (driver over `_declaration`), and `cssparse.h/.cpp` with the two exported functions per Decisions; aggregate `cssparse.h` in `css.h`; add the three `.cpp` files to `qor_css` sources. Extend `test/components/formats/css/parse_tests.cpp` (or a new `declaration_tests.cpp`) with fixtures: plain list, `!important`, comment discard, malformed-declaration drop, empty input; and `roundtrip_tests.cpp`: `parseDeclarationList -> serializeDeclarationList -> parseDeclarationList` model equality (D118 shape).

Done (5 Dec 2026): the start state is `declarationlistStart` (the `declarationlist` name is taken by `_2`); `parseDeclarationList` calls `tokenFilter.SetEOS(true)` after the pump because the hand-wired chain's EOS propagation never reaches the tokenizer's flush, so a token in progress at end of input (the trailing value of the last declaration) would otherwise be lost; `qor_css` additionally links `qor_unicodetextfilter qor_stringsource qor_parsersink qor_generatorsource qor_stringsink`. Gate green: QORTestCSS 26/26, exit 0.

## CSS selector AST

Selectors Level 4 subset AST in `qor::data::model::css` plus a parser over the existing token stream and QORTestCSS fixtures. Child plan: `./CssSelectorAst/plan.md`.

## Build gate qor_css

Gate run (D78): `cmake -S . -B cmakebuild` then `cmake --build cmakebuild --target qor_css QORTestCSS --config Debug`, then run `cmakebuild/test/components/formats/css/Debug/QORTestCSS.exe`. Stop condition: exit 0 with the declaration-list fixtures included (selector fixtures land with the child plan's own gate).

Done (5 Dec 2026): gate run after the selector AST child plan landed - `QORTestCSS.exe` 37/37, exit 0, with the declaration-list and selector fixtures both included. All three items of this plan are complete; `qor_css` exports `parseDeclarationList`/`serializeDeclarationList` (D137) and `parseSelector` over the `model/selector.h` AST (D136).
