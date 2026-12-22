---
Type: WikiPage
PageType: module
Title: "qor_html"
Target: qor_html
Status: current
LastVerified: 2026-12-22
Claims: 15
Summary: "The HTML5 DOM over the qor_sgml engine: wrapper model classes, an HTMLElement family, collections, traversal, ranges, CSS style integration, selector matching, and EventTarget listener/dispatch machinery."
Anchors:
  - { kind: in-tree, path: src/components/data/formats/html/CMakeLists.txt, symbol: qor_html, verified: 2026-12-06 }
  - { kind: in-tree, path: src/components/data/formats/html/CMakeLists.txt, anchor: commit:b0c42d6c535de38d9150200cfb1d39d70cb05954, verified: 2026-12-04 }
  - { kind: in-tree, path: src/components/data/formats/html/CMakeLists.txt, anchor: commit:c0b02725983436ab6157ebff5297781d90f5067a, verified: 2026-12-05 }
  - { kind: in-tree, path: src/components/data/formats/html/CMakeLists.txt, anchor: commit:e22bfa2c1df676c76c0497874594c60af05b3270, verified: 2026-12-06 }
  - { kind: in-tree, path: src/components/data/formats/html/CMakeLists.txt, anchor: commit:bed4ade0ad6f3d6ef64ee75d1bc6578f8a04c1e4, verified: 2026-12-21 }
  - { kind: in-tree, path: src/components/data/formats/html/model/document.h, symbol: Document, verified: 2026-12-06 }
  - { kind: in-tree, path: src/components/data/formats/html/model/node.h, symbol: Node, verified: 2026-12-06 }
  - { kind: in-tree, path: src/components/data/formats/html/model/domparser.h, symbol: DOMParser, verified: 2026-12-06 }
  - { kind: in-tree, path: src/components/data/formats/html/elements/elementfactory.h, symbol: ElementFactory, verified: 2026-12-06 }
  - { kind: in-tree, path: src/components/data/formats/html/events/eventtarget.h, symbol: EventTarget, verified: 2026-12-06 }
  - { kind: in-tree, path: src/components/data/formats/html/events/event.h, symbol: Event, verified: 2026-12-06 }
  - { kind: in-tree, path: src/components/data/formats/html/events/eventlistener.h, symbol: EventListener, verified: 2026-12-06 }
  - { kind: in-tree, path: src/components/data/formats/html/events/eventsignal.h, symbol: EventSignal, verified: 2026-12-06 }
  - { kind: in-tree, path: src/components/data/formats/html/css/cssstyledeclaration.h, symbol: CSSStyleDeclaration, verified: 2026-12-06 }
  - { kind: in-tree, path: src/components/data/formats/html/selectors/matcher.h, symbol: matches, verified: 2026-12-06 }
  - { kind: in-tree, path: src/components/data/formats/html/collections/htmlcollection.h, symbol: HTMLCollection, verified: 2026-12-06 }
  - { kind: in-tree, path: src/components/data/formats/html/traversal/treewalker.h, symbol: TreeWalker, verified: 2026-12-06 }
  - { kind: in-tree, path: src/components/data/formats/html/ranges/range.h, symbol: Range, verified: 2026-12-06 }
  - { kind: in-tree, path: test/components/formats/html/CMakeLists.txt, symbol: QORTestHTML, verified: 2026-12-06 }
Sources:
  - hook-b0c42d6c53-qor_html
  - hook-c0b0272598-qor_html
  - hook-e22bfa2c1d-qor_html
  - hook-bed4ade0ad-qor_html
Judges:
  - cmake --build cmakebuild --target qor_html --parallel 8
  - cmakebuild/src/components/data/formats/html/Debug/qor_html.dll
---

# qor_html

The folder's own `purpose.md` states the design the code keeps: the HTML5 DOM API
carried over the `qor_sgml` engine, where HTML is one fixed profile of the same
concrete-syntax engine (`HTML_PROFILE`) rather than a separate parser - the DOM owns
tree structure while all contained data stays in the sgml model structs, so the SGML
emitter round-trips the DOM.

- The library declaration is a 45-line `CMakeLists.txt`: `set(target qor_html)`
  (`:1`), `add_library(${target} SHARED ...)` (`:3-35`) over 32 TUs, PRIVATE
  `QOR_HTML` and version macros (`:40-43`), and a link line that includes
  `qor_css`, `qor_text` and `qor_codec` (`:45`).
- The folder is 94 files across eight subfolders (`collections`, `css`,
  `elements`, `events`, `model`, `ranges`, `selectors`, `traversal`): 32 `.cpp`
  (4,058 lines), 52 `.h` (2,539 lines), 9 `.md` (111 lines), and
  `CMakeLists.txt`.
