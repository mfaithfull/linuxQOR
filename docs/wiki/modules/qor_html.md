---
Type: WikiPage
PageType: module
Title: "qor_html"
Target: qor_html
Status: current
LastVerified: 2026-12-04
Claims: 10
Summary: "The HTML5 DOM over the qor_sgml engine: a wrapper layer (Node/Element/Document over the sgml model structs) plus an HTMLElement family and a GI-to-class factory, HTML_PROFILE as its concrete syntax and signal-member events; structural APIs real, behavior methods first-pass."
Anchors:
  - { kind: in-tree, path: src/components/data/formats/html/CMakeLists.txt, symbol: qor_html, verified: 2026-12-04 }
  - { kind: in-tree, path: src/components/data/formats/html/CMakeLists.txt, anchor: commit:b0c42d6c535de38d9150200cfb1d39d70cb05954, verified: 2026-12-04 }
  - { kind: in-tree, path: src/components/data/formats/html/model/document.h, symbol: Document, verified: 2026-12-04 }
  - { kind: in-tree, path: src/components/data/formats/html/model/node.h, symbol: Node, verified: 2026-12-04 }
  - { kind: in-tree, path: src/components/data/formats/html/model/domparser.h, symbol: DOMParser, verified: 2026-12-04 }
  - { kind: in-tree, path: src/components/data/formats/html/elements/elementfactory.h, symbol: ElementFactory, verified: 2026-12-04 }
  - { kind: in-tree, path: src/components/data/formats/html/events/eventtarget.h, symbol: EventTarget, verified: 2026-12-04 }
  - { kind: in-tree, path: test/components/formats/html/CMakeLists.txt, symbol: QORTestHTML, verified: 2026-12-04 }
Sources:
  - hook-b0c42d6c53-qor_html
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

- The library declaration is a 31-line `CMakeLists.txt`: `set(target qor_html)` (`:1`),
  `add_library(${target} SHARED ...)` (`:3-21`) over 18 TUs - `html.cpp`, 12
  `elements/*.cpp` and 5 `model/*.cpp` - stamping `QOR_HTML` and the `qor_pp_ver_*`
  macros PRIVATE (`:26-29`) and linking `qor_module qor_error qor_sgml qor_signals` (`:31`).
- The folder is 56 files across three subfolders (`elements`, `events`, `model`): 18 `.cpp`
  (1,537 lines), 33 `.h` (1,649 lines), `CMakeLists.txt` and four `purpose.md`.
- `html.h` is a pure umbrella: it includes the 19 element headers and 10 model headers and
  opens an empty `qor::data::html` namespace (`:40-42`); the dll's only module TU,
  `html.cpp`, registers the module (`ThisModule`, `:13-16`) and carries no code.
- The DOM is a wrapper layer over the sgml model: `model/` carries `Node`, `Element`,
  `Attr`, `Text`, `Comment`, `DocumentFragment`, `DocumentType`, `ProcessingInstruction`
  and `Document` (`model/purpose.md`), each wrapping a `qor::data::sgml` struct with parent
  links and one-wrapper-per-node identity held on the DOM side.
- The parse entry point is `DOMParser::parseFromString(source, mimeType)`
  (`model/domparser.h:20`) returning a `unique_ptr<Document>` - the only
  `qor_pp_module_interface(QOR_HTML)` parse surface.
- `events/`: `EventTarget` (`events/eventtarget.h:14`) is a `qor::SignalBase` and the root
  of the DOM hierarchy - `Node` derives from it, so `Document`, `Attr` and every element
  inherit the signal machinery; each DOM event is a named zero-argument signal member
  (`click`/`focus`/`blur` on `HTMLElement`, `input`/`change` on controls, `load` on
  loadable elements), fired by calling the member.
- `elements/`: `HTMLElement : Element` plus the per-tag interfaces, with non-deprecated IDL
  attributes reflected onto the sgml attribute accessors and a GI-to-class factory
  (`ElementFactory::create`, `elements/elementfactory.h:24`) mapping tag names to element
  classes - `HTMLElement` for no-interface tags, `HTMLUnknownElement` fallback.
- HTML is one fixed profile of the sgml engine, not a second parser: the module links
  `qor_sgml` (`:31`) and the DOM keeps contained data in the sgml model structs so the SGML
  emitter round-trips the DOM (`purpose.md`).
- The test app is `QORTestHTML` (`test/components/formats/html/CMakeLists.txt:1`): 5 TUs
  (`:5`) - `main.cpp` 30, `parse_tests` 161, `node_tests` 181, `element_tests` 219,
  `signal_tests` 165 - linking `qor_html qor_sgml qor_signals` (`:14`) and configured at
  `test/components/formats/CMakeLists.txt:3`.
- The judge build is green: exit 0, `qor_html.dll` stamped 2026-12-04 under
  `cmakebuild/src/components/data/formats/html/Debug/`.

## Failure modes

- Behavior and presentation methods are empty first-pass bodies (`purpose.md`): the
  structural DOM APIs are real, but a claim about an element's behavior beyond attribute
  reflection has no implementation to anchor to.
- The `Event` class hierarchy, `addEventListener`/`removeEventListener` and capture/bubble
  dispatch are deferred (`events/purpose.md`): signal members fire, but there is no `Event`
  object or listener registration to anchor a dispatch claim to.

## See also

[[qor_sgml]] [[qor_module]] [[qor_error]] [[qor_signals]]
