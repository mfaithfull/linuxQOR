---
Type: Plan
Title: "CSS generator"
Parent: ../plan.md
Level: 1
Cursor: 0
Items:
  - Title: Write generator.h aggregate
    Status: Atomic
    Content:
  - Title: Write _text escape state
    Status: Atomic
    Content:
  - Title: Write _declaration state
    Status: Atomic
    Content:
  - Title: Write _qualifiedrule and _atrule states
    Status: Atomic
    Content:
  - Title: Write _stylesheet state
    Status: Atomic
    Content:
  - Title: Aggregate and build qor_css with the generator
    Status: Atomic
    Content:
---

## Goal

The `qor_css` generator: `qor::data::generator::css` states mirroring the json generator that walk a `qor::data::model::css` model and emit canonical CSS Syntax §9 text (D126/D127 escaping) through `qor_generator` `ASCIIChar` states, compiling inside `qor_css`.

## Resume

Cursor 0: `Write generator.h aggregate` is the first unexecuted item.

## Context

Parent goal: a new `qor_css` component at `src/components/data/formats/css` that parses CSS stylesheets into an object model and regenerates CSS text from that model, mirroring the parser/generator/model shape of `qor_json`, gated by a `QORTestCSS` test app: parse validation first, then round-trip model-equality validation.

Parent locked decisions (linked, not restated): D112 (location, target `qor_css`, namespace `qor::data::generator::css`), D113 (CSS Syntax L3 normative), D114 (preludes/values as decoded raw text — the generator never interprets them), D115 (`std::u32string` model text, ASCII-only generator output via CSS escapes), D117 (generator mirrors json generator states; refined by D127), D118 (round-trip gate `model == reparsed_model`), D120 (model ownership: `Declaration` by value, child rules `std::vector<std::unique_ptr<Rule>>`), D121 (`AtRule` two block vectors; `Declaration` standalone), D133 (qualified-rule block is declarations only — `_qualifiedrule` emits no nested rules; at-rule blocks keep both vectors). New here: D126 (whitespace preserved in model text — generator emits it verbatim, §9 adjacency only for hex escapes), D127 (context-aware passthrough escaping). Inherited: D69, D78, D84, D86, D96.

Sibling titles: Module skeleton and build (Refined — `generator/` directory exists), CSS object model (Refined — `model/{rulemodel,declaration,qualifiedrule,atrule,stylesheet}.h`), CSS parser (Refined — produces the model the generator walks; D126 makes its arena spans whitespace-complete), QORTestCSS test app, Round-trip validation, Deferred CSS categories.

Evidence (read 4 Dec 2026):

- json generator shape (`src/components/data/formats/json/generator/states/`): `_string.cpp` pre-builds the fully escaped ASCII byte buffer in the ctor, then `Enter` pushes one `qor::components::generator::ASCIIChar` per position and `Resume` increments; at the end it sets `m_result.code = Result::SUCCESS` and `Workflow()->PopState()`. `_object.cpp` pushes child states (`_member`, `_comma`) and raw `ASCIIChar` states for the braces directly — no dedicated brace states. `generator/generator.h` is forward declarations only.
- Driver (`src/components/io/generator/`): `Generator : Workflow` with `SetInitialState`, `Generate()`, and a `Context` that is a fixed `byte*` buffer with `PutOctet`/`HasSpace` (`context.h`); `ASCIIChar` is the only output state (`state.h`). Test driver pattern (`test/components/formats/json/generator/test_jsongenerator.cpp`): stack buffer + `new_ref<Context>(buffer, size)` + `Generator generator(context)` + `SetInitialState(new_ref<_state>(&generator, ...))` + `Generate()`. The library provides states only; the pipeline `GeneratorSource` wiring is the test app's concern (sibling plans).
- Model surface (CssObjectModel plan): `Stylesheet{vector<unique_ptr<Rule>> m_rules}`, `QualifiedRule{u32string m_selector, vector<Declaration> m_declarations}`, `AtRule{u32string m_name, u32string m_prelude, vector<unique_ptr<Rule>> m_rules, vector<Declaration> m_declarations}`, `Declaration{u32string m_name, m_value; bool m_important}`; `Rule::GetType()` returns `RuleType::qualified`/`at`.
- §5.4/§9 facts (parent Context): identifier/string/number escaping rules in §5.4; §9 requires only round-trip `parse(serialize(parse(t))) == parse(t)`; a hex escape consumes 1–6 hex digits plus one optional trailing whitespace, so a trailing space after a hex escape never re-appears in token text.

