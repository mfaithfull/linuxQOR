---
Type: Plan
Title: "Rule grammar over tokens"
Parent: ../plan.md
Level: 2
Cursor: 0
Items:
  - Title: Write tokenmatch primitives
    Status: Atomic
    Content:
  - Title: Write parser helpers.h
    Status: Atomic
    Content:
  - Title: Write declaration state and DeclarationNode
    Status: Atomic
    Content:
  - Title: Write declarationlist state
    Status: Atomic
    Content:
  - Title: Write qualifiedrule state and QualifiedRuleNode
    Status: Atomic
    Content:
  - Title: Write atrule state and AtRuleNode
    Status: Atomic
    Content:
  - Title: Write stylesheet state and StylesheetNode
    Status: Atomic
    Content:
---

## Goal

The CSS Syntax §5 rule grammar — `stylesheet`, `qualified_rule`, `at_rule`, `declaration_list`, `declaration` states over the `cssTokenValue` stream with drop-rule recovery — building the `qor::data::model::css` objects through `nodes/` adapters.

## Resume

Cursor 0: `Write tokenmatch primitives` is the first unexecuted item.

## Context

Parent goal: the `qor_css` parser — a CSS Syntax §4 tokenizer filter emitting POD `cssTokenValue` items, and a §5 rule grammar over that token stream building the model with drop-rule error recovery, compiling inside `qor_css`.

Parent locked decisions (linked, not restated): D112 (namespaces `qor::data::parser::css`), D113 (CSS Syntax L3 normative), D114 (preludes/values as decoded raw text — the grammar captures token spans, never interprets them), D115 (`std::u32string` text), D116 (json mirror for grammar shape, `tokens.h`, `nodes/` adapters; comments discarded), D120 (model ownership: `Declaration` by value, child rules `std::vector<std::unique_ptr<Rule>>`), D121 (`AtRule` two block vectors; `Declaration` standalone), D122 (rule grammar runs over `BufferContext<cssTokenValue>`; `ParserTokenSink` feeds it), D123 (token text via arena spans through `CssTokenContext`), D124 (tokenizer is separate — this grammar sees only whole tokens), D125 (drop-rule: consume to top-level `;`/`}`/EOF, discard the rule, continue), D131 (`!important` detected by the declaration value-run, not a tokenizer flag), D132 (arena spans include url/function/hash delimiters, so concatenated text is structurally faithful), D133 (qualified-rule block is declarations only; nested rules inside it fail into D125).

Sibling titles: Write tokens.h and tokenvalue.h (Atomic — `cssToken` enum, `cssTokenValue` POD, `CssTokenContext`), Tokenizer filter (Refined — the upstream `CssTokenizerFilter`), Write ParserTokenSink (Atomic — `ParserTokenSink<stylesheet>`), Aggregate and build qor_css with the parser (Atomic — adds these `.cpp` files and runs the build gate).

Evidence (read 4 Dec 2026): json grammar shape (`parser/states/_1/array.cpp`): production class composes children in the ctor (`Sequence`, `Optional`, `ZeroOrMore`), `Prepare()` pushes the production's `NodeAdapter`, `Emit()` pops child nodes until its own token and folds them into the model object, `Fail()` pops its node if it is on top; `helpers.h` holds `GetTokenName` and `StandardPrepare`/`StandardFail`/`TrivialEmit`/`SimpleEmit`; `deferred<T>` breaks recursion. Model surface (CssObjectModel plan): `Stylesheet{vector<unique_ptr<Rule>> m_rules}`, `QualifiedRule{u32string m_selector, vector<Declaration> m_declarations}`, `AtRule{u32string m_name, u32string m_prelude, vector<unique_ptr<Rule>> m_rules, vector<Declaration> m_declarations}`, `Declaration{u32string m_name, m_value; bool m_important}`. Engine: `Specific<item_t>` matches one item by equality and `RejectItem()`s on mismatch — the template for a token-kind matcher; `Parser::HasNodes()` guards `Fail()` peeks.

## Write tokenmatch primitives

