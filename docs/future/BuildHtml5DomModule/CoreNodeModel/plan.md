---
Type: Plan
Title: "Core node model"
Parent: "../plan.md"
Level: 1
Cursor: 7
Items:
  - Title: Sgml doctype support
    Status: Refined
    Content: ./SgmlDoctypeSupport/plan.md
  - Title: Node base class
    Status: Atomic
    Content:
  - Title: Character data leaves
    Status: Atomic
    Content:
  - Title: Element and Attr
    Status: Atomic
    Content:
  - Title: DocumentFragment and DocumentType
    Status: Atomic
    Content:
  - Title: Document and identity cache
    Status: Atomic
    Content:
  - Title: Build gate qor_html
    Status: Atomic
    Content:
---

## Goal

The DOM core classes (`Node`, `Element`, `Attr`, `Text`, `Comment`, `ProcessingInstruction`, `DocumentFragment`, `DocumentType`, `Document`) in `qor::data::html` over sgml storage, with stable node identity, DOM-side navigation, and real tree surgery.

## Context

Inherited from the parent plan (4 Dec 2026):

- Parent goal: a new `qor_html` component at `src/components/data/formats/html` that provides the HTML5 DOM API over the qor_sgml document model; this plan is the core node model category, after the skeleton (ModuleSkeletonAndBuild, Refined) and before Parse entry point, HTML element family, Event signals, QORTestHTML.
- Locked decisions: D94 (location, namespace `qor::data::html`, D86 pattern), D95 (DOM owns tree structure/navigation; all contained data - GI, attributes, text, child lists - in the sgml model structs, wrappers not copies), D96 (DOMString is `std::u32string`), D97 (WebIDL attributes as member functions), D98 (core structural APIs real, behavior empty), D99 (events later, on EventTarget), D100 (first-pass scope; NodeList/HTMLCollection deferred), D101 (qor_sgml gains a Doctype node kind so doctypes round-trip), D102 (DOM misuse throws `qor::Serious`). Inherited: D69 (one substantial class per file pair), D78 (`cmakebuild` only), D84 (parse -> model -> emit), D86 (component pattern).
- Sibling root items: ModuleSkeletonAndBuild (Refined - `html.h`/`html.cpp`, `CMakeLists.txt` linking `qor_module qor_error qor_sgml qor_signals`, `model/` `elements/` `events/` dirs with purpose.md stubs all exist); Parse entry point (adds `Document::parse`/`DOMParser` and the first umbrella export); HTML element family; Event signals on EventTarget; QORTestHTML test app; Deferred interface categories.

Evidence of the storage being wrapped (read 4 Dec 2026):

- `sgml/model/document.h`: `enum class NodeKind { Element, Text, PI, Comment }`; `struct Node { NodeKind Kind; std::u32string Text; std::shared_ptr<Element> Element; }`; `struct Element { std::u32string GI; std::vector<DocumentAttribute> Attributes; std::vector<Node> Children; }`; `struct Document { bool HasDeclaration; XmlDeclaration Declaration; std::vector<Node> Children; std::shared_ptr<Dtd> Dtd; const Element* Root() const; }`; `struct DocumentAttribute { std::u32string Name, Value, RawSpan; }`.
- **Handle stability**: `sgml::Node` structs are stored *by value* in `std::vector<Node> Children` - their addresses move on every insert/erase. `sgml::Element` objects are `shared_ptr`-owned and their addresses are stable across sibling mutations. `parse`/`parse_sgml` return `std::optional<sgml::Document>` by value; moving the Document preserves Element addresses (shared_ptr).
- `sgml/sgml.h:40` `emit(const Document&, const ConcreteSyntax&, const EmitOptions&, Diagnostic*)` walks the sgml `Document` tree directly - DOM mutations must edit the sgml `Children` vectors in place (D95, no conversion step).
- Doctype today: `structure/builder.h:298-300` discards `TokenKind::DeclOpen`/`DeclClose`; `NodeKind` has no Doctype; `dtd/dtdmodel.h:103` `DoctypeDecl { std::u32string Name; ExternalIdentifier External; }` and `entities/entitymodel.h:31` `ExternalIdentifier { bool IsPublic; std::u32string PublicId, SystemId; }` already exist for the DTD prolog. D101 extends the document model to capture and re-emit doctypes.
- Name case: `HTML_PROFILE` (config/profiles.h:184-192) keeps `SGMLREF_NAMING` with `NameCaseGeneral = false` - parsed GI/attribute names keep source case; HTML's case-insensitive name matching must be done in the DOM layer.
- Error convention: qor_sgml never throws (Diagnostic + nullopt); `src/components/protocols/yaml` throws `qor::Serious` from `qor_error` (`src/qor/flyers/error/error.h`). D102 locks `qor::Serious` for DOM misuse.
- `DoctypeDecl` is reachable from `model/document.h` (it includes `dtd/dtdmodel.h`).