## Decisions

Locked by this plan 4 Dec 2026 (user-confirmed), recorded in `docs/agent/DECISIONS.md`, not restated here:

- D126: whitespace-token characters live in the arena spans, so model text keeps inter-token whitespace; the generator emits model text verbatim and the §9 adjacency table only governs hex-escape trailing spaces. Refines D123.
- D127: `_text` uses context-aware passthrough escaping with a mode (`ident`, `run`, `value`): name code points, safe structural ASCII, and whitespace verbatim; escape `; { } " ' \`, control, and non-ASCII per §5.4 (plus `!` in `value` mode); `ident` mode escapes every non-name code point and hex-escapes a leading digit or `-`-digit start. Refines D117.

Settled here, not D-entries:

- State set: `_stylesheet`, `_qualifiedrule`, `_atrule`, `_declaration`, `_text`. Structural characters (`@` `:` `{` `}` `;`) are pushed as raw `ASCIIChar` states from the parent states (json `_object` brace precedent) — no dedicated separator states.
- `_text(Generator*, const std::u32string& text, TextMode mode)` pre-builds the escaped ASCII buffer in the ctor exactly like `_string`; `TextMode { ident, run, value }`. Hex escapes emit `\` + 1–6 hex digits + one space; ASCII specials use the short `\c` form.
- `_declaration`: `_text(name, ident)`, `ASCIIChar(':')`, `_text(value, value)`, and when `m_important` the ASCII chars `!important` (ten `ASCIIChar` pushes).
- `_qualifiedrule`: `_text(m_selector, run)`, `ASCIIChar('{')`, the declarations separated by `ASCIIChar(';')` (separator between, none after the last), `ASCIIChar('}')` — no nested rules (D133).
- `_atrule`: `ASCIIChar('@')`, `_text(m_name, ident)`, `_text(m_prelude, run)` when non-empty (the preserved leading whitespace of the prelude text separates it from the name, D126); when both block vectors are empty emit `ASCIIChar(';')`, else `{` + declarations separated by `;` + nested rules + `}`.
- `_stylesheet`: push each rule state in `m_rules` order, selecting `_qualifiedrule`/`_atrule` by `GetType()`; no separator between rules.
- Known lossy-but-model-equal case (D114 decoded text): string quotes are not in the model, so `@charset "utf-8"` regenerates as `@charset utf-8` — model-equal under D118. Round-trip fixtures assert model equality, never textual identity.
- The library ships states only; buffer sizing and the `Generator`/`Context` driving belong to the QORTestCSS and Round-trip validation siblings (json test precedent).

## Write generator.h aggregate

Create `src/components/data/formats/css/generator/generator.h` mirroring json's: include guard `QOR_PP_H_SRC_COMPONENTS_DATA_FORMATS_CSS_GENERATOR_GENERATOR`, namespace `qor::data::generator::css`, forward declarations of `_text`, `_declaration`, `_qualifiedrule`, `_atrule`, `_stylesheet`. Stop condition: the file exists and `Select-String -Pattern "class _stylesheet"` prints the forward-declaration line.

## Write _text escape state

Create `generator/states/_text.h/.cpp`: `class _text final : public qor::components::generator::GeneratorState` with ctor `(Generator*, const std::u32string& text, TextMode mode)` where `enum class TextMode { ident, run, value }` (D127). The ctor pre-builds a `std::vector<byte>` ASCII buffer walking the u32 text: `ident` mode passes name code points (`[A-Za-z0-9_-]`, non-ASCII handled below) and escapes everything else per §5.4, hex-escaping a leading digit or `-`+digit start; `run` mode additionally passes whitespace and safe structural ASCII (`: , . # ( ) [ ] * > + ~ = | ^ $ ? % &`) verbatim and escapes `; { } " ' \` plus control and non-ASCII; `value` mode is `run` plus escaping `!`. Non-ASCII and control code points become `\` + hex digits + one space (D126 adjacency); ASCII specials become `\c`. `Enter`/`Resume` walk the buffer pushing one `ASCIIChar` per position, ending with `Result::SUCCESS` + `PopState()` — the `_string.cpp` shape verbatim. Stop condition: `Select-String -Pattern "enum class TextMode" src/components/data/formats/css/generator/states/_text.h` prints the enum line.

