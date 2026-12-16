---
Type: Plan
Title: "Per-at-rule semantics"
Parent: "../plan.md"
Level: 1
Cursor: 5
Items:
  - Title: AtRuleKind discrimination
    Status: Atomic
    Content:
  - Title: Typed at-rule subclass headers
    Status: Atomic
    Content:
  - Title: Typed prelude parsers
    Status: Atomic
    Content:
  - Title: At-rule name dispatch wiring
    Status: Atomic
    Content:
  - Title: QORTestCSS at-rule gate
    Status: Atomic
    Content:
---

## Goal

Typed `AtRule` subclasses for `@media`, `@import`, `@font-face`, `@keyframes`, `@supports` (D141): the generic grammar stays, the node adapter specializes by at-keyword name, and typed preludes ride the D140 component-value view.

## Context

Inherited from the parent plan (5 Dec 2026):

- Parent goal: complete the BuildQorCssLibrary deferred categories on the finished, green `qor_css`; this item gives the five named at-rules typed preludes/structures on top of the Component value model (Refined), Comment preservation (Refined), and CSS nesting (Refined) items.
- Locked decisions: D139 (scope), D141 (typed subclasses for the five at-rules, generic `AtRule` otherwise - this plan), D140 (component-value view - the prelude parsers ride it), D142 (nested rules in qualified blocks - `@media`/`@supports` blocks already keep the D121 vectors), D143 (comments), D144/D145/D146 (siblings). Inherited from qor_css: D113 (CSS Syntax L3; at-rule *contents* per CSS Conditional/Media Queries/Fonts/Animations specs), D114 (prelude text canonical - stays; typed fields are derived), D118 (structural `operator==`), D120/D121 (ownership, two block vectors), D125 (drop-rule unchanged), D126 (arena-span text). Inherited: D69, D78, D84, D86.
- Sibling root items: Selectors Level 4 completion; cssRules mutation views; Error recovery fidelity.

Evidence of the qor_css state (read 5 Dec 2026):

- `parser/states/_2/atrule.cpp` `atPreludeRun` assembles the at-rule prelude as concatenated token text (nesting-aware), then the block is the mixed list; `parser/nodes/atrule.h` builds the `AtRule` model object and knows the at-keyword name at build time - the single specialization point.
- `model/atrule.h`: `AtRule{ m_name, m_prelude text, m_rules, m_declarations }`, `GetType() == RuleType::at`, virtual `equals()`.
- D140 landed: `parseComponentValues(const std::u32string&) -> std::vector<ComponentValue>` exported from `cssparse.h/.cpp`, `ComponentValue` types in `model/componentvalue.h` (functions, simple blocks, simple components).
- `@media`/`@supports` blocks already hold nested rules (D121 vectors); `@font-face`/`@import` blocks/preludes are declarations/text today; `@keyframes` inner rules are nested `QualifiedRule`s with key-list selector text.

## Decisions

Choices this plan locks:

- **Specialization point**: `parser/nodes/atrule.h` (the node adapter) dispatches on the at-keyword name when building the model - the grammar states `_2/atrule` stay generic and D125 recovery is untouched. A new `parser/atrulespecialize.h/.cpp` holds the per-name prelude parsers (hand-written over `parseComponentValues` output, `SelectorParser` precedent; a malformed typed prelude leaves the typed fields empty and keeps the generic text - never a throw, never a drop: the rule still round-trips as generic text).
- **Discrimination**: `AtRule` gains `AtRuleKind m_kind` (`Generic`, `Media`, `Import`, `FontFace`, `Keyframes`, `Supports` in `model/rulemodel.h` beside `RuleType`); `RuleType` stays `{qualified, at, comment}`; `equals()` compares `m_kind`; consumers `dynamic_cast` or switch on `m_kind`.
- **Typed shapes** (header per class, D69; all derive from `AtRule`, keep the canonical text fields, structural `operator==`/`equals()` extended to the typed fields):
  - `model/mediarule.h` `MediaRule` + `MediaQuery{ modifier enum {None,Not,Only}, type text (`*` allowed), condition std::vector<ComponentValue> }` + `MediaQueryList m_queries`; a bare `(feature)` query has empty type text, a type-only query (`@media print`) an empty condition vector.
  - `model/supportsrule.h` `SupportsRule` + `std::vector<ComponentValue> m_condition`.
  - `model/importrule.h` `ImportRule` + `std::u32string m_url` (string/url text, quotes stripped) + `MediaQueryList m_media` (the `media`/`supports` prelude tail; `layer`/`supports` flags out of scope - if the tail contains `layer` or `supports`, leave `m_media` empty rather than mis-parsing; the canonical text still round-trips).
  - `model/fontfacerule.h` `FontFaceRule` - marker subclass (descriptors already live in `m_declarations`; no new fields).
  - `model/keyframesrule.h` `KeyframesRule` + `std::u32string m_name` (the prelude ident, or the string text for the quoted `@keyframes "name"` form); keyframe rules stay nested `QualifiedRule`s with key-list selector text (no `KeyframeRule` subclass - over-modeling).
- **Generator**: no change - subclasses keep the canonical `m_prelude`/block text, so `_atrule` serializes them exactly like generic at-rules and the §9 round-trip gate holds.
- **Unknown at-rules**: `AtRuleKind::Generic`, behavior byte-identical to today.

## AtRuleKind discrimination

Add `AtRuleKind` (`Generic`, `Media`, `Import`, `FontFace`, `Keyframes`, `Supports`) to `model/rulemodel.h` beside `RuleType`, and the `AtRuleKind m_kind` member + `equals()` comparison to `model/atrule.h` (default `Generic` so every existing construction site stays valid). Stop condition: `qor_css` builds.

## Typed at-rule subclass headers

Create `model/mediarule.h`, `model/supportsrule.h`, `model/importrule.h`, `model/fontfacerule.h`, `model/keyframesrule.h` per Decisions (license header + `// doc:` mirror line each; each derives from `AtRule`, sets `m_kind`, extends `equals()` to the typed fields); aggregate the five headers in `css.h`. No parser change. Stop condition: `qor_css` builds.

## Typed prelude parsers

Create `parser/atrulespecialize.h/.cpp`: media-query-list, supports-condition, import-parts, and keyframes-name parsers over `parseComponentValues` output per Decisions (hand-written, `SelectorParser` precedent; a malformed typed prelude leaves the typed fields empty and never throws); add the `.cpp` to the `qor_css` sources. Not yet wired. Stop condition: `qor_css` builds.

## At-rule name dispatch wiring

Wire the name dispatch into `parser/nodes/atrule.h`: on building the model object, switch on the at-keyword name (case-insensitive per CSS) to the typed subclass + its prelude parser; unknown names keep generic `AtRule`/`Generic` byte-identical to today. Existing fixtures that build a generic `AtRule` expectation for `@media`/`@import` (`roundtrip_tests.cpp:91`, `parse_tests.cpp:70`) now compare against a typed subclass - update those expectations to the typed shape in this item. Stop condition: `qor_css` builds and `QORTestCSS.exe` exits 0.

## QORTestCSS at-rule gate

Add `test/components/formats/css/atarule_tests.cpp` (wire into the QORTestCSS `CMakeLists.txt` + `main.cpp` factory): parse-shape fixtures for each typed at-rule (`@media screen and (min-width: 100px) { ... }` query list + nested rule, `@supports (display: grid) { ... }` condition, `@import url("a.css") print;` url + media, `@font-face { src: url(x); }` descriptors, `@keyframes spin { from {...} to {...} }` name + key rules), a malformed-typed-prelude fixture (typed fields empty, text round-trips, rule not dropped), and an unknown at-rule fixture staying `Generic`; round-trip fixtures for each (model equality). Gate run (D78): build `qor_css QORTestCSS`, run `QORTestCSS.exe`. Stop condition: exit 0 with the at-rule fixtures included.
