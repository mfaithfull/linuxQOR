---
Type: Plan
Title: "Build the HTML5 DOM module"
Parent:
Level: 0
Cursor: 7
Items:
  - Title: Module skeleton and build
    Status: Refined
    Content: ./ModuleSkeletonAndBuild/plan.md
  - Title: Core node model
    Status: Refined
    Content: ./CoreNodeModel/plan.md
  - Title: Parse entry point
    Status: Refined
    Content: ./ParseEntryPoint/plan.md
  - Title: HTML element family
    Status: Refined
    Content: ./HtmlElementFamily/plan.md
  - Title: Event signals on EventTarget
    Status: Refined
    Content: ./EventSignalsOnEventTarget/plan.md
  - Title: QORTestHTML test app
    Status: Refined
    Content: ./QORTestHTMLTestApp/plan.md
  - Title: Deferred interface categories
    Status: Deferred
    Content:
---

## Goal

A new `qor_html` component at `src/components/data/formats/html` that provides the HTML5 DOM API over the qor_sgml document model: module outline and top-level interface categories in place, each category refined in a later session.

## Context

Origin: user request 4 Dec 2026, working from `https://developer.mozilla.org/en-US/docs/Web/API/HTML_DOM_API` and `https://www.w3.org/TR/2011/WD-html5-20110405/Overview.html` - both far too large to read at once, so each refinement session reads only its own category's slice.

Evidence of what the module stands on (read 4 Dec 2026):

- `qor_sgml` (`docs/wiki/modules/qor_sgml.md`): header-only engine, one-TU dll; `HTML_PROFILE` (`config/profiles.h:184-192`) is `SGMLREF` with `OmitTag` + `ShortTag` on; exports `parse`, `parse_dtd`, `parse_sgml` (`sgml.h:23-38`); `emit` (`sgml.h:40-67`) serializes the model back through the same config (D84).
- The model to wrap (`model/document.h`): `Document{ HasDeclaration, Declaration, Children, Dtd, Root() }`, `Element{ GI, Attributes, Children }`, `Node{ Kind(Element|Text|PI|Comment), Text, shared_ptr<Element> }`, `DocumentAttribute{ Name, Value, RawSpan }` - all `std::u32string`. No parent or sibling links; no node identity; attributes are a flat vector.
- `qor_signals` (`docs/wiki/modules/qor_signals.md`): vendored CsSignal, `SignalBase`/`SlotBase`, `qor_pp_signal*` macros; linked as `qor_module qor_host qor_thread`.
- `src/components/data/formats/CMakeLists.txt` adds `json`, `sgml`, `ttf` only - `html` is new.
- Nothing in-tree consumes `qor_sgml` yet; `qor_html` will be its first consumer and must link the dll (or the facade) rather than recompile the engine.

## Decisions

User-confirmed 4 Dec 2026; recorded in `docs/agent/DECISIONS.md`, not restated here:

- D94: `qor_html` at `src/components/data/formats/html`, namespace `qor::data::html`, D86 component pattern.
- D95: DOM owns the tree structure; all contained data stays in the sgml model structs so the emitter round-trips the DOM.
- D96: DOMString is `std::u32string` throughout.
- D97: WebIDL attributes are member functions (`std::u32string accessKey();`), not data members.
- D98: core structural APIs real; behavior/presentation methods empty first-pass bodies.
- D99: events are named `qor_signals` members on `EventTarget`; Event hierarchy, `addEventListener`, capture/bubble dispatch deferred.
- D100: first-pass scope = core node model + full HTML5 element family + parse entry point; collections, CSS, traversal/selectors, Range/Selection deferred.

Inherited, linked not restated: D69 (one substantial class per file), D78 (`cmakebuild` only), D84 (parse -> model -> emit), D86 (component pattern).

## Module skeleton and build

`CMakeLists.txt` (`set(target qor_html)`, SHARED, links `qor_module qor_error qor_sgml qor_signals`), the module stamp TU (`html.cpp`, `ThisModule`, `QOR_HTML` token, `qor_pp_module_interface(QOR_HTML)` exports), `purpose.md`, `add_subdirectory(html)` in `src/components/data/formats/CMakeLists.txt`, and the directory layout that mirrors the DOM categories (`model/` for the core node classes, `elements/` for the HTML family, `events/` for EventTarget/signals). One substantive class per TU (D69): each class gets a header and, when it has function bodies, a `.cpp`.

## Core node model

The DOM core over sgml storage (D95): `Node`, `Element`, `Attr`, `Text`, `Comment`, `DocumentFragment`, `DocumentType`, `ProcessingInstruction`, `Document` in `qor::data::html`. Wrappers over `sgml::Element`/`sgml::Node`/`DocumentAttribute`; `Document` wraps `sgml::Document`. Core methods real (D98): `appendChild`, `insertBefore`, `removeChild`, `replaceChild`, `setAttribute`, `getAttribute`, `removeAttribute`, `hasAttribute`, `nodeName`/`nodeType`/`nodeValue`, `ownerDocument`. Settled by the child plan (4 Dec 2026): identity is one wrapper per sgml node cached in `Document` (elements keyed by stable `sgml::Element*`, leaves by `(parent, index)` re-keyed on mutation); parent links live on the DOM wrappers; `childNodes()` returns `std::vector<Node*>` snapshots as the `NodeList` seam (D100); DOM misuse throws `qor::Serious` (D102); `DocumentType` rests on a new `Doctype` node kind added to qor_sgml (D101, child plan `CoreNodeModel/SgmlDoctypeSupport/`).

