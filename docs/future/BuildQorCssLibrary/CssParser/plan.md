---
Type: Plan
Title: "CSS parser"
Parent: ../plan.md
Level: 1
Cursor: 0
Items:
  - Title: Write tokens.h and tokenvalue.h
    Status: Atomic
    Content:
  - Title: Tokenizer filter
    Status: Refined
    Content: ./TokenizerFilter/plan.md
  - Title: Write ParserTokenSink
    Status: Atomic
    Content:
  - Title: Rule grammar over tokens
    Status: Refined
    Content: ./RuleGrammar/plan.md
  - Title: Aggregate and build qor_css with the parser
    Status: Atomic
    Content:
---

## Goal

The `qor_css` parser: a CSS Syntax §4 tokenizer filter that turns the code-point stream into POD `cssTokenValue` items, and a §5 rule grammar over that token stream that builds the model with drop-rule error recovery, compiling inside `qor_css`.

## Resume

Cursor 0: `Write tokens.h and tokenvalue.h` is the first unexecuted item.

## Context

Parent goal: a new `qor_css` component at `src/components/data/formats/css` that parses CSS stylesheets into an object model and regenerates CSS text from that model, mirroring the parser/generator/model shape of `qor_json`, gated by a `QORTestCSS` test app: parse validation first, then round-trip model-equality validation.

Parent locked decisions (linked, not restated): D112 (location, target `qor_css`, namespaces `qor::data::{model,parser,generator}::css`), D113 (CSS Syntax L3 normative), D114 (first-pass scope: stylesheet -> rules -> declarations; preludes/values as decoded raw text), D115 (`std::u32string` text), D116 (parser mirrors json — architecture refined by D122 below; the json mirror still governs the rule grammar shape, `tokens.h`, and `nodes/` adapters), D117 (generator mirrors json, §9 serialization), D118 (structural `operator==`), D119 (`QORTestCSS`). From the model plan: D120 (value-semantics ownership), D121 (`AtRule` two block vectors; `Declaration` standalone).

Sibling titles: Module skeleton and build (Refined — `CMakeLists.txt`, `css.cpp` stamp TU, `purpose.md`, `model/`/`parser/`/`generator/` layout exist), CSS object model (Refined — `model/rulemodel.h`, `declaration.h`, `qualifiedrule.h`, `atrule.h`, `stylesheet.h`, aggregated in `css.h`), CSS generator, QORTestCSS test app, Round-trip validation, Deferred CSS categories.

Evidence (read 4 Dec 2026):

- `ParserSink<TObjectState>` (`src/components/data/pipeline/sinks/parsersink/parsersink.h`) hard-codes `m_sourceContext = new_ref<data::parser::CodePointContext>(&buffer)` — it cannot be reused for a token item type and must not be modified (user constraint). Its base `BaseParserSink` is exported (`qor_pp_module_interface_gcc(QOR_PARSERSINK)`), holds `m_sourceContext` and `m_parser` as protected members, and `Parse()` is the virtual hook `Push()` calls — so a new sink can derive from `BaseParserSink` without touching the shared component.
- `BufferContext<pod_t>` (`src/framework/data/pipeline/buffercontext.h`) hands out items via `reinterpret_cast<pod_t*>(m_buffer->ReadRequest(...))` over a byte ring buffer — items must be trivially copyable PODs; a `cssTokenValue` cannot hold a `std::u32string` inline.
- `UnicodeTextFilter` is `pipeline::InlineProcessor<uint32_t, byte>` (`src/components/data/pipeline/filters/unicodetextfilter/textfilter.h`) — precedent for a type-changing filter with a hand-written handler-table state machine (`bool (T::*m_nextHandler)()`), `Process(size_t&)` and `Reset(inItemCount, outItemCount)`.
- The parser engine is item-generic: `AcceptAll<item_t>` dynamic_casts `GetParser()->GetContext()` to `pipeline::BufferContext<item_t>*`; `Specific<item_t>` static_casts it; `RejectItem()` puts one item back (the §4 "reconsume" primitive). `deferred<T>` (`src/components/data/parser/states/deferred.h`) breaks recursion (json uses it for `character -> escapeSequence`).
- json grammar shape: one class per production, `Sequence`/`Optional`/`ZeroOrMore`/`AnyOneOf_t` composition in the ctor, `Prepare`/`Emit`/`Fail` build the model via `nodes/` `NodeAdapter`s (`parser/states/_1/array.cpp`); `helpers.h` holds `GetTokenName` + `StandardPrepare`/`StandardFail`/`TrivialEmit`/`SimpleEmit`; `jsonparser.h` aggregates state headers; parser `.cpp` files are listed explicitly in `json/CMakeLists.txt` `add_library` sources.
- The test pipeline shape (for the QORTestCSS sibling): string source -> `UnicodeTextFilter` -> sink; with the tokenizer it becomes source -> `UnicodeTextFilter` -> `CssTokenizerFilter` -> `ParserTokenSink<css::stylesheet>`.