- `html.h` is a pure umbrella: it includes 6 collection headers, 2 css headers,
  19 element headers, and 10 model headers (`:8-46`), then opens an empty
  `qor::data::html` namespace (`:48-50`); the dll's only module TU, `html.cpp`,
  registers the module and carries no code.
- The DOM is a wrapper layer over the sgml model: `model/` carries `Node`,
  `Element`, `Attr`, `Text`, `Comment`, `DocumentFragment`, `DocumentType`,
  `ProcessingInstruction` and `Document`, each wrapping a `qor::data::sgml`
  struct with parent links and one-wrapper-per-node identity held on the DOM side.
- The parse entry point is `DOMParser::parseFromString(source, mimeType)`
  (`model/domparser.h:20`) returning a `unique_ptr<Document>` - the only
  `qor_pp_module_interface(QOR_HTML)` parse surface.
- `events/` now carries the listener and dispatch machinery: `EventTarget`
  (`events/eventtarget.h:23`) exposes `addEventListener`, `removeEventListener`,
  and `dispatchEvent` (`:28-30`); `Event` (`events/event.h:24`) carries type,
  target, current target, phase, bubbling, cancelability, and propagation flags
  (`:42-48`); `EventListener` (`events/eventlistener.h:16`) has `handleEvent`
  (`:21`); and `EventSignal` (`events/eventsignal.h:16`) fires an `Event&`
  (`:19-21`).
- `elements/`: `HTMLElement : Element` plus the per-tag interfaces, with non-deprecated IDL
  attributes reflected onto the sgml attribute accessors and a GI-to-class factory
  (`ElementFactory::create`, `elements/elementfactory.h:24`) mapping tag names to element
  classes - `HTMLElement` for no-interface tags, `HTMLUnknownElement` fallback.
  `HTMLElement` also exposes `classList`, `dataset`, and `style`
  (`elements/htmlelement.h:38-51`) and fires `click`, `focus`, and `blur` through
  `dispatchEvent` (`:53-72`).
- CSS integration is real: `CSSStyleDeclaration` (`css/cssstyledeclaration.h:20`)
  stores `model::css::Declaration` rows and syncs them through the element's
  `style` attribute (`:26-42`), and the module links `qor_css`
  (`CMakeLists.txt:45`).
- Selector matching is in `selectors/matcher.h`: `matches` accepts a
  `ComplexSelector` or `SelectorList` (`:21-22`), and `detail::collectMatches`
  walks the descendants of a root in document order, never including the root
  itself (`:26-29`). The header defers the accepted pseudo-class set to its doc
  (`:19`), which names the `:where`/`:matches`, `:has`, `:nth-*`, and
  state-backed named pseudo-classes
  (`docs/src/components/data/formats/html/selectors/matcher.md:5-8`).
- The DOM surface also carries collections (`HTMLCollection`, `NodeList`,
  `NamedNodeMap`, `DOMTokenList`, `DOMStringMap`, `StyleSheetList`), traversal
  (`TreeWalker`, `NodeIterator`), and ranges (`Range`, `Selection`).
- The test app is `QORTestHTML` (`test/components/formats/html/CMakeLists.txt:1`):
  12 TUs (`:5`) - `main.cpp` 30, `parse_tests.cpp` 161, `node_tests.cpp` 183,
  `element_tests.cpp` 220, `collection_tests.cpp` 263, `markup_tests.cpp` 235,
  `style_tests.cpp` 280, `traversal_tests.cpp` 263, `selector_tests.cpp` 200,
  `range_tests.cpp` 263, `event_tests.cpp` 211, `signal_tests.cpp` 165 - linking
  `qor_html qor_sgml qor_signals` (`:12-14`).
- The judge build is green: exit 0, `qor_html.dll` under
  `cmakebuild/src/components/data/formats/html/Debug/`.

## Failure modes

- Behavior and presentation methods are empty first-pass bodies (`purpose.md`): the
  structural DOM APIs are real, but a claim about an element's behavior beyond attribute
  reflection has no implementation to anchor to.
- Listener registrations die with the wrapper cache: slots connect with `qor::connect`
  and die with the `Document` identity cache that owns the wrappers
  (`events/purpose.md:8-10`), so an `EventListener` registration is only as long-lived
  as its `Document`.
- Selector matching is state-backed only: pseudo-classes that need focus, hover,
  validity, or media state parse but never match
  (`docs/src/components/data/formats/html/selectors/matcher.md:10`).

## See also

[[qor_sgml]] [[qor_module]] [[qor_error]] [[qor_signals]] [[qor_css]]
