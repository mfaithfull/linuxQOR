---
Type: Plan
Title: "HTML element family"
Parent: "../plan.md"
Level: 1
Cursor: 0
Items:
  - Title: HTMLElement base class
    Status: Atomic
    Content:
  - Title: Element factory and GI registry
    Status: Atomic
    Content:
  - Title: Structure, text, and head elements
    Status: Refined
    Content: ./StructureTextHeadElements/plan.md
  - Title: Form controls
    Status: Refined
    Content: ./FormControls/plan.md
  - Title: Tables, media, and embeds
    Status: Refined
    Content: ./TablesMediaEmbeds/plan.md
  - Title: Build gate qor_html
    Status: Atomic
    Content:
---

## Goal

The full HTML5 element family in `html/elements/`: `HTMLElement` as the base of ~66 `HTML*Element` classes (D105 enumeration), a GI-to-class factory wired into the Document wrapper creation, each class reflecting its non-deprecated IDL attributes (D107) as member functions over sgml content attributes (D97/D95), behavior methods empty (D98).

## Context

Inherited from the parent plan (4 Dec 2026):

- Parent goal: a new `qor_html` component at `src/components/data/formats/html` providing the HTML5 DOM API over the qor_sgml document model; this plan is the HTML element family root item, after ModuleSkeletonAndBuild, Core node model, and Parse entry point (all Refined) and before Event signals and QORTestHTML.
- Locked decisions: D94 (location, namespace `qor::data::html`, D86 pattern), D95 (DOM owns tree structure; all contained data - GI, attributes, text, children - in the sgml model structs), D96 (DOMString is `std::u32string`), D97 (WebIDL attributes as member functions), D98 (core structural APIs real, behavior empty), D100 (first-pass scope; `classList`/`dataset`/`style` and all collections absent), D102 (DOM misuse throws `qor::Serious`), D104 (raw-text elements parse/emit raw under `HTML_PROFILE`). New for this family: D105 (MDN current enumeration), D106 (shared header per category for trivial reflectors), D107 (non-deprecated attributes only), D108 (internal text helper, no public textContent/innerHTML). Inherited: D69 (one substantial class per file pair), D78 (`cmakebuild` only), D84 (parse -> model -> emit), D86 (component pattern).
- Sibling state: ModuleSkeletonAndBuild (Refined - `html/elements/` dir with purpose.md stub exists); CoreNodeModel (Refined - `html/model/{node,element,attr,document,...}`, identity cache in `Document` keyed by `const sgml::Element*`, wrappers created lazily from any navigation or query, `createElement`, attribute accessors case-insensitive ASCII, `getAttribute` -> `std::optional<std::u32string>`); ParseEntryPoint (Refined - `Document::parse`/`serialize`/`DOMParser`, umbrella `html.h` includes the `model/` headers); later root items: Event signals on EventTarget, QORTestHTML test app, Deferred interface categories.

Evidence the family stands on (read 4 Dec 2026):

- Wrapper creation is the hook: CoreNodeModel's `Document` identity cache creates an `Element` wrapper lazily from navigation, `documentElement()`, and `createElement` - the factory must be consulted at that single point so every element wrapper is the right subclass.
- GI keeps source case (`HTML_PROFILE` has `NameCaseGeneral = false`, CoreNodeModel evidence) - GI-to-class matching must be case-insensitive ASCII, like the attribute accessors.
- `Element` (CoreNodeModel) already provides `getAttribute`/`setAttribute`/`removeAttribute`/`hasAttribute` case-insensitively over the flat `Attributes` vector - every reflected IDL attribute is a thin call through these.
- Enumeration source: MDN HTML DOM API "HTML element interfaces" list (D105) - ~66 interfaces incl. `HTMLElement` and `HTMLUnknownElement`; tags with no dedicated interface (section, article, nav, em, strong, small, code, ...) wrap as plain `HTMLElement`.
- Attribute-name vs IDL-name mismatches to handle once in the reflection helpers: `className`->`class`, `htmlFor`->`for`, `httpEquiv`->`http-equiv`, `acceptCharset`->`accept-charset`, `dateTime`->`datetime`, `crossOrigin`->`crossorigin`, `noValidate`->`novalidate`, `rowSpan`/`colSpan`->`rowspan`/`colspan`.

## Decisions

Choices this plan locks (D105-D108 user-confirmed 4 Dec 2026, in `docs/agent/DECISIONS.md`):