Create `src/components/data/formats/css/parser/states/tokenmatch.h`: `class TokenIs final : public ParserState` — mirrors `Specific<uint32_t>` but reads `cssTokenValue` from `pipeline::BufferContext<cssTokenValue>`, succeeds when `m_kind` equals the ctor kind (consumes the item, records it in `m_result.first`), `RejectItem()`s and fails otherwise, `MORE_DATA`/final-EOF handling identical to `Specific`; `class TokenOneOf final : public ParserState` — matches any kind in a small ctor-set. Also verify `CssTokenContext` in `parser/tokenvalue.h` (created by the parent's `Write tokens.h and tokenvalue.h` item): `class CssTokenContext : public pipeline::BufferContext<cssTokenValue>` holding a `std::u32string*` arena pointer plus `std::u32string Text(const cssTokenValue&)` returning the arena span; grammar states `static_cast<CssTokenContext*>(GetParser()->GetContext())` to decode token text (D123). Stop condition: `Select-String -Pattern "class TokenIs" src/components/data/formats/css/parser/states/tokenmatch.h` prints the class line.

## Write parser helpers.h

Create `src/components/data/formats/css/parser/helpers.h` mirroring json's: `GetTokenName(uint64_t)` over `cssTokenNames` then `tokenNames`, and the css-namespace `StandardPrepare`/`StandardFail`/`TrivialEmit`/`SimpleEmit` templates used by the productions below. Stop condition: the file exists and `Select-String -Pattern "GetTokenName" src/components/data/formats/css/parser/helpers.h` prints the function line.

## Write declaration state and DeclarationNode

Create `parser/states/_3/declaration.h/.cpp` — `declaration = ident colon value` per §5.2: `Sequence(TokenIs(ident), TokenIs(colon), value-run)` where the value run is a custom `ParserState` consuming tokens until top-level `semicolon`, `brace_close`, or EOF, tracking `bracket_open`/`paren_open` nesting so nested `;`-free content stays in the value, and concatenating the arena spans into the value text (D114); on the `semicolon` path the value-run itself detects the important flag (D131): if the run ends with a `delim` `!` followed by a case-insensitive `ident` `important` (whitespace tokens between allowed), set the flag and strip the trailing `! ... important` from the value text. `Prepare` pushes `DeclarationNode` (create `parser/nodes/declaration.h`: `NodeAdapter<qor::data::model::css::Declaration>`); `Emit` fills name/value/important. `Fail` uses `StandardFail`. Stop condition: `Select-String -Pattern "class declaration" src/components/data/formats/css/parser/states/_3/declaration.h` prints the class line.

## Write declarationlist state

Create `parser/states/_2/declarationlist.h/.cpp` — `declaration-list = [ declaration Semicolon? ]*` per §5.2: `ZeroOrMore(Sequence(declaration, Optional(TokenIs(semicolon))))` with the production token `declaration_list`; a failed `declaration` inside the list triggers the D125 recovery: consume tokens to `semicolon`/`brace_close`/EOF, discard the partial declaration node, continue the loop. Stop condition: `Select-String -Pattern "class declarationlist" src/components/data/formats/css/parser/states/_2/declarationlist.h` prints the class line.

## Write qualifiedrule state and QualifiedRuleNode

Create `parser/states/_2/qualifiedrule.h/.cpp` — `qualified-rule = prelude '{' block '}'` per §5.2: prelude is a custom state consuming tokens until top-level `brace_open` (a `semicolon` or `brace_close` before `{` fails the rule into D125 recovery), arena spans concatenated into `m_selector`; the block is `declarationlist` only (D133 — `QualifiedRule` has no child-rule vector, D121): `brace_open` + `declarationlist` + `brace_close`, and a nested rule token inside the block fails the rule into D125 recovery. `Prepare` pushes `QualifiedRuleNode` (`parser/nodes/qualifiedrule.h`, `NodeAdapter<QualifiedRule>`); `Emit` pops child nodes until `qualified_rule`, moving `DeclarationNode` objects into `m_declarations`. Stop condition: `Select-String -Pattern "class qualifiedrule" src/components/data/formats/css/parser/states/_2/qualifiedrule.h` prints the class line.

## Write atrule state and AtRuleNode

Create `parser/states/_2/atrule.h/.cpp` — `at-rule = at-keyword prelude [ '{' block '}' | ';' ]` per §5.2: `TokenIs(at_keyword)` name from the arena, prelude run to top-level `brace_open`/`semicolon` (EOF fails into D125 recovery) concatenated into `m_prelude`, then either the `;` form (empty block) or the block form: `declarationlist` + `ZeroOrMore(AnyOneOf(deferred<qualified_rule>, deferred<at_rule>))` with content classified by node token into the two D121 vectors (parent decision — no per-at-rule context resolution). `Prepare` pushes `AtRuleNode` (`parser/nodes/atrule.h`, `NodeAdapter<AtRule>`). Stop condition: `Select-String -Pattern "class atrule" src/components/data/formats/css/parser/states/_2/atrule.h` prints the class line.

## Write stylesheet state and StylesheetNode

Create `parser/states/_1/stylesheet.h/.cpp` — `stylesheet = top-level rule list` per §5.2: skip `CDO`/`CDC` at top level, then `ZeroOrMore(AnyOneOf(at_rule, qualified_rule))`; on a failed rule the D125 recovery consumes tokens to top-level `semicolon`/`brace_close`/EOF and discards the partial rule node, continuing the loop; trailing `whitespace` tokens are skipped. `Prepare` pushes `StylesheetNode` (`parser/nodes/stylesheet.h`, `NodeAdapter<Stylesheet>`); `Emit` pops rule nodes until `stylesheet` and moves them into `m_rules` in order. This is the `ParserTokenSink` start state (sibling item). Stop condition: `Select-String -Pattern "class stylesheet" src/components/data/formats/css/parser/states/_1/stylesheet.h` prints the class line.