## Decisions

Locked by this plan 4 Dec 2026 (architecture user-confirmed), recorded in `docs/agent/DECISIONS.md`, not restated here:

- D122: two-stage parser — `CssTokenizerFilter` (`InlineProcessor<cssTokenValue, uint32_t>`) implements §4 tokenization; the §5 rule grammar runs over the token stream with `qor_parser` combinators; the shared `ParserSink` is untouched, `qor_css` adds `ParserTokenSink` deriving from `BaseParserSink` over `BufferContext<cssTokenValue>`. Refines D116.
- D123: `cssTokenValue` is a POD item (kind, flags, text offset + length into a `std::u32string` arena owned by the filter); grammar states reach the arena through `CssTokenContext : BufferContext<cssTokenValue>`.
- D124: the tokenizer is a hand-written state machine inside the filter (the `UnicodeTextFilter` handler-table precedent), not embedded `qor_parser` grammar states; §4 reconsume is `RejectItem()` on the code-point context.
- D125: error recovery is the spec's drop-rule: on a parse error inside a rule, consume tokens to the top-level `;`/`}`/EOF, discard the rule, continue; malformed input yields a model without that rule, not a fatal failure.
- D130: the `CopyFilter` memcpy is fixed in the framework to use the sink buffer's unit size (the D128 test chain is the consumer; amends D128 — QORTestCSSTestApp child plan holds the fix item).
- D131: `!important` is detected by the declaration value-run state (trailing `!` delim + case-insensitive `important` ident, stripped from the value text); the tokenizer stays context-free and the `importantBang` flag bit is dropped from D123. Refines D123/D124.
- D132: url/function/hash arena spans include their delimiters (url span = whole `url(...)` text, function span = name + `(`, hash span includes `#`). Refines D123/D126.
- D133: the qualified-rule block is declarations only; a nested rule inside it fails into D125 recovery; at-rule blocks keep the D121 vectors. Refines D114/D121.

Settled here, not D-entries:

- Directory scheme mirrors json nesting levels: `parser/tokens.h`, `parser/tokenvalue.h`, `parser/tokenizerfilter.h/.cpp`, `parser/tokensink.h`, `parser/states/tokenmatch.h` (the `TokenIs`/`TokenOneOf` primitives), `parser/states/_1/stylesheet.*`, `parser/states/_2/{qualifiedrule,atrule,declarationlist}.*`, `parser/states/_3/declaration.*`, `parser/nodes/*`.
- Recursion: at-rule blocks embed `deferred<qualified_rule>`/`deferred<at_rule>` (json `deferred` precedent).
- At-rule block content is classified by node token into the two D121 vectors (`DeclarationNode` -> declarations, rule nodes -> rules); no per-at-rule context resolution (that is the deferred per-at-rule-semantics category).
- `!important` is detected by the declaration state's value-run (D131): the run checks for a trailing `!` delim + case-insensitive `important` ident and strips it from the value text; the tokenizer stays context-free (no `importantBang` flag).

## Write tokens.h and tokenvalue.h

