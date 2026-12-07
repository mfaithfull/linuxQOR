---
Type: Plan
Title: "Collections and DOM views"
Parent: "../plan.md"
Level: 1
Cursor: 3
Items:
  - Title: NodeList live view
    Status: Atomic
    Content:
  - Title: HTMLCollection and getElementsBy
    Status: Atomic
    Content:
  - Title: NamedNodeMap and attributes
    Status: Atomic
    Content:
  - Title: DOMTokenList and classList
    Status: Atomic
    Content:
  - Title: DOMStringMap and dataset
    Status: Atomic
    Content:
  - Title: Build gate qor_html
    Status: Atomic
    Content:
---

## Goal

The live collection and attribute-view classes (D135) - `NodeList`, `HTMLCollection`, `NamedNodeMap`, `DOMTokenList`/`classList`, `DOMStringMap`/`dataset` - in a new `html/collections/` directory, replacing the snapshot-vector seams.

## Context

Inherited from the parent plan (4 Dec 2026):

- Parent goal: complete the D100-deferred HTML5 DOM interface categories on the finished `qor_html` module; this plan is the second root item, after the qor_css prerequisites and before Node text and markup, CSS style attribute, Traversal and selectors, Range and Selection, Events and dispatch.
- Locked decisions: D134 (scope), D135 (live views replace the snapshot seam), D136-D138 (other categories). Inherited from html5dom: D94 (location, namespace `qor::data::html`), D95 (DOM owns tree structure; data in sgml structs), D96 (`std::u32string`), D97 (WebIDL attributes as member functions), D100 (first-pass scope - its `childNodes()`/`attributes()` vector seam is what this plan amends), D102 (DOM misuse throws `qor::Serious`), D105-D108 (element family layout, `reflect.h`), D109-D111 (signal surface, untouched here). Inherited: D69, D78, D86.
- Sibling state: the qor_css prerequisites plan (first item) touches only qor_css; CssStyleAttribute reuses this plan's live-view idiom; Traversal and selectors returns `NodeList` from `querySelectorAll` and `HTMLCollection` from `getElementsByTagName` (built here).

Evidence of the seams being replaced (read 4 Dec 2026):

- `Node::childNodes() const -> std::vector<Node*>` (`model/node.h:71`) snapshots the parent's wrapped children; `Element::attributes() const -> std::vector<Attr>` (`model/element.h:35`) snapshots transient `Attr` views (`Attr` is a `(Element*, index)` view, name()/value()/specified()/ownerElement()).
- Identity cache (`model/document.h`): lazy `wrapSgmlNode`/`wrapElement`/`wrapLeaf`; element map keyed by `const sgml::Element*`, leaf map keyed by `LeafKey{parent,index}`; `sgml::Element::Children` is `std::vector<sgml::Node>`; `sgml::Element::Attributes` is a flat `std::vector<DocumentAttribute>`; attribute lookup is case-insensitive ASCII (`findAttributeIndex`, `element.cpp`).
- `HTMLElement` already reflects `className` (`reflect.h` string reflector) - `classList` must stay consistent with it through the same attribute.
- `QORTestHTML` `node_tests.cpp` exercises `childNodes()` as a vector - fixtures move to the view API.

## Decisions

Choices this plan locks:

- **Handle-value views**: each collection is a small non-owning copyable handle storing `(Document*, anchor)` - e.g. `NodeList(Document*, Node* parent)`, `HTMLCollection(Document*, Element* root, query kind + name/class)`, `NamedNodeMap`/`DOMTokenList`/`DOMStringMap` over an `Element*`. Returned by value from the DOM accessors; liveness comes from re-deriving on every `length()`/`item()` call against the current sgml tree and identity cache (D135), never from a cached match list. This follows the transient-`Attr` precedent; no new ownership enters `Document`.
- **API shape** (D97): `length()` + `item(std::size_t) -> T*` (or value for `Attr`) + `operator[]`; out-of-range `item` returns null (spec) rather than throwing (D102 covers misuse arguments, not index misses). **Index-only - no iterator interface**: the views carry no `begin()`/`end()`; library code that range-for'ed the old vectors uses the snapshot helper below.
- **Files** (D69): `html/collections/{nodelist,htmlcollection,namednodemap,domtokenlist,domstringmap}.h/.cpp` + a real `purpose.md` for the new directory; all carry the license header and `// doc:` mirror line; all `.cpp` join the `qor_html` sources.
- **`getElementsByTagName`/`getElementsByClassName`** on `Document` and `Element` (fills the CoreNodeModel deferral): live `HTMLCollection` doing a document-order descendant walk at query time; tag match case-insensitive ASCII over the stored GI (HTML semantics, `NameCaseGeneral = false` storage); `getElementsByTagName("*")` matches all elements; the root's own element is excluded (spec).
- **`DOMTokenList`** (over the `class` attribute via `HTMLElement::classList()`): `item`/`length`/`contains`/`add`/`remove`/`toggle(name[, force])`/`replace(old,new)` (`contains`/`toggle`/`replace` return `bool`, `add`/`remove` void, `item` the token, `length` `std::size_t`); tokens split on ASCII whitespace; mutation re-serializes the token list into the attribute (single-space join - whitespace normalization is an accepted deviation); empty/whitespace-containing tokens throw `qor::Serious` (D102).
- **`DOMStringMap`** (over `data-*` via `HTMLElement::dataset()`): `has`/`get`/`set`/`remove` by camelCase name mapped to `data-<kebab>` (each ASCII upper -> `-lower`; a leading `_` maps to `data-_`); no enumeration in this pass (deviation recorded); invalid names throw `qor::Serious`.
- **Seam replacement**: `Node::childNodes()` returns `NodeList`, `Element::attributes()` returns `NamedNodeMap` (amends D100); `NamedNodeMap::item` returns `Attr` by value like today's vector; existing `QORTestHTML` fixtures using the vectors move to the view API. Library-internal `childNodes()` consumers - `elements/reflect.h` (`textOf`, `setText`), `elements/select.cpp`, `elements/table.cpp`, `elements/tableParts.h` - move to a private `Node::childNodesSnapshot()` helper (the current vector body behind it); `setText` collects children first, then removes (no mutation through a live view).

