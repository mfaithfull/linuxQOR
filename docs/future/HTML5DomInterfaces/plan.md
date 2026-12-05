---
Type: Plan
Title: "HTML5 DOM interface categories"
Parent:
Level: 0
Cursor: 0
Items:
  - Title: qor_css prerequisites
    Status: Refined
    Content: ./QorCssPrerequisites/plan.md
  - Title: Collections and DOM views
    Status: Refined
    Content: ./CollectionsAndDomViews/plan.md
  - Title: Node text and markup
    Status: Refined
    Content: ./NodeTextAndMarkup/plan.md
  - Title: CSS style attribute
    Status: Refined
    Content: ./CssStyleAttribute/plan.md
  - Title: Traversal and selectors
    Status: Refined
    Content: ./TraversalAndSelectors/plan.md
  - Title: Range and Selection
    Status: Refined
    Content: ./RangeAndSelection/plan.md
  - Title: Events and dispatch
    Status: Refined
    Content: ./EventsAndDispatch/plan.md
---

## Goal

Complete the interface categories the BuildHtml5DomModule effort deferred (D100/D99) on the finished `qor_html` module: live collections and attribute views, `textContent`/`innerHTML`, `CSSStyleDeclaration` over the `style` attribute, traversal and selectors, Range/Selection, and the `Event` hierarchy with `addEventListener` and capture/bubble dispatch.

## Context

Origin: user request 4 Dec 2026 - take the `Deferred interface categories` item of `docs/future/BuildHtml5DomModule/plan.md` (tree terminal, all gates green) and plan its completion. The user confirmed scope and design choices the same day (D134-D138).

Evidence of what the effort stands on (read 4 Dec 2026):

- `qor_html` is complete and green: `src/components/data/formats/html` with `model/` (Node, Element, Attr, Text, Comment, PI, DocumentFragment, DocumentType, Document, DOMParser), `elements/` (~66 `HTML*Element` classes, `reflect.h` helpers, `elementfactory`), `events/eventtarget.h` (`EventTarget : qor::SignalBase`, header-only). Gates: `QORTestHTML.exe` 21/21 exit 0, `QORTestSGML.exe` 105/105 exit 0.
- Identity cache (`model/document.h`): `Document` owns wrappers as `unique_ptr`s - elements keyed by `const sgml::Element*`, leaves by `LeafKey{parent,index}` with `adjustLeafIndices`/`removeLeafWrapperAt`/`attachDetachedLeaf` re-key helpers; wrappers created lazily via `wrapSgmlNode`/`wrapElement`/`wrapLeaf`; `Node` stores `d_owner`, `d_parent`, `d_element` (shared_ptr), `d_index`, detached storage. Live views (D135) ride this cache.
- Current seams to replace: `Node::childNodes() -> std::vector<Node*>`, `Element::attributes() -> std::vector<Attr>` (transient `Attr` views); `getElementsByTagName`/`getElementsByClassName` absent (CoreNodeModel deferred them); no public `textContent`/`innerHTML` (D108; internal text helper backs `option.text`, `script.text`, `textarea.value`).
- Signals (D109-D111): named zero-arg members, e.g. `HTMLElement::click()` body `qor_pp_signal(click);`; `qor::connect(sender, &Cls::signal, receiver, &Receiver::slot)` / `qor::disconnect`; `SlotBase::sender()` = firing node during slot execution. `signal_tests.cpp` covers connect/fire.
- `qor_css` is complete and green (`QORTestCSS.exe` 18/18, main `QORTest.exe` 695/695): model `qor::data::model::css` (`Stylesheet`, `QualifiedRule`, `AtRule`, `Declaration{name, value, important}`, structural `operator==`); parser = `CssTokenizerFilter` (hand-written §4 machine, POD `cssTokenValue` items, u32 arena) + rule grammar `states/_1.._3` incl. `_2/declarationlist` and `_3/declaration` (D131 detects `!important` in the value run); generator states `_declaration`/`_stylesheet` etc. with D127 escaping. **No exported parse/serialize convenience function exists** - the QORTestCSS `cssreader.h`/`csswriter.h` hand-wire the pipelines (D128/D129). Selector parsing and CSSOM mutation views are in qor_css's own Deferred list (D136/D137 pick the first two up).
- Test apps: `test/components/formats/html` (`main.cpp` AppBuilder + `qor::test::Factory`, `parse_tests.cpp node_tests.cpp element_tests.cpp signal_tests.cpp`, inline `U"..."` fixtures, build **and run** exit 0); `test/components/formats/css` (`parse_tests.cpp roundtrip_tests.cpp`).

## Decisions

User-confirmed 4 Dec 2026; recorded in `docs/agent/DECISIONS.md`, not restated here:

- D134: scope = all five D100 deferred categories, plus public `textContent` and `innerHTML`/`outerHTML` (lifts the D108 exclusion).
- D135: `NodeList`, `HTMLCollection`, `NamedNodeMap`, `DOMTokenList`, `DOMStringMap` are live views; `childNodes()`/`attributes()` return them (amends the D100 snapshot seam).
- D136: selector parsing is a qor_css effort - Selectors Level 4 subset AST + parser over the existing tokenizer; `qor_html` matches against the AST.
- D137: qor_css gains exported `parseDeclarationList`/`serializeDeclarationList`; `CSSStyleDeclaration` is a live view over the `style` attribute through them; `qor_html` links `qor_css`.
- D138: hybrid events - per-type signal registry on `EventTarget`, `SlotBase`-derived `EventListener`s filtered by phase in their slot handlers, `dispatchEvent` walking capture/target/bubble; named D110/D111 members stay as fire points and also run `dispatchEvent` (amends D99).

