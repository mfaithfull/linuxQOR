---
Type: Plan
Title: "Node text and markup"
Parent: "../plan.md"
Level: 1
Cursor: 4
Items:
  - Title: textContent on Node
    Status: Atomic
    Content:
  - Title: Fragment parse entry
    Status: Atomic
    Content:
  - Title: innerHTML and outerHTML
    Status: Atomic
    Content:
  - Title: Build gate qor_html
    Status: Atomic
    Content:
---

## Goal

Public `Node::textContent` and `Element::innerHTML`/`outerHTML` (lifting the D108 exclusion, D134), with a `Document::parseFragment` entry so `innerHTML` set round-trips markup through the existing parse/emit path.

## Context

Inherited from the parent plan (4 Dec 2026):

- Parent goal: complete the D100-deferred HTML5 DOM interface categories on the finished `qor_html` module; this plan is the third root item, after the qor_css prerequisites and Collections and DOM views, before CSS style attribute, Traversal and selectors, Range and Selection, Events and dispatch.
- Locked decisions: D134 (textContent + innerHTML/outerHTML in scope, D108 lifted), D135 (live collections - `DocumentFragment` children are already spliced by `insertFragmentBefore`). Inherited from html5dom: D95 (data in sgml structs; emit round-trips the DOM), D96, D97, D102 (`qor::Serious` misuse), D103 (parse failure throws `qor::Serious` carrying the sgml `Diagnostic`), D104 (raw-text elements script/style/title/textarea parse under `HTML_PROFILE`), D108 (internal text helper - kept for the element members that use it), D84 (parse -> model -> emit). Inherited: D69, D78, D86.
- Sibling state: Collections and DOM views (Refined - live views exist; `DocumentFragment` insertion splices via `Document::insertFragmentBefore`); Range and Selection later reuses `parseFragment`-adjacent fragment machinery; CssStyleAttribute is independent of this plan.

Evidence (read 4 Dec 2026):

