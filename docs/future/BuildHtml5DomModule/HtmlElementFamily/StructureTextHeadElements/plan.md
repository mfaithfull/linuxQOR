---
Type: Plan
Title: "Structure, text, and head elements"
Parent: "../plan.md"
Level: 2
Cursor: 0
Items:
  - Title: Structural reflectors header
    Status: Atomic
    Content:
  - Title: Lists reflectors header
    Status: Atomic
    Content:
  - Title: Inline text reflectors header
    Status: Atomic
    Content:
  - Title: Head reflectors header
    Status: Atomic
    Content:
  - Title: HTMLAnchorElement
    Status: Atomic
    Content:
  - Title: HTMLScriptElement
    Status: Atomic
    Content:
  - Title: Build gate qor_html
    Status: Atomic
    Content:
---

## Goal

The document-structure, text-level, and head element classes of the HTML family: twelve structural reflectors, six list reflectors, two inline reflectors, five head reflectors, plus `HTMLAnchorElement` and `HTMLScriptElement`, all registered in the GI factory.

## Context

Inherited from the HTML element family plan (4 Dec 2026):

- Family goal: `HTMLElement` base + GI-to-class factory + ~66 `HTML*Element` classes (D105) in `html/elements/`, non-deprecated IDL attributes reflected as member functions over sgml content attributes (D97/D95/D107), behavior empty (D98). Sibling family items: HTMLElement base class and Element factory (Atomic, before this plan); Form controls; Tables, media, and embeds; Build gate.
- Locked decisions: D94-D100, D102 (parent), D105 (MDN enumeration), D106 (shared header per category), D107 (non-deprecated only), D108 (internal text helper); family plan-locals: `reflect.h` helpers (`reflectString`/`reflectBool`/`reflectInt`/`reflectDouble`/`reflectEnum`, `textOf`/`setText`), factory table with `HTMLElement` for no-interface tags and `HTMLUnknownElement` fallback, IDL-name/content-attribute mismatch table, `qor_pp_module_interface(QOR_HTML)` on every class, license header + `// doc:` mirror line per file.
- CoreNodeModel state (Refined): `Element` attribute accessors case-insensitive ASCII; identity cache creates element wrappers through the factory; `HTMLElement` base exists with `id`/`className`/`title`/`lang`/`dir`/`accessKey`/`hidden`/... reflected.

## Decisions

Choices this plan locks:

- `HTMLTitleElement.text` and `HTMLAnchorElement.text` use the D108 `textOf`/`setText` helper; `HTMLStyleElement` reflects `media` and `disabled` only (its raw-text body is handled engine-side by D104, no DOM member needed first pass).
- Anchor URL-part getters (`hash`, `host`, `hostname`, `href`'s resolution, `origin`, `pathname`, `port`, `protocol`, `search`, `username`, `password`) are empty-body first pass (D98) - `href` itself is a plain `reflectString`; no URL parser is introduced.
- `HTMLHtmlElement` reflects `manifest`; `HTMLBodyElement`, `HTMLDivElement`, `HTMLSpanElement`, `HTMLParagraphElement`, `HTMLHeadingElement`, `HTMLBRElement`, `HTMLHRElement`, `HTMLPreElement` have no non-deprecated attributes (D107) - empty subclasses. `HTMLQuoteElement` reflects `cite`; `HTMLModElement` reflects `cite` + `datetime` (member `dateTime`).
- `HTMLOListElement` reflects `reversed` (bool) + `start` (int, default per spec); `HTMLLIElement` reflects `value` (int); `HTMLMenuElement` reflects `label`; `HTMLDListElement`, `HTMLUListElement`, `HTMLDirectoryElement` empty.
- `HTMLBaseElement` reflects `href` + `target`; `HTMLMetaElement` reflects `name`, `content`, `httpEquiv`; `HTMLLinkElement` reflects `href`, `rel`, `media`, `hreflang`, `type`, `integrity`, `crossOrigin` (`relList`/`sizes` deferred, D100).
- `HTMLScriptElement` reflects `src`, `type`, `defer` (bool), `async` (bool) and `text` (D108 helper); `charset` is deprecated (D107).

## Structural reflectors header

Create `html/elements/structural.h`: `HTMLHtmlElement` (manifest), `HTMLHeadElement`, `HTMLBodyElement`, `HTMLDivElement`, `HTMLSpanElement`, `HTMLParagraphElement`, `HTMLHeadingElement`, `HTMLBRElement`, `HTMLHRElement`, `HTMLPreElement`, `HTMLQuoteElement` (cite), `HTMLModElement` (cite, dateTime) - each `: HTMLElement`, trivial per D106; register the twelve GIs (html, head, body, div, span, p, h1-h6, br, hr, pre, blockquote, q, ins, del) in the factory table.

## Lists reflectors header

Create `html/elements/lists.h`: `HTMLDListElement`, `HTMLUListElement`, `HTMLOListElement` (reversed, start), `HTMLLIElement` (value), `HTMLMenuElement` (label), `HTMLDirectoryElement`; register dl, ul, ol, li, menu, dir in the factory.

## Inline text reflectors header

Create `html/elements/inline.h`: `HTMLDataElement` (value), `HTMLTimeElement` (dateTime); register data, time in the factory.

## Head reflectors header

Create `html/elements/head.h`: `HTMLBaseElement` (href, target), `HTMLMetaElement` (name, content, httpEquiv), `HTMLLinkElement` (href, rel, media, hreflang, type, integrity, crossOrigin), `HTMLTitleElement` (text via D108 helper), `HTMLStyleElement` (media, disabled); register base, meta, link, title, style in the factory.

## HTMLAnchorElement

Create `html/elements/anchor.h` + `anchor.cpp`: `HTMLAnchorElement : HTMLElement` - `href`, `target`, `download`, `rel`, `hreflang`, `type`, `referrerPolicy` as reflectors; `text` via the D108 helper; URL-part getters empty first-pass bodies per Decisions; register `a` in the factory.

## HTMLScriptElement

Create `html/elements/script.h` + `script.cpp`: `HTMLScriptElement : HTMLElement` - `src`, `type`, `defer`, `async` reflectors, `text` via the D108 helper; register `script` in the factory.

## Build gate qor_html

Gate run (D78): `cmake -S . -B cmakebuild` then `cmake --build cmakebuild --target qor_html --config Debug` (add `anchor.cpp` and `script.cpp` to the target's source list in `html/CMakeLists.txt`). Stop condition: exit 0 and `qor_html.dll` rebuilt with these classes and their factory entries.
