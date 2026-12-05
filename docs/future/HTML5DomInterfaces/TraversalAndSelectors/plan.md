---
Type: Plan
Title: "Traversal and selectors"
Parent: "../plan.md"
Level: 1
Cursor: 6
Items:
  - Title: NodeFilter interface
    Status: Atomic
    Content:
  - Title: NodeIterator
    Status: Atomic
    Content:
  - Title: TreeWalker
    Status: Atomic
    Content:
  - Title: Selector matcher
    Status: Atomic
    Content:
  - Title: querySelector family
    Status: Atomic
    Content:
  - Title: Build gate qor_html
    Status: Atomic
    Content:
---

## Goal

DOM traversal (`NodeFilter`, `NodeIterator`, `TreeWalker`) and selector queries (`matches`, `querySelector`, `querySelectorAll`) in `qor_html`, the latter matching against the qor_css selector AST (D136).

## Context

Inherited from the parent plan (4 Dec 2026):

- Parent goal: complete the D100-deferred HTML5 DOM interface categories on the finished `qor_html` module; this plan is the fifth root item, after the qor_css prerequisites (its D136 AST is consumed here), Collections and DOM views (whose `NodeList` backs `querySelectorAll`), and Node text and markup, before Range and Selection, Events and dispatch.
- Locked decisions: D135 (live views; `NodeList` handles carry a query kind), D136 (AST in qor_css; DOM-side matching; parse errors throw `qor::Serious`). Inherited from html5dom: D95 (tree data in sgml structs), D96, D97, D102 (`qor::Serious` misuse), D105 (element family; GI case-insensitivity is DOM-side). Inherited: D69, D78, D86.
- Sibling state: qor_css prerequisites (Refined - `parseSelector` exported from `cssparse.h`; AST types in `model/selector.h`); Collections and DOM views (Refined - `NodeList(Document*, anchor)` with query-kind enum exists).

Evidence (read 4 Dec 2026):

- AST subset available (CssSelectorAst plan): `SelectorList`/`ComplexSelector`/`CompoundSelector`/`SimpleSelector` with kind enum, `AttributeSelector{ name, op, value, caseSensitive }`, `Nth{ a, b }`, nested lists for `:not`/`:is`; pseudo-elements flagged non-matching.
- DOM navigation primitives to walk: `Node::childNodes()` (live `NodeList`), `parentNode()`, `previousSibling()`/`nextSibling()`, `Element::getAttribute` (case-insensitive ASCII), `Document::documentElement()`; sibling/child element sequences are the `Element`-kind entries of the parent's `sgml::Element::Children`.
- `sgml::Node::Kind` distinguishes Element/Text/PI/Comment/Doctype, so `:empty` (no children of any kind) is decidable from storage.

## Decisions

Choices this plan locks:

- **Files** (D69): `html/traversal/{nodefilter,nodeiterator,treewalker}.h/.cpp` and `html/selectors/matcher.h/.cpp`, each directory with a real `purpose.md`; license header + `// doc:` mirror lines; the `.cpp` files join the `qor_html` sources.
- **`NodeFilter`**: abstract class, `enum class FilterResult { Accept, Reject, Skip };` and `virtual FilterResult accept(Node*) = 0;` (non-const: filters may mutate; spec allows). `whatToShow` is a `std::uint32_t` mask over the `NodeType` enum values (bit `1 << nodeType`); a node excluded by the mask is skipped without consulting the filter; `Reject` is honored only by `TreeWalker` (subtree skip) and behaves as `Skip` for `NodeIterator`.
- **`NodeIterator`/`TreeWalker` ownership**: value types constructed by callers (stack or their own storage); not owned by `Document`, no cache. **`NodeIterator`**: ctor `(Document*, Node* root, whatToShow = all, NodeFilter* = nullptr)`; `nextNode()`/`previousNode()` in document order over the subtree; `detach()` no-op. **`TreeWalker`**: same options plus `currentNode()` get/set (setting a node outside the subtree or rejected by the filter throws `qor::Serious`, D102) and `firstChild`/`lastChild`/`nextSibling`/`previousSibling`/`nextNode`/`previousNode`/`parentNode` moves honoring filter and mask.
- **Matcher** (`html/selectors/matcher.h/.cpp`, free functions in `qor::data::html`): `bool matches(const Element&, const model::css::ComplexSelector&)` and the `SelectorList` overload; compound selectors match the element itself; combinators walk parent (`>`, descendant) and preceding-sibling (`+`, `~`) chains through the DOM wrappers; type selectors compare case-insensitively ASCII against the stored GI; attribute selectors implement `=`, `~=`, `|=`, `^=`, `$=`, `*=` with the `i` flag; structural pseudo-classes (`:root`, `:empty`, `:first-child`, `:last-child`, `:only-child`, `:first-of-type`, `:last-of-type`, `:only-of-type`, the four `:nth-*` with `an+b` over element siblings, `:not`, `:is`) are computed over the DOM tree; pseudo-elements never match; `:nth-*` counts among element siblings of the same GI (case-insensitive).
- **`querySelector`/`querySelectorAll`/`matches`** on `Document`, `Element`, and `DocumentFragment` (descendants only, root excluded, document order): `querySelector(sel) -> Element*` (first match), `querySelectorAll(sel) -> NodeList` (a query-kind `NodeList` - **live**, re-querying on access; deviation from the spec's static `NodeList`, kept consistent with D135), `Element::matches(sel) -> bool`. Selector text is parsed via `parseSelector`; a syntax error propagates as `qor::Serious` (D136 child decision).

## NodeFilter interface

Create `html/traversal/nodefilter.h` (header-only abstract per Decisions) + `html/traversal/purpose.md`. Stop condition: `qor_html` compiles with the header included.

## NodeIterator

Create `html/traversal/nodeiterator.h/.cpp` per Decisions (document-order walk over wrapper navigation; filter/mask per Decisions).

## TreeWalker

Create `html/traversal/treewalker.h/.cpp` per Decisions (shared traversal helpers with `NodeIterator` may live in a `detail` header in the same directory).

## Selector matcher

Create `html/selectors/matcher.h/.cpp` + `html/selectors/purpose.md` per Decisions (include `src/components/data/formats/css/model/selector.h`).

## querySelector family

Edit `model/document.h/.cpp`, `model/element.h/.cpp`, `model/documentfragment.h`: add `querySelector`/`querySelectorAll`/(`Element::`)`matches` per Decisions; extend `NodeList` (Collections left the anchor general) with the selector-query variant - a stored query kind + the selector string (stored decoded) as its query parameter.

## Build gate qor_html

Add `test/components/formats/html/traversal_tests.cpp` and `selector_tests.cpp` (wire into the QORTestHTML `CMakeLists.txt` + `main.cpp` factory): iterator/walker order with mask and filter (accept/skip/reject), walker `currentNode` moves and misuse throw; matcher fixtures per selector kind (tag/id/class/attribute ops + `i`, combinators, structural pseudos, `:not`/`:is`, pseudo-element never-matches); `querySelector` first-match order, `querySelectorAll` live re-query after mutation, `matches`; bad selector throws via try/catch + flag. Gate run (D78): build `qor_html QORTestHTML`, run `QORTestHTML.exe`. Stop condition: exit 0 with the traversal and selector fixtures included.

## Done

Complete (5 Dec 2026): gate `QORTestHTML.exe` 57/57 exit 0.

- `html/traversal/`: `nodefilter.h` (header-only abstract, nested `FilterResult`, `nodeFilterShow(NodeType)`/`nodeFilterShowAll()` helpers), `nodeiterator.h/.cpp` (spec reference-node + before-reference pointer semantics; `Reject` behaves as `Skip`), `treewalker.h/.cpp` (movement methods never change `currentNode`; `currentNode(Node*)` throws `qor::Serious` for null/outside-subtree/filter-rejected), shared helpers in `traversal/traversaldetail.h` (planned `detail` header), `purpose.md`.
- `html/selectors/`: `matcher.h/.cpp` (right-to-left compound matching; combinators `>`/descendant/`+`/`~` over wrapper navigation; attribute ops `=`,`~=`,`|=`,`^=`,`$=`,`*=` with `i`; structural pseudos `:root,:empty,:first/:last/:only-child,:first/:last/:only-of-type,:nth-child,:nth-last-child,:nth-of-type,:nth-last-of-type,:not,:is`; pseudo-elements never match), `purpose.md`.
- `querySelector`/`querySelectorAll` on `Document`/`Element`/`DocumentFragment` + `Element::matches`; `NodeList` gained the selector query kind (live: re-parses and re-queries on every `length()`/`item()`, per D135).
- Deviations/fixes found while gating: `Node::previousSibling`/`nextSibling` passed `this` (the sibling) instead of `d_parent` as the parent argument to `wrapSgmlNode`, which made `wrapElement` re-point a cached element wrapper's `d_parent` at its own sibling and cycle the tree - fixed in `model/node.cpp`; `detail::previousInDocumentOrder` is the preorder predecessor (previous sibling's last descendant, else the parent), not a climb-to-sibling-subtree.