- **Enumeration** (D105): the MDN current HTML element interface list; obsolete basefont/font/frame/frameset excluded; marquee included as a trivial reflector. `HTMLDocument` is not implemented - `html::Document` is the document object.
- **File layout** (D106): substantial classes get `html/elements/<name>.h` + `.cpp`; trivial category reflectors share one header (`structural.h`, `lists.h`, `inline.h`, `head.h`, `controls.h`, `tableParts.h`, `mediaElements.h`, `embeds.h`). Every file carries the license header and `// doc: docs/src/components/data/formats/html/elements/<name>.md` mirror line; all classes carry `qor_pp_module_interface(QOR_HTML)`.
- **Reflection helpers** (plan-local): `html/elements/reflect.h` - internal (unexported) helpers/macros backing the accessors: `reflectString` (get -> `std::optional<std::u32string>` passthrough, set), `reflectBool` (presence semantics: getter true iff attribute present, setter adds `""`/removes), `reflectInt` (parse, spec default when absent/unparseable), `reflectDouble`, `reflectEnum` (lowercase stored value; spec default when absent/not-in-enum). IDL member names per WebIDL (D97); content-attribute names lowercase per the mismatch table in Context.
- **Factory** (plan-local): `html/elements/elementfactory.h` + `.cpp` - a static table mapping every known HTML GI (lowercased) to a creator; `Document`'s element-wrapper creation (the identity cache's single point) and `createElement` consult it; known tags without a dedicated interface map to `HTMLElement`; unknown GIs map to `HTMLUnknownElement`. Matching is case-insensitive ASCII.
- **Text access** (D108): an internal `textOf`/`setText` helper (in `reflect.h`) over the element's child `Text` nodes backs `option.text`, `anchor.text`, `script.text`, `textarea.value`, `output.value/defaultValue`, `title.text`.
- **HTMLElement members**: reflect `id`, `className`, `title`, `lang`, `dir`, `accessKey` (->`accesskey`), `hidden`, `draggable`, `spellcheck`, `translate`, `contentEditable` (->`contenteditable`); `click()`, `focus()`, `blur()` empty bodies (D98); `offset*`, `innerText`/`innerHTML`, `dataset`, `classList`, `style`, `on*` handlers absent (D100/D99/D108).
- **Collection-backed and lookup-backed members absent**: `form.elements`, `select.options`, `table.rows`, `input.files`, `input.validity`, `map.areas`, `template.content`, `*.form` pointers, `iframe.contentWindow` etc. are not declared at all (their types are deferred, D100); behavior methods (`form.submit()`, `dialog.showModal()`, `media.play()`, anchor URL-part getters) get empty first-pass bodies (D98).

## HTMLElement base class

Create `html/elements/htmlelement.h` + `htmlelement.cpp`: `class QOR_HTML HTMLElement : public model::Element` in `qor::data::html` - the reflection-helper-driven members per Decisions, empty `click`/`focus`/`blur`, protected ctor taking the same storage handle as `Element`. Also `htmlUnknownElement` (empty, `: HTMLElement`) in the same header (trivial, D106).

## Element factory and GI registry

Create `html/elements/elementfactory.h` + `elementfactory.cpp` (the GI->creator table, `createElementFor(const sgml::Element&)`-style entry) and `html/elements/reflect.h` (the internal reflection helpers + text helper per Decisions); edit `html/model/document.cpp` so the identity cache's element-wrapper creation and `Document::createElement` route through the factory (case-insensitive ASCII GI lookup, `HTMLUnknownElement` fallback). The factory include lives in the `.cpp`, not the header.

## Structure, text, and head elements

`structural.h` (html, head, body, div, span, p, heading, br, hr, pre, quote, mod), `lists.h` (dl, ul, ol, li, menu, dir), `inline.h` (data, time), `head.h` (base, meta, link, title, style), `anchor.h/.cpp`, `script.h/.cpp`. Child plan: `./StructureTextHeadElements/plan.md`.

## Form controls

`form.h/.cpp`, `input.h/.cpp`, `select.h/.cpp`, `option.h/.cpp`, `textarea.h/.cpp`, `controls.h` (button, optgroup, label, legend, fieldset, output, datalist, meter, progress). Child plan: `./FormControls/plan.md`.

## Tables, media, and embeds

`table.h/.cpp`, `tableParts.h` (caption, col/colgroup, section, row, cell), `media.h/.cpp` (HTMLMediaElement base), `mediaElements.h` (audio, video, source, track), `img.h/.cpp`, `embeds.h` (embed, object, iframe, map, area, details, dialog, slot, template, marquee). Child plan: `./TablesMediaEmbeds/plan.md`.

## Build gate qor_html

Gate run (D78): `cmake -S . -B cmakebuild` then `cmake --build cmakebuild --target qor_html --config Debug`. Stop condition: exit 0 and `cmakebuild/src/components/data/formats/html/Debug/qor_html.dll` exists with the whole element family compiled in. No CMakeLists change (header + source globbing per the skeleton's sgml-mirrored CMake - if the skeleton's CMakeLists lists sources explicitly, each new `.cpp` is added there as part of the item that creates it). Fixture tests land in the QORTestHTML root item.
