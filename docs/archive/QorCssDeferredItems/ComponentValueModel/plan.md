---
Type: Plan
Title: "Component value model"
Parent: "../plan.md"
Level: 1
Cursor: 6
Items:
  - Title: ComponentValue model types
    Status: Atomic
    Content:
  - Title: Component value parser
    Status: Atomic
    Content:
  - Title: Component value generator state
    Status: Atomic
    Content:
  - Title: Exported component-value entries
    Status: Atomic
    Content:
  - Title: Typed views over text
    Status: Atomic
    Content:
  - Title: QORTestCSS component-value gate
    Status: Atomic
    Content:
---

## Goal

CSS Syntax §5.3.10 typed component values (simple components, functions, simple blocks) in `qor_css` as a *view* over the canonical text (D140): model types, exported `parseComponentValues`/`serializeComponentValues`, and lazily-materializing views over `Declaration` value text and rule prelude text - text storage and the §9 round-trip gate unchanged.

## Context

Inherited from the parent plan (5 Dec 2026):

- Parent goal: complete the BuildQorCssLibrary deferred categories on the finished, green `qor_css`; this is the first item and the foundation for Per-at-rule semantics (the typed preludes/conditions ride this view).
- Locked decisions: D139 (scope), D140 (text canonical + typed view - this plan), D141-D146 (the later items). Inherited from qor_css: D112 (component location/namespaces), D113 (CSS Syntax L3 normative), D114 (preludes/values stored as decoded raw text - stays), D115/D96 (`std::u32string`), D118 (structural `operator==`), D120 (value ownership, move-only), D122-D126 (tokenizer filter, POD `cssTokenValue` in a u32 arena, whitespace preserved in spans), D127 (generator escaping modes), D128-D130 (element chain inside the library), D129 (Push-pipeline generator drive), D131-D133 (`!important` in the value run, delimiter-inclusive spans, declarations-only qualified blocks). Inherited: D69, D78, D84, D86.
- Sibling root items: Comment preservation; CSS nesting; Per-at-rule semantics; Selectors Level 4 completion; cssRules mutation views; Error recovery fidelity.

Evidence of the qor_css state (read 5 Dec 2026):

- `cssparse.h/.cpp` already exports `parseDeclarationList`/`serializeDeclarationList`/`parseSelector` (D136/D137) and wires the D128 chain inside the library; `TokenCollectorSink` (a `BaseParserSink` subclass in `parser/tokensink.h`) drains the `CssTokenContext` into a `std::vector<cssTokenValue>` - the working pattern for non-grammar consumers; both `parseDeclarationList` and `parseSelector` needed `SetEOS(true)` + explicit drain to catch the EOS-flushed token.
- `parser/selectorparser.h/.cpp` is the hand-written recursive-descent precedent over the token vector + arena, reusing `parser/states/tokenmatch.h` primitives and `parser/helpers.h` span decoding; selector errors throw `qor::Serious`.
- The tokenizer already emits every §4 token the component-value grammar needs: `ident`, `number`, `percentage`, `dimension`, `hash`, `string`, `url`, `function`, `delim`, `whitespace`, `(-token`/`)-token`, `[-token`/`]-token`, `{-token`/`}-token`, `,`, `:`; function spans include the name + `(` (D132), url spans include the whole `url(...)` (D132).
- `generator/states/_text.h/.cpp` holds the D127 context-aware escaping (`ident`/`run`/`value` modes, §5.4 hex escapes with trailing space); `_declaration`/`_declarationlist` show the driver-state shape over `qor_generator`.
- `model/selector.h` is the header-only model precedent: kind enums, plain fields, defaulted structural `operator==` on every type, no export marker needed.

## Decisions

Choices this plan locks:

- **Model shape** (D69, `model/selector.h` precedent): one header `model/componentvalue.h`, header-only, `qor::data::model::css`: `ComponentValueKind` enum (`Whitespace`, `String`, `Ident`, `Number`, `Percentage`, `Dimension`, `Hash`, `Url`, `Delim`, `Function`, `SimpleBlock`) and one `ComponentValue` class - kind + decoded `std::u32string m_text` (the ident/string/delim char/unit/hash/url text), `double m_number`, `ComponentValueKind`-independent `m_blockKind` (which bracket opened the `SimpleBlock`), `std::vector<ComponentValue> m_children` (function args / block contents; recursive vector is fine in a complete class). Defaulted `operator==` (D118). Bad tokens (`bad-string`, `bad-url`, `bad-dimension`) are parse errors, not model values. There is no `UnicodeRange` kind: the tokenizer (D122-D126, unchanged) emits no unicode-range token, so `U+0-7F` stays `Delim('U')` + ident components in the stream (user-confirmed 5 Dec 2026).
- **Token-to-kind mapping** (the `cssToken` kinds the tokenizer actually emits, `parser/tokens.h`): `ident`->`Ident`, `string`->`String`, `number`->`Number`, `percentage`->`Percentage`, `dimension`->`Dimension`, `hash`->`Hash`, `url`->`Url` (whole `url(...)` span, D132), `whitespace`->`Whitespace`, `delim`/`comma`/`colon`->`Delim` (the char as text); `function`->`Function`, `[-{-(`->`SimpleBlock`. `at-keyword`, `CDO`, `CDC`, `semicolon` and unmatched close tokens are not component values - a parse error (`qor::Serious`).
- **Parse**: hand-written recursive descent `parser/componentvalueparser.h/.cpp` over the tokenized `cssTokenValue` vector + arena (the `SelectorParser` precedent, not `qor_parser` states) implementing §5.3.10 consume a component value: `function` token pushes args until matching `)`, `[-{` tokens push a `SimpleBlock` until the matching close, everything else maps 1:1 to a simple component; syntax errors throw `qor::Serious` (caller error, not D125 recovery - the D136 selector precedent).
- **Serialize**: new `generator/states/_componentvalue.h/.cpp` driver state emitting one `ComponentValue` tree - only the function/block bracket pairs (`(`, `)`, `[`, `]`, `{`, `}`) are structural `ASCIIChar` pushes; commas and colons are `Delim` components in the vector (the tokenizer's `comma`/`colon` kinds map 1:1) and serialize from their text like any Delim; text through the `_text` D127 escaping modes (name code points verbatim, `run`-mode for values, hex escapes with trailing space per §9 adjacency); `Url` components emit their whole stored span verbatim; driven through the D129 Push-pipeline shape.
- **Entries**: `parseComponentValues(const std::u32string&) -> std::vector<ComponentValue>` and `serializeComponentValues(const std::vector<ComponentValue>&) -> std::u32string` added to `cssparse.h/.cpp` (the D137 file), parse wiring the same internal D128 chain + `TokenCollectorSink`.
- **Views without touching the model classes**: `model/componentvalue.h` also carries `ComponentValues` - a small view class holding its own copy of the source `std::u32string` and a lazily-materialized `std::vector<ComponentValue>` (parsed on first `get()`); constructible from a `Declaration`'s value text or a rule's prelude/selector text. The view copies the source text (user-confirmed 5 Dec 2026): it is self-contained, so moving or later mutating the owning `Declaration`/`Rule` cannot dangle it. No cache members on `Declaration`/`QualifiedRule`/`AtRule` themselves - their defaulted `operator==` and D120 move-only shape stay untouched.

## ComponentValue model types

Create `src/components/data/formats/css/model/componentvalue.h` per Decisions (license header + `// doc:` mirror line); aggregate it in `css.h`. Stop condition: `qor_css` compiles with the header included.

## Component value parser

Create `parser/componentvalueparser.h/.cpp`: hand-written recursive descent over the tokenized `cssTokenValue` vector + arena (the `SelectorParser` precedent, not `qor_parser` states) implementing §5.3.10 consume a component value per the Decisions mapping: `function` token pushes args until matching `)`, `[-{` tokens push a `SimpleBlock` until the matching close, everything else maps 1:1 to a simple component; syntax errors throw `qor::Serious` (caller error, not D125 recovery - the D136 selector precedent). Stop condition: `qor_css` builds.

## Component value generator state

Create `generator/states/_componentvalue.h/.cpp` per the Serialize Decision (brackets structural, Delim text for commas/colons, `_text` D127 escaping modes, Url spans verbatim, D129 Push drive). Stop condition: `qor_css` builds.

## Exported component-value entries

Add `parseComponentValues`/`serializeComponentValues` to `cssparse.h/.cpp` (the D137 file) per the Entries Decision (parse wires the internal D128 chain + `TokenCollectorSink` with `SetEOS(true)` + explicit drain); add `componentvalueparser.cpp` and `_componentvalue.cpp` to the `qor_css` sources. Stop condition: `qor_css` builds.

## Typed views over text

Add the `ComponentValues` lazy view class to `model/componentvalue.h` per Decisions (source text + materialize-on-first-`get()`, constructible from `Declaration` value text and rule prelude/selector text). Stop condition: `qor_css` builds.

## QORTestCSS component-value gate

Add `test/components/formats/css/componentvalue_tests.cpp` (wire into the QORTestCSS `CMakeLists.txt` + `main.cpp` factory): fixtures for a function with args (`calc(1px + 2)` - number/dimension/whitespace/delim children), a comma-separated function (`rgb(1, 2, 3)` - comma tokens as `Delim` children), nested blocks (`[attr [x]]`, `{a: b}`), `hash`/`percentage`/`url`/`string` components, whitespace tokens preserved as children, the view over a parsed `Declaration` value and a `QualifiedRule` prelude, and round-trip `parseComponentValues -> serializeComponentValues -> parseComponentValues` vector equality (D118 shape); error fixtures (unclosed `(`, stray `)`) via try/catch + flag. Gate run (D78): build `qor_css QORTestCSS`, run `cmakebuild/test/components/formats/css/Debug/QORTestCSS.exe`. Stop condition: exit 0 with the component-value fixtures included.