Create `src/components/data/formats/css/parser/tokens.h` — `enum class cssToken : uint64_t` extending `static_cast<uint64_t>(eToken::Max) + 1` with the §4 token kinds (`ident`, `at_keyword`, `hash`, `string`, `bad_string`, `url`, `bad_url`, `function`, `number`, `percentage`, `dimension`, `whitespace`, `CDO`, `CDC`, `colon`, `semicolon`, `comma`, `bracket_open`, `bracket_close`, `paren_open`, `paren_close`, `brace_open`, `brace_close`, `delim`) plus the §5 production tokens (`stylesheet`, `qualified_rule`, `at_rule`, `declaration_list`, `declaration`) — and the `cssTokenNames` map mirroring json's `tokens.h` (namespace `qor::data::parser::css`). Create `parser/tokenvalue.h` — `struct cssTokenValue { uint32_t m_kind; uint32_t m_flags; uint32_t m_textOffset; uint32_t m_textLength; }` POD (D123), no flag bits defined in the first pass (D131 moved `!important` detection to the grammar), plus `class CssTokenContext : public pipeline::BufferContext<cssTokenValue>` holding the arena pointer and `Text(const cssTokenValue&)` (D123; the RuleGrammar child plan's `tokenmatch.h` builds on it). Stop condition: both files exist and `Select-String -Pattern "enum class cssToken"` prints the enum line.

## Tokenizer filter

`parser/tokenizerfilter.h/.cpp`: `CssTokenizerFilter : pipeline::InlineProcessor<cssTokenValue, uint32_t>` — a hand-written §4 state machine (D124) in the `UnicodeTextFilter` handler-table shape: reads code points from its input, emits one `cssTokenValue` per token to its output, decodes escapes into the filter-owned `std::u32string` text arena (D123), discards comments, handles `reconsume` via `RejectItem()`. Covers ident (incl. `-`/`--` starts and escapes), number/dimension/percentage, string/bad-string, url/function, hash, at-keyword, whitespace, CDO/CDC, delimiters and bracket tokens. Settled by the child plan (4 Dec 2026): `./TokenizerFilter/plan.md`.

## Write ParserTokenSink

Create `src/components/data/formats/css/parser/tokensink.h`: `template<class TObjectState> class ParserTokenSink : public qor::pipeline::components::BaseParserSink` — ctor takes the tokenizer filter's output `pipeline::Buffer`, sets `m_sourceContext = new_ref<qor::data::parser::css::CssTokenContext>(&buffer)` (the `BufferContext<cssTokenValue>` subclass carrying the arena pointer, D123), `m_parser.SetContext(...)`, `m_parser.SetInitialStep(new_ref<TObjectState>(&m_parser))`; override `Parse()` to call `m_parser.Parse()` and return consumed items, mirroring `ParserSink::Parse`; `Reset()` mirrors `ParserSink::Reset`. Header-only template, no shared-component change (D122). Stop condition: the file exists and `Select-String -Pattern "class ParserTokenSink"` prints the class line.

## Rule grammar over tokens

`parser/states/` grammar states over `BufferContext<cssTokenValue>` (D122): `tokenmatch.h` primitives (`TokenIs<kind>` like `Specific`, `TokenOneOf`); `_3/declaration` (ident name, `colon`, value token run to `;`/`}`/EOF, important flag detected by the value-run itself per D131: trailing `!` delim + case-insensitive `important` ident, stripped from the value text); `_2/declarationlist` (`;`-separated declarations, drop malformed per D125); `_2/qualifiedrule` (prelude token run to `brace_open`, declarations-only block per D133 — a nested rule inside the block fails into D125 recovery); `_2/atrule` (at-keyword name, prelude run to `brace_open`/`semicolon`, block via `deferred` recursion, content classified into the D121 vectors); `_1/stylesheet` (top-level rule loop, skip CDO/CDC, drop-rule recovery per D125); `nodes/` `NodeAdapter`s (`StylesheetNode`, `QualifiedRuleNode`, `AtRuleNode`, `DeclarationNode`) build the model objects in `Emit()`, `Fail()` unwinds like json's `StandardFail`. Prelude/value text is reassembled from the arena spans (decoded raw text per D114, delimiter-inclusive spans per D132). Settled by the child plan (4 Dec 2026): `./RuleGrammar/plan.md`.

## Aggregate and build qor_css with the parser

Create `src/components/data/formats/css/cssparser.h` aggregating the parser headers (mirror `jsonparser.h`), add `#include ".../cssparser.h"` to `css.cpp` so the library build compile-checks the headers, and add every parser `.cpp` (`tokenizerfilter.cpp`, the `states/_N/*.cpp`) to the `add_library` source list in `src/components/data/formats/css/CMakeLists.txt` (json CMakeLists pattern). Build in `cmakebuild` (D78): `cmake --build cmakebuild --target qor_css`. Stop condition: the build prints `qor_css` (or `qor_css.dll`) with no errors.