- Internal text helper (D108): `detail::textOf(const Element&)` / `detail::setText(Element&, text)` in `elements/reflect.h:152+`, used by `option.text`, `script.text`, `textarea.value`, `button.value`, `a` text - `textOf` concatenates descendant `Text` node values; `setText` replaces the element's children with one `Text`.
- `Document::serialize(const sgml::EmitOptions&) -> std::u32string` (`model/document.h:83`) emits the whole `d_sgmlDoc` through `HTML_PROFILE` (D84/D95); `sgml::emit` walks a `sgml::Document` directly, so a scratch `sgml::Document` holding a copy of one subtree serializes that subtree.
- `Document::parse(const std::u32string&)` (`model/document.h:54`) wraps `sgml::parse` + `HTML_PROFILE`; failure throws `qor::Serious` (D103). `DocumentFragment` owns a DOM-side `std::vector<sgml::Node>` child storage; `Document` keeps created fragments in `d_fragments` (lifetime like the identity cache's).
- `sgml::Document::Children` is a plain `std::vector<sgml::Node>` - multiple top-level elements are representable, so a fragment body parses without a single root.

## Decisions

Choices this plan locks:

- **`textContent` per spec**: get - character-data nodes return their data; `Element`/`Document`/`DocumentFragment` return the concatenation of descendant `Text` values (reuses the `detail::textOf` walk generalized to `Node`); set - character-data nodes set their data; `Element`/`Document`/`DocumentFragment` remove all children and, for non-empty text, insert one `Text`. `Document`/`DocumentType` set on `Document` throws `qor::Serious` where the spec throws (doctype-only document misuse is out of scope; element/fragment/character-data cases are the tested surface).
- **`Document::parseFragment(const std::u32string&) const -> DocumentFragment*`**: runs `sgml::parse` with `HTML_PROFILE` on the string (the same entry `Document::parse` uses - no DTD validation; `parse_sgml` is the validating variant) and moves the resulting top-level `Children` into a new `DocumentFragment` (owned in `d_fragments`); failure throws `qor::Serious` carrying the `Diagnostic` (D103). Deviation recorded: this is the sgml engine's well-formed fragment parse, not the spec's error-recovering HTML5 fragment tree construction (unclosed tags fail rather than auto-close).
- **`innerHTML`/`outerHTML` on `Element` (and `innerHTML` on `DocumentFragment`)**: get - copy the subtree's `sgml::Node`s (elements share the `shared_ptr<sgml::Element>`, leaves copy the struct) into a scratch `sgml::Document` and `emit` it with the same profile/`EmitOptions` as `Document::serialize` (`innerHTML` = children, `outerHTML` = the element node itself); set - `parseFragment`, then remove all children and splice the fragment's children in (same mutation path as `insertFragmentBefore`, re-keying the leaf cache). `outerHTML` set is out of scope (spec-optional, no consumer).
- **No new files**: methods land on `model/node.h/.cpp`, `model/element.h/.cpp`, `model/documentfragment.h`, `model/document.h/.cpp`; the subtree-serialize helper is a private `Document` member (it needs the cache/profile context).

## textContent on Node

Edit `model/node.h/.cpp`: `std::u32string textContent() const` and `void textContent(const std::u32string&)` per Decisions (virtual-free: behavior switches on `nodeType()`); generalize the `detail::textOf` walk to `Node` (move it beside the new methods or have `reflect.h` call through).

## Fragment parse entry

Edit `model/document.h/.cpp`: `DocumentFragment* parseFragment(const std::u32string& markup) const` per Decisions (parse via `sgml::parse`/`HTML_PROFILE`, move `Children`, `qor::Serious` on failure).

## innerHTML and outerHTML

Edit `model/element.h/.cpp` and `model/documentfragment.h`: `innerHTML()` get/set, `outerHTML()` get per Decisions; add the private subtree-serialize helper to `Document`. Raw-text elements (`script`, `style`, `textarea`, `title`) serialize their bodies raw through the D104 path - no special casing in the DOM layer.

## Build gate qor_html

Add `test/components/formats/html/markup_tests.cpp` (wire into the QORTestHTML `CMakeLists.txt` + `main.cpp` factory): `textContent` get across node kinds and set replacing mixed children; `parseFragment` multi-root body and failure throw (try/catch + flag); `innerHTML` set -> document mutation visible through navigation and `serialize`; `innerHTML`/`outerHTML` get checked by **re-parse-and-compare-DOM-shape**, never markup-string comparison (user round-trip policy, 4 Dec 2026); raw-text element body round-trip. Gate run (D78): build `qor_html QORTestHTML`, run `QORTestHTML.exe`. Stop condition: exit 0 with the markup fixtures included.

Done (5 Dec 2026): all four items landed. Gate green: QORTestHTML 36/36, exit 0 (7 markup fixtures: textContent get across element/document/comment, set replacing mixed children + empty-string clear + Document set throws, parseFragment multi-root + innerHTML round-trip shape + failure throw, innerHTML set mutation seen by `getElementsByTagName`/`textContent`/serialize-reparse, innerHTML get re-parse shape, outerHTML re-parse shape, raw-text script/style round-trip). Implementation deviations:

- **`parseFragment` wraps the markup in a synthetic `qorfrag` root** before `sgml::parse` and unwraps the wrapper's children into the fragment - the sgml `StructureBuilder` enforces a single root ("content after root element"), so a bare multi-root body cannot parse directly. Diagnostic offsets are reported minus the wrapper prefix.
- **Unclosed tags auto-close, they do not fail** (corrects the earlier deviation note): with `HTML_PROFILE`'s `OmitTag` and no Dtd, `StructureBuilder::EndTagOmissible` returns true for every open element, so the wrapper's `</qorfrag>` closes any unclosed inner element (`<b>oops` yields `<b>oops</b>`). Failure still occurs on scanner errors (unterminated attribute value) and end tags matching no open element. This is closer to the spec's error-recovering fragment parse than the original note claimed.
- `textContent` get for `Element`/`Document`/`DocumentFragment` walks the `sgml::Node` storage recursively (no wrapper creation); `detail::textOf` in `reflect.h` stays as-is for the element members. Set on `Document`/`DocumentType` throws `qor::Serious`.
- Subtree serialize is `Document::serializeSubtree` (private): copies the nodes into a scratch `sgml::Document` (elements share the `shared_ptr<sgml::Element>`), emits `HTML_PROFILE` + default `EmitOptions`. `Element` and `DocumentFragment` are friends of `Document`; `DocumentFragment::innerHTML` is inline in `documentfragment.h` (which now includes `document.h`).