Inherited, linked not restated: D94-D111 (html5dom module: location, sgml storage, DOMString, member-function attributes, identity cache, `qor::Serious` misuse, signal surface), D112-D133 (qor_css: CSS Syntax L3, model/parser/generator shape, arena spans, drop-rule), D69 (one substantial class per file), D78 (`cmakebuild` only), D84 (parse -> model -> emit), D86 (component pattern), D96 (`std::u32string`).

## qor_css prerequisites

Two qor_css changes the DOM categories depend on, mirroring how the sgml engine changes (D101/D104) front-loaded the html5dom tree: the exported declaration-list parse/serialize entries (D137) and the Selectors L4 subset AST + parser (D136). Child plan: `./QorCssPrerequisites/plan.md`; its gate is `QORTestCSS.exe` exit 0 with the new fixtures.

## Collections and DOM views

The live view classes (D135) in a new `html/collections/` directory: `NodeList` (backs `childNodes()`), `HTMLCollection` + `getElementsByTagName`/`getElementsByClassName` on `Document` and `Element`, `NamedNodeMap` (backs `attributes()`), `DOMTokenList` + `HTMLElement::classList`, `DOMStringMap` + `HTMLElement::dataset`. Child plan: `./CollectionsAndDomViews/plan.md`.

## Node text and markup

`Node::textContent` get/set per spec; a `Document::parseFragment` entry (parse a string through `sgml::parse`/HTML_PROFILE into a `DocumentFragment`, `qor::Serious` on failure per D103); `Element::innerHTML` get (serialize the subtree through the sgml emit path via a scratch document) and set (parse + splice), `outerHTML` get. Lifts D108 (D134). Child plan: `./NodeTextAndMarkup/plan.md`.

## CSS style attribute

`html/css/cssstyledeclaration.h/.cpp`: live view (D135) over the element's `style` attribute via the D137 qor_css entries - `getPropertyValue`/`setProperty`/`removeProperty`, `length`/`item`, `cssText` get/set, camelCase<->dashed name mapping, `!important` passthrough; `HTMLElement::style` returns the wrapper's lazily-created view. `qor_html` `CMakeLists.txt` gains `qor_css`. Child plan: `./CssStyleAttribute/plan.md`.

## Traversal and selectors

`html/traversal/`: `NodeFilter` (abstract accept callback), `NodeIterator` (next/previous), `TreeWalker` (firstChild/lastChild/nextSibling/... with filter). `html/selectors/`: matcher over the D136 qor_css AST (case-insensitive HTML tag names, id/class/attribute matching over the sgml attribute accessors) and `querySelector`/`querySelectorAll`/`matches` on `Document`/`Element`/`DocumentFragment`. Child plan: `./TraversalAndSelectors/plan.md`.

## Range and Selection

`html/ranges/`: `Range` storing live `(container, offset)` boundary points with the query surface (`collapsed`, `commonAncestorContainer`, `comparePoint`, `intersectsNode`) and the mutation surface (`deleteContents`, `extractContents`, `insertNode`, `surroundContents`, `selectNode`/`selectNodeContents`, `cloneRange`); `Selection` as a single-range holder behind `Document::getSelection` (no rendering semantics). Child plan: `./RangeAndSelection/plan.md`.

## Events and dispatch

The D138 hybrid: `html/events/event.h` (`Event`: type, target, currentTarget, eventPhase, bubbles, cancelable, preventDefault/stop flags), `eventlistener.h` (`SlotBase`-derived, `handleEvent` pure virtual, phase-filtered slot), per-type `EventSignal` registry on `EventTarget`, `addEventListener`/`removeEventListener`, `dispatchEvent` on `Node` walking the parent path capture->target->bubble, and the named D110/D111 members additionally running `dispatchEvent`. Child plan: `./EventsAndDispatch/plan.md`.

## Handoff

Tree complete 4 Dec 2026 - every root item Refined. To execute, pick a root item and run its plan with `/implement` (or `/to-tickets` to fan out); each plan's items are the work order and `Cursor:` tracks execution. Deepest complete plans per item, in dependency order:

1. `QorCssPrerequisites/plan.md` - the qor_css prerequisites (D137 declaration-list entries, then D136 selector AST via its child `QorCssPrerequisites/CssSelectorAst/plan.md`); gate `QORTestCSS.exe` exit 0.
2. `CollectionsAndDomViews/plan.md` - the live views everything else returns.
3. `NodeTextAndMarkup/plan.md` - textContent/innerHTML; `parseFragment` feeds Range later.
4. `CssStyleAttribute/plan.md` - needs item 1 (D137 entries) and the live-view idiom from item 2.
5. `TraversalAndSelectors/plan.md` - needs item 1 (D136 AST) and item 2 (collections as return types).
6. `RangeAndSelection/plan.md` - needs item 2 (fragments) and item 3 (parseFragment).
7. `EventsAndDispatch/plan.md` - independent of 2-6; last because it touches `EventTarget`/`HTMLElement` broadly.

Every category's gate is build of `qor_html` (or `qor_css`) **and run** of `QORTestHTML.exe` (or `QORTestCSS.exe`) to exit 0 with the category's new fixtures, per the html5dom test-app precedent.
