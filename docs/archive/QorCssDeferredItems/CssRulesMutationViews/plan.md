---
Type: Plan
Title: "cssRules mutation views"
Parent: "../plan.md"
Level: 1
Cursor: 5
Items:
  - Title: Stylesheet parse and serialize entries
    Status: Atomic
    Content:
  - Title: Model mutation API
    Status: Atomic
    Content:
  - Title: qor_html CSSStyleSheet live handle
    Status: Atomic
    Content:
  - Title: Document.styleSheets collection
    Status: Atomic
    Content:
  - Title: Mutation gates
    Status: Atomic
    Content:
---

## Goal

The `cssRules` half of the deferred CSSOM mutation views (D145): a `qor_css` model mutation API plus exported `parseStylesheet`/`serializeStylesheet`, and `qor_html` `CSSStyleSheet` + a live `Document.styleSheets` over `<style>` elements with write-back.

## Context

Inherited from the parent plan (5 Dec 2026):

- Parent goal: complete the BuildQorCssLibrary deferred categories on the finished, green `qor_css`; the `CSSStyleDeclaration` half of the CSSOM views landed in the HTML5DomInterfaces tree via D137 - this item lands the rule-mutation half.
- Locked decisions: D139 (scope - CSSOM work is cssRules mutation), D145 (qor_css API + qor_html integration - this plan), D140-D144/D146 (siblings, all Refined when this runs). Inherited from qor_css: D118 (structural `operator==`), D120 (child rules via `vector<unique_ptr<Rule>>`, move-only - mutation moves these), D121 (block vectors), D128/D129 (pipeline shapes the new entries encapsulate), D136/D137 (the `cssparse.h/.cpp` exported-entry file and its `SetEOS(true)` + explicit-drain lesson); from html5dom-interfaces: D135 (live views replace snapshot vectors), D137 (the `CSSStyleDeclaration` cached-vector + write-back precedent in `html/css/`), the identity-cache precedent for per-node wrapper caching, the live `HTMLCollection` precedent for `styleSheets`. Inherited: D69, D78, D84, D86.
- Sibling root item: Error recovery fidelity.

Evidence of the state (read 5 Dec 2026):

- Whole-stylesheet pipelines are still test-only: `test/components/formats/css/cssreader.h` hand-wires `StringSource -> UnicodeTextFilter -> CopyFilter -> CssTokenizerFilter -> ParserTokenSink<stylesheet>` and `csswriter.h` the D129 Push generator drive; the library exports only the declaration-list and selector entries (D137/D136).
- Model: `Stylesheet{ vector<unique_ptr<Rule>> m_rules }`, `QualifiedRule{ m_selector, m_declarations, m_rules }` (post-CssNesting), `AtRule{ m_name, m_prelude, m_rules, m_declarations }` - no mutation members.
- `qor_html`: `html/css/cssstyledeclaration.h` live handle (cached declaration vector re-parsed when the `style` attribute text changes, write-back via `serializeDeclarationList`, attribute removed when the list empties); `html/collections/` live views; `qor_html` links `qor_css`.
- Gates today: `QORTestCSS.exe` green, `QORTestHTML.exe` green.

## Decisions

Choices this plan locks:

- **Exported entries** (`cssparse.h/.cpp`, D137 shape): `parseStylesheet(const std::u32string&) -> model::css::Stylesheet` (the cssreader chain inside the library, incl. the `SetEOS(true)` + explicit drain) and `serializeStylesheet(const Stylesheet&) -> std::u32string` (D129 Push drive over `_stylesheet`); the QORTestCSS helpers delegate to them (single wiring, no duplication).
- **Model mutation API** (members on `Stylesheet`, `QualifiedRule`, `AtRule` - the rule-list owners): `insertRule(std::unique_ptr<Rule>, size_t index)`, `appendRule(std::unique_ptr<Rule>)`, `deleteRule(size_t index)`, `clearRules()` over the `unique_ptr` vectors (D120); plus a text convenience `insertRule(const std::u32string& ruleText, size_t index)` that parses via the internal single-rule path (a `parseStylesheet` of the text whose result must hold exactly one rule, else `qor::Serious`) and inserts it. Out-of-range index throws `qor::Serious` (caller error, D102/D103 convention).
- **qor_html integration** (`html/css/cssstylesheet.h/.cpp`): `CSSStyleSheet` - a live handle (D135) owning a cached `Stylesheet` parsed from the `<style>` element's text, re-parsed when the element text changes (the `CSSStyleDeclaration` invalidation precedent); `cssRules()` exposes the rule vector (a live view over it), `insertRule(text, index)`/`deleteRule(index)` mutate the model and write back via `serializeStylesheet` into the element's text; `ownerNode` back-pointer. `<link>` sheets are out of scope (no fetching) - `styleSheets` covers `<style>` elements only.
- **`Document.styleSheets`**: a live collection (the `HTMLCollection` precedent) over `<style>` elements in document order, each mapped to a per-element cached `CSSStyleSheet` wrapper (identity-cache precedent); `length`/`item`/index.
- **No `@import` sheet graph**: imported sheets are not materialized as `CSSStyleSheet` objects.

## Stylesheet parse and serialize entries

Add `parseStylesheet`/`serializeStylesheet` to `cssparse.h/.cpp` per Decisions; make `test/components/formats/css/cssreader.h`/`csswriter.h` delegate to them. Stop condition: `qor_css` and `QORTestCSS` build and the existing fixtures still pass.

## Model mutation API

Add the mutation members to `model/stylesheet.h`, `model/qualifiedrule.h`, `model/atrule.h` per Decisions (index checks throw `qor::Serious`); the text convenience parses through the internal single-rule path. Stop condition: `qor_css` builds.

## qor_html CSSStyleSheet live handle

Create `html/css/cssstylesheet.h/.cpp` per Decisions (cached model, text-change invalidation, write-back, `ownerNode`); wire into `html.h` and the `qor_html` sources. Not yet reachable from `Document`. Stop condition: `qor_html` builds.

## Document.styleSheets collection

Add `Document::styleSheets()` as the live collection over `<style>` elements in document order with per-element cached `CSSStyleSheet` wrappers (the `HTMLCollection` + identity-cache precedents); `length`/`item`/index. Stop condition: `qor_html` builds and `QORTestHTML.exe` exits 0 (existing fixtures unchanged).

## Mutation gates

Add `test/components/formats/css/mutation_tests.cpp` (wire into the QORTestCSS `CMakeLists.txt` + `main.cpp` factory): `parseStylesheet`/`serializeStylesheet` round-trip, `appendRule`/`insertRule`/`deleteRule`/`clearRules` on `Stylesheet` and inside `AtRule`/`QualifiedRule` blocks, text-`insertRule` happy path + not-exactly-one-rule throw + out-of-range throw; add `test/components/formats/html/` fixtures: `styleSheets` length/item over `<style>` elements, `insertRule`/`deleteRule` write-back visible in the element text, external text edit re-parses the cached model. Gate run (D78): build `qor_css QORTestCSS qor_html QORTestHTML`, run `QORTestCSS.exe` then `QORTestHTML.exe`. Stop condition: both exit 0 with the mutation fixtures included.
