---
Type: Plan
Title: "Tables, media, and embeds"
Parent: "../plan.md"
Level: 2
Cursor: 7
Items:
  - Title: HTMLTableElement
    Status: Atomic
    Content:
  - Title: Table parts shared header
    Status: Atomic
    Content:
  - Title: HTMLMediaElement base
    Status: Atomic
    Content:
  - Title: Media elements shared header
    Status: Atomic
    Content:
  - Title: HTMLImageElement
    Status: Atomic
    Content:
  - Title: Embedded and interactive shared header
    Status: Atomic
    Content:
  - Title: Build gate qor_html
    Status: Atomic
    Content:
---

## Goal

The table, media, embedded, and interactive classes of the HTML family: `HTMLTableElement`, `HTMLMediaElement` (base), `HTMLImageElement` as own file pairs, plus the shared `tableParts.h`, `mediaElements.h`, and `embeds.h` headers, all registered in the GI factory.

## Context

Inherited from the HTML element family plan (4 Dec 2026):

- Family goal: `HTMLElement` base + GI-to-class factory + ~66 `HTML*Element` classes (D105) in `html/elements/`, non-deprecated IDL attributes reflected as member functions over sgml content attributes (D97/D95/D107), behavior empty (D98). Sibling family items: HTMLElement base, Element factory + `reflect.h`, Structure/text/head (Refined), Form controls (Refined); Build gate.
- Locked decisions: D94-D100, D102 (parent), D105, D106, D107, D108; family plan-locals: `reflect.h` helpers, factory table, mismatch table (`rowSpan`->`rowspan`, `colSpan`->`colspan`, `crossOrigin`->`crossorigin`, `srcdoc`, `noValidate`...), `qor_pp_module_interface(QOR_HTML)`, license + `// doc:` mirror lines.
- CoreNodeModel state: `Element` navigation (`childNodes()` snapshots) and the identity cache make DOM-side structural lookups (a table's caption child, a row's section index) cheap and wrapper-stable.

## Decisions

Choices this plan locks:

- Structural lookups that return existing wrapper types are real, not empty: `table.caption()` returns the first `caption` child element wrapper (or nullptr); `row.rowIndex`/`sectionRowIndex` and `cell.cellIndex` compute indices by walking the parent chain's sgml `Children` (DOM-side, CoreNodeModel navigation). Collection returns (`rows`, `cells`, `tBodies`, `areas`) stay absent (D100).
- `table.createTBody()`/`deleteRow()` and `row.deleteCell()` are empty bodies (D98).
- `HTMLMediaElement` is an abstract-ish base class (protected ctor) shared by audio/video: `src`, `preload` (enum, default metadata), `currentTime`/`volume` (double, defaults 0/1), `muted` (bool), `paused` -> true constant (no playback); `play()`/`pause()`/`load()` empty. `crossOrigin`, `playbackRate`, buffered/time ranges absent first pass (types deferred).
- `track.kind` enum default `subtitles`; `area.shape` enum default `rect`; `img.loading` enum default `auto`; `img.sizes`/`srcset` plain string reflectors.
- `template.content` absent (DocumentFragment-backed, D100); `dialog.returnValue` is a plain string reflector, `showModal()`/`close()` empty; `slot.assignedNodes()` absent; `iframe` reflects `src`, `srcdoc`, `name`, `width`, `height`, `sandbox`, `allow`, `allowFullscreen` (bool) - `contentWindow`/`contentDocument` absent.

## HTMLTableElement

Create `html/elements/table.h` + `table.cpp`: `HTMLTableElement : HTMLElement` - `caption()` per Decisions; `createTBody()`/`deleteRow()` empty; register `table` in the factory.

## Table parts shared header

Create `html/elements/tableParts.h`: `HTMLTableCaptionElement` (empty), `HTMLTableColElement` (span int), `HTMLTableSectionElement` (empty), `HTMLTableRowElement` (`rowIndex`/`sectionRowIndex` computed per Decisions), `HTMLTableCellElement` (`colSpan`/`rowSpan` ints default 1, `headers`, `scope`, `abbr`, `cellIndex` computed); register caption, col, colgroup, thead, tbody, tfoot, tr, td, th in the factory.

## HTMLMediaElement base

Create `html/elements/media.h` + `media.cpp`: `HTMLMediaElement : HTMLElement` per Decisions (reflectors + empty playback methods, protected ctor); not registered in the factory (abstract base).

## Media elements shared header

Create `html/elements/mediaElements.h`: `HTMLAudioElement : HTMLMediaElement` (empty), `HTMLVideoElement : HTMLMediaElement` (width/height ints, poster), `HTMLSourceElement` (src, type, media, sizes, srcset), `HTMLTrackElement` (src, kind enum, srclang, label, default bool); register audio, video, source, track in the factory.

## HTMLImageElement

Create `html/elements/img.h` + `img.cpp`: `HTMLImageElement : HTMLElement` - `src`, `alt`, `srcset`, `sizes`, `crossOrigin`, `loading` (enum default auto), `name`, `referrerPolicy`, `decoding` (enum), `width`/`height` (int); register `img` in the factory.

## Embedded and interactive shared header

Create `html/elements/embeds.h`: `HTMLEmbedElement` (src, type, width, height), `HTMLObjectElement` (data, type, width, height, name, usemap), `HTMLIFrameElement` per Decisions, `HTMLMapElement` (name), `HTMLAreaElement` (href, alt, coords, shape enum default rect, target, rel), `HTMLDetailsElement` (open bool), `HTMLDialogElement` (open bool, returnValue, showModal/close empty), `HTMLSlotElement` (name), `HTMLTemplateElement` (empty), `HTMLMarqueeElement` (empty); register embed, object, iframe, map, area, details, dialog, slot, template, marquee in the factory.

## Build gate qor_html

Gate run (D78): `cmake -S . -B cmakebuild` then `cmake --build cmakebuild --target qor_html --config Debug` (add `table.cpp`, `media.cpp`, `img.cpp` to the target's source list). Stop condition: exit 0 and `qor_html.dll` rebuilt with the whole element family; the factory table then covers every GI in the D105 enumeration.