## Decisions

Choices this plan locks:

- **Identity cache in `Document`** (settles the parent's open question): one wrapper per sgml node, owned by `html::Document` as `std::unique_ptr`s. Elements keyed by `const sgml::Element*` (stable). Text/Comment/PI/Doctype keyed by `(const sgml::Element* parentOrNull, std::size_t index)`; tree surgery re-keys the affected parent's entries from the mutation point (O(siblings)).
- **Navigation is DOM-side** (D95): each `html::Node` stores its parent wrapper pointer; `previousSibling`/`nextSibling` locate the node's index in the parent's sgml `Children` and return the neighbor wrapper (created on demand). `parentNode()` is live; `childNodes()` returns a `std::vector<Node*>` snapshot - the seam standing in for the deferred `NodeList` (D100).
- **Detached nodes stay alive**: an `Element` wrapper holds a `std::shared_ptr<sgml::Element>` copy so the subtree survives removal; a removed Text/Comment/PI/Doctype wrapper moves its erased `sgml::Node` struct into wrapper-owned storage and moves it back into the parent vector on re-attach. Data stays in sgml structs (D95).
- **Tree surgery is same-document only**: a node whose owner `Document` differs from the target's throws `qor::Serious` (D102); cross-document adoption is deferred. `insertBefore(child, nullptr)` == `appendChild`.
- **Attribute name matching is case-insensitive ASCII** (HTML semantics; storage keeps parsed case per `NameCaseGeneral = false`). `setAttribute` updates the existing entry's `Value` preserving stored `Name` case, else appends with empty `RawSpan`. `getAttribute` returns `std::optional<std::u32string>` (nullopt = DOM null).
- **`Attr` is a transient view** over `(Element*, index)` - name()/value()/ownerElement()/specified(), not cached; wrapper identity across attribute mutation is a known first-pass deviation from spec.
- **No text normalization**: adjacent `Text` siblings are never merged; `createTextNode("")` allowed.
- **`nodeType` uses spec numbers** (Element 1, Attribute 2, Text 3, Comment 8, Document 9, DocumentType 10, DocumentFragment 11) as an enum; **`nodeName` returns the GI as stored** (no spec uppercase folding - first-pass deviation, round-trip fidelity).
- **Exports land now**: every public class carries `qor_pp_module_interface(QOR_HTML)` (amends the skeleton plan's assumption that the first export waits for the Parse entry point; the token is already a PRIVATE define on the target).
- **File layout** (D69): `html/model/{node,element,attr,document,documentfragment,documenttype,text,comment,processinginstruction}.h`; `.cpp` for Node, Element, Attr, Document; the thin leaves (Text, Comment, ProcessingInstruction, DocumentFragment, DocumentType) are header-only. Every file carries the license header and `// doc: docs/src/components/data/formats/html/model/<name>.md` mirror line.
- `html::Document` owns its `sgml::Document` by value, constructed from `sgml::Document&&` (the Parse entry point item will call it); non-copyable and non-movable (the cache holds interior pointers).

## Sgml doctype support

Prerequisite engine change (D101): `qor_sgml` document model gains `NodeKind::Doctype` + a `DoctypeDecl` payload, the builder captures the first `<!DOCTYPE ...>` before the root element, the emitter re-emits it, and QORTestSGML fixtures cover capture + round-trip. Child plan: `./SgmlDoctypeSupport/plan.md`.

## Node base class

`html/model/node.h` + `node.cpp`: `class QOR_HTML Node` - protected owner-`Document` pointer, parent-wrapper pointer, and a storage handle (for Elements the `shared_ptr<sgml::Element>` plus `(parentElement*, index)`; for leaf kinds `(parentElement*, index)` with wrapper-owned `sgml::Node` storage when detached). Public: `nodeType()`, `nodeName()`, `nodeValue()` (`std::optional<std::u32string>`), `parentNode()`, `parentElement()`, `previousSibling()`, `nextSibling()`, `childNodes()`, `appendChild(Node*)`, `insertBefore(Node*, Node* refOrNull)`, `removeChild(Node*)`, `replaceChild(Node*, Node*)`, `cloneNode(bool deep)`, `ownerDocument()`. Mutation bodies in the `.cpp` edit the owning sgml `Children` vector and call the Document cache's re-key helpers (`friend Document`); misuse checks throw `qor::Serious` (D102). `cloneNode` deep-copies the sgml subtree with fresh `shared_ptr`s.

## Character data leaves

`html/model/text.h`, `comment.h`, `processinginstruction.h` (header-only, each `: Node`): `Text::data()` get/set writing the sgml `Node::Text` at the handle; `Comment::data()`; `ProcessingInstruction::target()` (leading token of the sgml PI `Text`) and `data()` (remainder); `nodeValue()` overrides per spec (text/comment/PI data; null for element-like). `nodeName` is `#text`/`#comment`/the PI target.

## Element and Attr

`html/model/element.h` + `element.cpp`: `class QOR_HTML Element : Node` - `nodeName()` = GI; `getAttribute(const std::u32string&) -> std::optional<std::u32string>`, `setAttribute(name, value)`, `removeAttribute(name)`, `hasAttribute(name) -> bool`, all case-insensitive ASCII over the flat `Attributes` vector; `attributes() -> std::vector<Attr>` snapshot. `html/model/attr.h` + `attr.cpp`: `class QOR_HTML Attr : Node` (nodeType 2) - `name()`, `value()`, `specified()`, `ownerElement()`; transient view per Decisions.

## DocumentFragment and DocumentType

`html/model/documentfragment.h` (header-only, `: Node`, nodeType 11): owns a DOM-side `std::vector<sgml::Node>` as its child storage (still sgml structs, D95) so a fragment can be built before insertion; inserting it splices its children into the target parent. `html/model/documenttype.h` (header-only, `: Node`, nodeType 10): `name()`, `publicId()`, `systemId()` reading the `DoctypeDecl` payload the D101 engine change produces.

## Document and identity cache

`html/model/document.h` + `document.cpp`: `class QOR_HTML Document : Node` (nodeType 9) - ctor from `sgml::Document&&`, non-copyable/non-movable; owns the `sgml::Document` and the identity cache (element map keyed by `const sgml::Element*`; leaf map keyed by `(parentElement*, index)`, re-keyed by the mutation helpers); `createElement(const std::u32string&)`, `createTextNode(const std::u32string&)`, `createComment(const std::u32string&)`, `createDocumentFragment()`, `documentElement()` (wrapper of `Root()`), `doctype()` (first Doctype child wrapper). Cache is populated lazily (wrapper created on first access from any navigation or query). `getElementsByTagName`/selectors stay deferred (D100).

## Build gate qor_html

Gate run (D78): `cmake -S . -B cmakebuild` then `cmake --build cmakebuild --target qor_html --config Debug`. Stop condition: exit 0 and `cmakebuild/src/components/data/formats/html/Debug/qor_html.dll` exists with the model classes compiled in. No consumer links it yet (QORTestHTML root item); the sgml doctype change's own gate is in its child plan.