## Write _declaration state

Create `generator/states/_declaration.h/.cpp`: `_declaration(Generator*, qor::data::model::css::Declaration*)` — position-driven `Enter`/`Resume` like `_object.cpp`: push `_text(m_name, ident)`, then `ASCIIChar(':')`, then `_text(m_value, value)`, then (if `m_important`) the ten `ASCIIChar` states spelling `!important`, then SUCCESS/PopState. Stop condition: `Select-String -Pattern "class _declaration" src/components/data/formats/css/generator/states/_declaration.h` prints the class line.

## Write _qualifiedrule and _atrule states

Create `generator/states/_qualifiedrule.h/.cpp` — `_qualifiedrule(Generator*, QualifiedRule*)` emitting selector `_text(run)`, `{`, declarations each preceded by `;` except the first (each via `_declaration`), `}` — no nested rules (D133) — and `generator/states/_atrule.h/.cpp` — `_atrule(Generator*, AtRule*)` emitting `@`, name `_text(ident)`, prelude `_text(run)` when non-empty, then `;` when both block vectors are empty else `{` + declarations (same `;`-between scheme) + nested rules + `}`. The nested-rule push in `_atrule` and the rule selection in `_stylesheet` share a named helper `PushRuleState(Generator*, Rule*)` (declared in `generator/states/_atrule.h`, defined in `_atrule.cpp`) that pushes `_qualifiedrule` or `_atrule` by `GetType()`. Model pointers stay alive because the model owns its members (D120), mirroring `_object.cpp`'s comment on model-owned children. Stop condition: `Select-String -Pattern "public qor::components::generator::GeneratorState"` over the two headers prints one line each.

## Write _stylesheet state

Create `generator/states/_stylesheet.h/.cpp`: `_stylesheet(Generator*, qor::data::model::css::Stylesheet*)` — for each rule in `m_rules` in order push `_qualifiedrule` or `_atrule` by `GetType()`; no separators; SUCCESS/PopState after the last. This is the initial state the test driver sets. Stop condition: `Select-String -Pattern "class _stylesheet" src/components/data/formats/css/generator/states/_stylesheet.h` prints the class line.

## Aggregate and build qor_css with the generator

Create `src/components/data/formats/css/cssgenerator.h` aggregating the generator state headers (mirror `jsonparser.h` shape), add `#include "src/components/data/formats/css/cssgenerator.h"` to `css.cpp` so the library build compile-checks them, and add `generator/states/_text.cpp`, `_declaration.cpp`, `_qualifiedrule.cpp`, `_atrule.cpp`, `_stylesheet.cpp` to the `add_library` source list in `src/components/data/formats/css/CMakeLists.txt`. Build in `cmakebuild` (D78): `cmake --build cmakebuild --target qor_css`. Stop condition: the build prints `qor_css` (or `qor_css.dll`) with no errors.
