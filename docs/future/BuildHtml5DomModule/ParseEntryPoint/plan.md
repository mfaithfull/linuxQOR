---
Type: Plan
Title: "Parse entry point"
Parent: "../plan.md"
Level: 1
Cursor: 5
Items:
  - Title: Sgml raw text elements
    Status: Refined
    Content: ./SgmlRawTextElements/plan.md
  - Title: Document::parse and serialize
    Status: Atomic
    Content:
  - Title: DOMParser class
    Status: Atomic
    Content:
  - Title: Umbrella header wiring
    Status: Atomic
    Content:
  - Title: Build gate qor_html
    Status: Atomic
    Content:
---

## Goal

The HTML5 parse entry point for `qor_html`: `Document::parse` and `DOMParser::parseFromString` over `parse_sgml(HTML_PROFILE)`, a DOM-side `serialize` emit path, and the qor_sgml raw-text engine change that makes HTML element bodies parse and round-trip; `qor_html` compiles with all of it in place.

## Context

Inherited from the parent plan (4 Dec 2026):

- Parent goal: a new `qor_html` component at `src/components/data/formats/html` providing the HTML5 DOM API over the qor_sgml document model; this plan is the parse entry point category, after ModuleSkeletonAndBuild and Core node model (both Refined) and before the HTML element family, Event signals, and QORTestHTML.
- Locked decisions: D94 (location, namespace `qor::data::html`, D86 pattern), D95 (DOM owns tree structure, data stays in sgml model structs, the emitter sees the sgml tree), D96 (DOMString is `std::u32string`), D97 (WebIDL attributes as member functions), D98 (core APIs real, behavior empty), D100 (first-pass scope), D101 (Doctype node kind - landed via CoreNodeModel's child plan), D102 (DOM misuse throws `qor::Serious`), D103 (parse failure throws `qor::Serious` carrying the sgml Diagnostic), D104 (qor_sgml special-cases HTML raw-text elements under `HTML_PROFILE`). Inherited: D69 (one substantial class per file pair), D78 (`cmakebuild` only), D84 (parse -> model -> emit), D86 (component pattern).
- Sibling state: ModuleSkeletonAndBuild (Refined - `html.h`/`html.cpp`, `CMakeLists.txt` linking `qor_module qor_error qor_sgml qor_signals`, `model/` `elements/` `events/` dirs exist); CoreNodeModel (Refined - `html/model/{node,element,attr,document,...}` with the identity cache, all classes exported, `Document` ctor takes `sgml::Document&&`, non-copyable/non-movable); later root items: HTML element family, Event signals on EventTarget, QORTestHTML test app, Deferred interface categories.

Evidence of the parse/emit surface being wrapped (read 4 Dec 2026):

- `sgml/sgml.h:34-38`: `std::optional<Document> parse_sgml(const std::u32string& input, const ConcreteSyntax& config = SGMLREF, bool validate = false, Diagnostic* diagnostic = nullptr)`; `sgml.h:40-67`: `emit(const Document&, const ConcreteSyntax&, const EmitOptions&, Diagnostic*) -> std::optional<std::string>` (UTF-8 bytes; refuses `Minimize::OmitTag` without the feature/DTD - the DOM path uses the default `Minimize::None`).
- `HTML_PROFILE` (`config/profiles.h:184-192`): `SGMLREF` + `OmitTag` + `ShortTag` on, `DataTag`/`Rank` off; the parse entry point supplies no DTD.
- `Diagnostic { std::string Message; std::size_t Offset; }` (`structure/builder.h:26-30`); qor_sgml never throws, returns `nullopt` and fills the Diagnostic.
- `html::Document` (CoreNodeModel plan) owns its `sgml::Document` by value, is non-copyable and non-movable (the identity cache holds interior pointers) - so the parse entries must return `std::unique_ptr<Document>`, not by value.
- Raw-text gap (why D104 exists): the builder's declared-content path (`structure/builder.h:448-457`) fires only when the innermost element's DTD `ElementDecl` is `CData`/`RcData`, and the decl comes from `d_dtd->FindElement` (`builder.h:210`) - null without a DTD. So under `HTML_PROFILE` a `<script>` body containing `<` or `&` misparses, and the emitter (`emit/emitter.h:94-107`) escapes it. The emitter's unescaped branch and `Scanner::ReadDeclaredContent` (`scanner.h:456-494`) are the hooks the D104 change reuses.
- `sgml/text/utf8.h`: `DecodeUtf8`/`Utf8FromU32` for crossing the u32string/UTF-8 boundary.
- Error precedent: `src/components/protocols/yaml` throws `qor::Serious` (`src/qor/flyers/error/error.h`); D102 sets the same convention for the DOM.

## Decisions

Choices this plan locks (D103/D104 user-confirmed 4 Dec 2026, in `docs/agent/DECISIONS.md`):

- **Parse entries return `std::unique_ptr<Document>`**: `static std::unique_ptr<Document> Document::parse(const std::u32string&)` calls `sgml::parse_sgml(input, HTML_PROFILE, false, &diag)` and constructs the wrapper from the moved `sgml::Document`; `nullopt` throws `qor::Serious` carrying `diag.Message` and `diag.Offset` (D103).
- **`Document::serialize(const sgml::EmitOptions& = {}) -> std::u32string`**: calls `sgml::emit(owned, HTML_PROFILE, options)` and `DecodeUtf8`s the result; `nullopt` throws `qor::Serious`. Markup stays `std::u32string` at the DOM surface (D96); UTF-8 lives only inside sgml. Default `EmitOptions` (`Minimize::None`, `PreferRawSpans = true`) is the round-trip shape.
- **`DOMParser`** at `html/model/domparser.h` + `.cpp` (D69): `std::unique_ptr<Document> parseFromString(const std::u32string& source, const std::u32string& mimeType)`; throws `qor::Serious` unless `mimeType == U"text/html"`; delegates to `Document::parse`. The W3C shape is kept even though only one type is supported (first pass).
- **Umbrella wiring now**: `html/html.h` includes the `model/` headers plus `model/domparser.h`, making it the single consumer include (the skeleton deferred this to this item).
- **Gate is build-only** (user, 4 Dec 2026): the round-trip gate's fixtures run in the QORTestHTML root item, matching the CoreNodeModel precedent; this plan's gate is the `qor_html` build.

## Sgml raw text elements

Prerequisite engine change (D104): `ConcreteSyntax` gains an `HtmlRawText` flag set by `HTML_PROFILE`; a built-in `ElementDecl` table (script/style `#RCDATA`, title/textarea `#CDATA`) backs the builder's and emitter's decl lookup when no DTD declares the GI; `ReadDeclaredContent` gains a case-insensitive end-tag mode for HTML's mixed-case tags; QORTestSGML fixtures cover capture + round-trip. Child plan: `./SgmlRawTextElements/plan.md`.

## Document::parse and serialize

Edit `html/model/document.h` + `document.cpp`: add the static `parse` and `serialize` per Decisions; include `src/components/data/formats/sgml/sgml.h`; the throw builds a `qor::Serious` flyer from the `Diagnostic` (message + offset as text). No change to the identity cache or the existing ctor.

## DOMParser class

Create `html/model/domparser.h` + `domparser.cpp`: `class QOR_HTML DOMParser` with `parseFromString` per Decisions; license header and `// doc: docs/src/components/data/formats/html/model/domparser.md` mirror line.

## Umbrella header wiring

Edit `html/html.h`: include the `model/` class headers plus `model/domparser.h` above the namespace block; keep the guard and namespace shape from the skeleton.

## Build gate qor_html

Gate run (D78): `cmake -S . -B cmakebuild` then `cmake --build cmakebuild --target qor_html --config Debug` (no CMakeLists change in this plan or its child - the engine change is header-only). Stop condition: exit 0 and `cmakebuild/src/components/data/formats/html/Debug/qor_html.dll` exists with `parse`, `serialize`, and `DOMParser` compiled in. Round-trip fixtures land in the QORTestHTML root item.