## NodeList live view

Create `html/collections/nodelist.h/.cpp` per Decisions; edit `model/node.h/.cpp`: `childNodes()` returns `NodeList` (drop the vector return) and add the private `Node::childNodesSnapshot()` (the old vector body) used by the internal call sites in `elements/reflect.h`, `select.cpp`, `table.cpp`, `tableParts.h` per Decisions. `NodeList` also backs `querySelectorAll` later, so keep the anchor general enough for a future query variant (a stored query kind enum + parameter, like `HTMLCollection`'s) - the selector variant itself is added by the Traversal and selectors plan.

## HTMLCollection and getElementsBy

Create `html/collections/htmlcollection.h/.cpp` (query kinds: by-tag, by-class, all; root = `Document` or `Element`); edit `model/document.h/.cpp` and `model/element.h/.cpp` to add `getElementsByTagName`/`getElementsByClassName` returning live `HTMLCollection`s per Decisions.

## NamedNodeMap and attributes

Create `html/collections/namednodemap.h/.cpp` (live over `sgml::Element::Attributes`; `getNamedItem(name)` case-insensitive); edit `model/element.h/.cpp`: `attributes()` returns `NamedNodeMap`.

## DOMTokenList and classList

Create `html/collections/domtokenlist.h/.cpp` per Decisions; edit `elements/htmlelement.h`: `classList()` returning a `DOMTokenList` over `this` (member function, D97; no stored state on the wrapper).

## DOMStringMap and dataset

Create `html/collections/domstringmap.h/.cpp` per Decisions; edit `elements/htmlelement.h`: `dataset()` returning a `DOMStringMap` over `this`.

## Build gate qor_html

Add `test/components/formats/html/collection_tests.cpp` (wire into the QORTestHTML `CMakeLists.txt` + `main.cpp` factory): live-semantics fixtures - `childNodes()` reflects append/remove/replace without re-fetch; `getElementsByTagName` sees a subtree insertion; `classList` add/remove/toggle round-trips through `className`; `dataset` camel/kebab mapping; out-of-range `item` null; misuse throws via try/catch + flag. Gate run (D78): build `qor_html QORTestHTML`, run `QORTestHTML.exe`. Stop condition: exit 0 with the collection fixtures included.

Done (5 Dec 2026): all six items landed. Gate green: QORTestHTML 29/29, exit 0 (8 collection fixtures: NodeList live view, `getElementsByTagName` live + case-insensitive + `*` + root-excluded, `getElementsByClassName`, NamedNodeMap live + `getNamedItem` + out-of-range null, classList add/remove/toggle/replace round-trip, classList misuse throws, dataset camel/kebab + leading `_`, dataset invalid-name throws). Implementation notes: `Node::childNodesSnapshot()` ended up **public**, not private as Decisions said - the free helpers in `elements/reflect.h` (`textOf`/`setText`) and `elements/tableParts.h` (`elementIndexOf`) are not members and need it; `parse_tests.cpp`/`signal_tests.cpp` helpers moved to it too. `NamedNodeMap::item` out-of-range returns `Attr(nullptr, max)` - the null-`Attr` idiom (`ownerElement() == nullptr` marks null). `NodeList` carries a `NodeListKind` (`Children`/`Selector`) + query parameter for the Traversal plan; the `Selector` kind throws `qor::Serious` until that plan implements it. Friend wiring: `NodeList`/`HTMLCollection` are friends of `Node` (`childStorage`) and `Document` (`wrapSgmlNode`/`wrapElement`); `NamedNodeMap` is a friend of `Element` (`elementStorage`/`findAttributeIndex`).