## Parse entry point

`Document::parse(const std::u32string&)` calling `parse_sgml` with `HTML_PROFILE`, then wrapping the resulting `sgml::Document`; a `DOMParser` class as the W3C-shaped entry (`parseFromString`). Round-trip gate: parse -> mutate -> `emit` reproduces well-formed markup. Settled by the child plan (4 Dec 2026): both entries return `std::unique_ptr<Document>` (the DOM `Document` is non-movable); parse failure throws `qor::Serious` carrying the sgml `Diagnostic` (D103); `Document::serialize(EmitOptions)` is the DOM-side emit path returning a `std::u32string` (D96); `DOMParser::parseFromString` takes a mimeType and accepts only `text/html`; HTML raw-text bodies (script/style/title/textarea) get a qor_sgml engine change first (D104, child plan `ParseEntryPoint/SgmlRawTextElements/`); the gate is build-only, round-trip fixtures land in QORTestHTML.

## HTML element family

`HTMLElement : Element` plus the HTML5 `HTML*Element` family, settled by the child plan (4 Dec 2026): enumeration is MDN's current element-interface list, ~66 classes incl. `HTMLElement`/`HTMLUnknownElement`, obsolete basefont/font/frame/frameset excluded (D105); trivial reflectors share one header per category, substantial classes get own file pairs (D106); only non-deprecated IDL attributes are reflected, via internal `reflect.h` string/bool/int/double/enum helpers over the sgml attribute accessors (D107); no public `textContent`/`innerHTML` - an internal text helper backs `option.text`, `script.text`, `textarea.value` etc. (D108); a GI-to-class factory in `elements/elementfactory.h/.cpp` is consulted by the identity cache's wrapper creation and `createElement` (case-insensitive ASCII, `HTMLElement` for no-interface tags, `HTMLUnknownElement` fallback); collection-backed members absent, behavior methods empty (D98/D100). Child plans: `HtmlElementFamily/StructureTextHeadElements/`, `HtmlElementFamily/FormControls/`, `HtmlElementFamily/TablesMediaEmbeds/`.

## Event signals on EventTarget

`EventTarget` base for `Node`/`Document`/elements exposing named `qor_signals` members per DOM event (`click`, `input`, `change`, `keydown`, `keyup`, `focus`-family, `load`, ...) (D99). The child plan decides the signal payload type while the Event hierarchy is deferred (minimal: event name + target pointer), which named signals each element category carries, and how a signal is fired (a protected `dispatch`-style helper).

## QORTestHTML test app

`test/components/formats/html/` mirroring `QORTestSGML` (D94): own `CMakeLists.txt` + `main.cpp`, wired through `test/components/formats/CMakeLists.txt`. Settled by the child plan (4 Dec 2026): link list appends `qor_html qor_sgml qor_signals` to the sgml-mirrored framework set; sources `main.cpp parse_tests.cpp node_tests.cpp element_tests.cpp signal_tests.cpp` with inline `U"..."` fixture literals (no fixture files); round-trip policy is re-parse-and-compare-DOM-shape, never markup-string comparison (user, 4 Dec 2026); exception fixtures use try/catch + flag (test_uri precedent); the gate is build **and run** of `QORTestHTML.exe` to exit 0 (user, 4 Dec 2026) - this is where the deferred round-trip gate finally runs.

## Deferred interface categories

Out of this effort (D100), each its own future plan when picked up: collections and attribute views (`NodeList`, `HTMLCollection`, `DOMTokenList`/`classList`, `DOMStringMap`/`dataset`), CSS (`CSSStyleDeclaration`, `style`), traversal and selectors (`NodeIterator`, `TreeWalker`, `NodeFilter`, `querySelector`/`matches`), Range/Selection, and the DOM `Event` class hierarchy with `addEventListener`/`removeEventListener` and capture/bubble dispatch (D99).

Picked up 4 Dec 2026 as the `../HTML5DomInterfaces/plan.md` tree (D134-D138); that tree's root items cover all five categories plus public `textContent`/`innerHTML`.

## Handoff

Tree complete 4 Dec 2026 - every root item Refined or Deferred. To execute, pick a root item and run its plan with `/implement` (or `/to-tickets` to fan out); each plan's items are the work order and `Cursor:` tracks execution. Deepest complete plans per item, in dependency order:

1. `CoreNodeModel/SgmlDoctypeSupport/plan.md` (D101 engine change) and `ParseEntryPoint/SgmlRawTextElements/plan.md` (D104 engine change) first - both are qor_sgml prerequisites with their own QORTestSGML gates.
2. `ModuleSkeletonAndBuild/plan.md` - the dll skeleton everything else lands in.
3. `CoreNodeModel/plan.md` - the core classes over the doctype change.
4. `ParseEntryPoint/plan.md` - parse/serialize/DOMParser over the raw-text change.
5. `HtmlElementFamily/plan.md` with children `StructureTextHeadElements/`, `FormControls/`, `TablesMediaEmbeds/`.
6. `EventSignalsOnEventTarget/plan.md` - EventTarget re-parenting and the D110 signal set.
7. `QORTestHTMLTestApp/plan.md` - the first consumer; its build-and-run gate closes the module.

Executed 4 Dec 2026: every root item run (Cursor 7). Gates green - `QORTestHTML.exe` 21/21 exit 0, `QORTestSGML.exe` 105/105 exit 0 (D101 doctype and D104 raw-text fixtures included). Deferred categories remain out of scope (D100).
