---
Type: Plan
Title: "Event signals on EventTarget"
Parent: "../plan.md"
Level: 1
Cursor: 5
Items:
  - Title: EventTarget base class
    Status: Atomic
    Content:
  - Title: HTMLElement event signals
    Status: Atomic
    Content:
  - Title: Form control signals
    Status: Atomic
    Content:
  - Title: Loadable element signals
    Status: Atomic
    Content:
  - Title: Build gate qor_html
    Status: Atomic
    Content:
---

## Goal

`EventTarget` as the `qor::SignalBase` root of the DOM class hierarchy, carrying the minimal per-class named zero-argument event signals (`click`/`focus`/`blur` on `HTMLElement`, `input`/`change` on form controls, `load` on loadable elements), fired by calling the named member (D99/D109-D111).

## Context

Inherited from the parent plan (4 Dec 2026):

- Parent goal: a new `qor_html` component at `src/components/data/formats/html` providing the HTML5 DOM API over the qor_sgml document model; this plan is the Event signals root item, after ModuleSkeletonAndBuild, Core node model, Parse entry point, and HTML element family (all Refined) and before QORTestHTML.
- Locked decisions: D94 (location, namespace `qor::data::html`, D86 pattern), D95 (DOM owns tree structure; data in sgml structs), D96 (`std::u32string`), D97 (WebIDL attributes as member functions), D98 (behavior methods empty first-pass bodies), D99 (events as named `qor_signals` members on EventTarget; Event hierarchy/addEventListener/capture-bubble deferred), D100 (first-pass scope), D102 (DOM misuse throws `qor::Serious`), D105-D108 (element family enumeration and file layout). New for this plan: D109 (zero-arg signals, slot uses `SlotBase::sender()`), D110 (minimal per-class signal set), D111 (click/focus/blur become fire points). Inherited: D69 (one substantial class per file pair), D78 (`cmakebuild` only), D84 (parse -> model -> emit), D86 (component pattern).
- Sibling state: ModuleSkeletonAndBuild (Refined - `html/events/` dir with a `purpose.md` stub exists; `CMakeLists.txt` already links `qor_signals`); CoreNodeModel (Refined - `html/model/node.h` `Node` with virtual members, identity cache in `Document` owning wrappers as `unique_ptr`s, `Document` non-copyable/non-movable); ParseEntryPoint (Refined - `Document::parse`/`serialize`/`DOMParser`, umbrella `html.h` includes the `model/` headers); HtmlElementFamily (Refined - `htmlelement.h/.cpp` with empty `click`/`focus`/`blur`; `input.h/.cpp`, `select.h/.cpp`, `textarea.h/.cpp`, `option.h/.cpp`, `img.h/.cpp`, `media.h/.cpp` (`HTMLMediaElement` base of audio/video), `script.h/.cpp` have file pairs; `button` is in header-only `controls.h`, `link`/`style` in `head.h`, `iframe`/`object`/`embed` in `embeds.h`); later root item QORTestHTML owns signal-firing fixture tests.

Evidence of the signal mechanism (read 4 Dec 2026):

- A qor_signals signal is a `void` member function of a `SignalBase`-derived class: declared `qor_pp_signal_func Name(args);` (`= void qor_pp_noinline Name(args);`, `src/framework/event/signals/signal.h:51`), defined out-of-line as `qor_pp_signal_func Cls::Name(args) { qor_pp_signal(Name, args); }` (`src/framework/data/resources/resource.cpp:89-92`); calling the member fires it (`resource.cpp:54`).
- Connect: `qor::connect(sender, &Cls::signal, receiver, &Receiver::slot [, ConnectionKind = AutoConnection [, uniqueConnection = false]])` (`signalbase.h:64-71`); the receiver must derive from `SlotBase`; a lambda slot is also accepted (`do_signal.h:246`). Disconnect: `qor::connect`'s mirror `qor::disconnect` (`do_signal.h:346`).
- `SlotBase::sender()` is public (`slotbase.h:50`) and returns the firing `SignalBase*` during slot execution (thread-local current sender, `do_signal.h:46-47`) - the zero-arg payload substitute for the target pointer (D109).
- `activate()` is a header template (`do_signal.h:32`), so a signal body may be inline in a class header; the zero-argument case passes the arg static_assert trivially.
- `SignalBase`'s beingDestroyed bookkeeping (`signalbase.cpp`) makes connections to a destroyed sender safe; wrapper lifetime is the `Document` identity cache's, so connections die with the document.
- `SignalBase`/`SlotBase` carry their own `QOR_SIGNALS` export token; `qor_html` already links `qor_signals` (skeleton decision), so no CMake change is needed here.

## Decisions

Choices this plan locks (user-confirmed 4 Dec 2026, in `docs/agent/DECISIONS.md`):

- **Hierarchy root** (settles the parent's open question): `class qor_pp_module_interface(QOR_HTML) EventTarget : public qor::SignalBase` in `html/events/eventtarget.h` - header-only, public virtual dtor `= default`, no members of its own; `Node` is re-parented to `: public EventTarget` in `html/model/node.h`, so `Document`, `Attr`, and every element inherit the signal machinery transitively (DOM spec shape). `eventtarget.h` includes `src/framework/event/signals/signal.h`.
- **Zero-arg signals** (D109): each event is `void <name>();` named exactly after the DOM event (lowercase); no payload type is declared or exported.
- **Per-class placement** (D110): the signal set is exactly D110's - `HTMLElement` `click`/`focus`/`blur`; `HTMLInputElement`/`HTMLSelectElement`/`HTMLTextAreaElement`/`HTMLOptionElement`/`HTMLButtonElement` `input`/`change`; `HTMLImageElement`/`HTMLMediaElement` (base, covers audio/video)/`HTMLIFrameElement`/`HTMLObjectElement`/`HTMLEmbedElement`/`HTMLLinkElement`/`HTMLStyleElement`/`HTMLScriptElement` `load`. Nothing on `Document` or the character-data leaves.
- **Firing** (D111): `HTMLElement::click()`/`focus()`/`blur()` empty bodies are replaced by signal bodies (`qor_pp_signal(click);` etc.); every other event fires by calling its named member (`el->input()`). Where a DOM behavior method shares the event name (`HTMLMediaElement::load()`), the signal member stands in for the empty behavior body.
- **Body style**: classes with a `.cpp` get the out-of-line `qor_pp_signal_func` definition mirroring `resource.cpp:89`; header-only reflector classes (`button` in `controls.h`, `link`/`style` in `head.h`, `iframe`/`object`/`embed` in `embeds.h`) get in-class inline bodies `void input() { qor_pp_signal(input); }` - legal because `activate` is a header template.
- No new `.cpp` files: `eventtarget.h` is header-only and every signal body lands in an existing `.cpp` or inline, so `CMakeLists.txt` is untouched. New/edited files keep the license header and `// doc:` mirror line; `html/events/purpose.md` stub is replaced with a real paragraph.

## EventTarget base class

Create `html/events/eventtarget.h`: `EventTarget : public qor::SignalBase` per Decisions (export marker, defaulted virtual dtor, no members). Edit `html/model/node.h`: `class QOR_HTML Node : public EventTarget` (include `../events/eventtarget.h`). Replace the `html/events/purpose.md` stub with a paragraph: EventTarget is the SignalBase root; events are named zero-arg signal members on the classes that receive them; slots connect through `qor::connect` and identify the target with `SlotBase::sender()`.

## HTMLElement event signals

Edit `html/elements/htmlelement.h` + `htmlelement.cpp`: re-declare the existing `click`/`focus`/`blur` as `qor_pp_signal_func click();` etc. and replace the empty `.cpp` bodies with `qor_pp_signal(click);` / `qor_pp_signal(focus);` / `qor_pp_signal(blur);` (D111). `signal.h` arrives transitively through `eventtarget.h` via `Node`.

## Form control signals

Edit `html/elements/input.h`+`.cpp`, `select.h`+`.cpp`, `textarea.h`+`.cpp`, `option.h`+`.cpp`: add `input` and `change` signals with out-of-line `qor_pp_signal_func` definitions in each `.cpp`. Edit `html/elements/controls.h`: `HTMLButtonElement` gets inline `input`/`change` bodies (header-only group, D106).

## Loadable element signals

Edit `html/elements/img.h`+`.cpp`, `media.h`+`.cpp`, `script.h`+`.cpp`: add the `load` signal with an out-of-line definition; on `HTMLMediaElement` the `load` signal stands in for the empty DOM `load()` behavior body (D111). Edit `html/elements/head.h` (`HTMLLinkElement`, `HTMLStyleElement`) and `html/elements/embeds.h` (`HTMLIFrameElement`, `HTMLObjectElement`, `HTMLEmbedElement`): inline `load` bodies (header-only groups, D106).

## Build gate qor_html

Gate run (D78): `cmake -S . -B cmakebuild` then `cmake --build cmakebuild --target qor_html --config Debug`. Stop condition: exit 0 and `cmakebuild/src/components/data/formats/html/Debug/qor_html.dll` exists with EventTarget and the signal members compiled in. No CMakeLists change (no new `.cpp`). Signal connect/fire fixtures land in the QORTestHTML root item.
