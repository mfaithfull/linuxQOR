---
Type: Plan
Title: "Events and dispatch"
Parent: "../plan.md"
Level: 1
Cursor: 5
Items:
  - Title: Event class
    Status: Atomic
    Content:
  - Title: EventListener and add/removeEventListener
    Status: Atomic
    Content:
  - Title: Registry and dispatchEvent
    Status: Atomic
    Content:
  - Title: Named members run dispatch
    Status: Atomic
    Content:
  - Title: Build gate qor_html
    Status: Atomic
    Content:
---

## Goal

The D138 hybrid event model on the finished signal surface: `Event`, `SlotBase`-derived `EventListener`s wired through `addEventListener`/`removeEventListener` to a per-event-type signal registry on `EventTarget`, `dispatchEvent` walking capture/target/bubble, and the named D110/D111 members additionally running dispatch.

## Context

Inherited from the parent plan (4 Dec 2026):

- Parent goal: complete the D100-deferred HTML5 DOM interface categories on the finished `qor_html` module; this plan is the seventh and last root item, independent of items 2-6 and placed last because it edits `EventTarget`/`HTMLElement` broadly.
- Locked decisions: D138 (hybrid: per-type registry, phase-filtered slot handlers, `dispatchEvent` path walk, named members stay as fire points and also dispatch - amends D99). Inherited from html5dom: D99 (named signals were the whole event surface until now), D109 (zero-arg named signals, `SlotBase::sender()`; unchanged for the named members), D110 (per-class signal set, unchanged), D111 (`click`/`focus`/`blur` signal bodies), D95/D96/D97, D102 (`qor::Serious` misuse). Inherited: D69, D78, D86.
- Sibling state: all other root items Refined; `signal_tests.cpp` already covers direct `qor::connect` to named signals and must stay green.

Evidence of the signal mechanism (from the executed EventSignalsOnEventTarget plan, 4 Dec 2026):

- Signals are member functions: `qor_pp_signal_func Name(args);` declared, fired by `qor_pp_signal(Name, args);`; `activate()` is a header template so bodies may be inline. `qor::connect(sender, &Cls::signal, receiver, &Receiver::slot [, ConnectionKind [, uniqueConnection]])` / `qor::disconnect` mirror; receiver must derive from `SlotBase`; lambda slots accepted.
- `SlotBase::sender()` returns the firing `SignalBase*` during slot execution; `SignalBase` beingDestroyed bookkeeping makes connections to destroyed senders safe - wrapper lifetime is the `Document` identity cache's.
- `EventTarget` (`events/eventtarget.h`) is header-only `: qor::SignalBase` with no members; `Node : EventTarget`, so `Document`, `Attr`, and every element inherit it. Named signals today: `HTMLElement` `click`/`focus`/`blur` (inline bodies in `htmlelement.h`), form controls `input`/`change`, loadable elements `load`.

## Decisions

Choices this plan locks (mechanics of D138):

- **Files** (D69): `html/events/event.h` (header-only), `html/events/eventlistener.h/.cpp`, `html/events/eventsignal.h/.cpp` (`EventSignal : qor::SignalBase` holder with `qor_pp_signal_func fire(Event&);`); license header + `// doc:` mirror lines; the new `.cpp` files join the `qor_html` sources.
- **`Event`**: constructed as `Event(type, bubbles = false, cancelable = false)`; read surface `type()`, `target()`, `currentTarget()`, `eventPhase()` (`enum class EventPhase { None, Capturing, AtTarget, Bubbling }`), `bubbles()`, `cancelable()`, `defaultPrevented()`; `preventDefault()` (no-op unless cancelable), `stopPropagation()`, `stopImmediatePropagation()`; the stop flags are internal and read by the dispatcher and the listener slot.
- **Registry on `EventTarget`**: `std::unordered_map<std::u32string, std::unique_ptr<EventSignal>>` created lazily per type, plus a registration list of `(EventListener*, type, capture)` for dedup and removal. `addEventListener(type, EventListener*, capture = false)`: a duplicate `(listener, type, capture)` triple is ignored (spec); otherwise `qor::connect` the node's holder to the listener's slot. `removeEventListener(type, EventListener*, capture = false)` disconnects and erases; unknown triples are no-ops. `dispatchEvent(Event&) -> bool` is virtual on `EventTarget` (returns `!defaultPrevented`) and implemented on `Node` (the only target with a parent path).
- **`EventListener`**: `SlotBase`-derived, pure virtual `handleEvent(Event&)`; the connected slot `onSlot(Event&)` (signature matches `fire(Event&)`) skips when the event's stop flags say so, applies the phase filter - capture listeners run in `Capturing` and `AtTarget`, non-capture in `AtTarget` and `Bubbling` - then calls `handleEvent`. `capture`/`once`/`passive` options beyond `capture` are out of scope (deviation recorded).
- **Dispatch** (`Node::dispatchEvent`): build the path from the target up through `parentNode()` to `Document`; run capture (root -> parent, `EventPhase::Capturing`), at-target, then bubble (parent -> root, `EventPhase::Bubbling`) only when `bubbles()`; before each node, set `currentTarget`/`eventPhase`, skip nodes with no holder for the type, fire `fire(event)` on the holder, and stop the walk on `stopPropagation`; `stopImmediatePropagation` makes remaining slots on the current node no-ops (the holder still activates; the slot filter enforces).
- **Named members** (D111 kept): `HTMLElement::click`/`focus`/`blur` and the control/`load` members keep their zero-arg signal bodies (direct `qor::connect` users unaffected, D109) and additionally construct the matching `Event` and run `dispatchEvent` after firing the named signal. Per-type flags: `click`/`input`/`change` bubble and are cancelable; `focus`/`blur`/`load` neither (spec's `focusin`/`focusout` pair stays out of scope).

## Event class

Create `html/events/event.h` per Decisions (no export concerns beyond the standard `qor_pp_module_interface(QOR_HTML)` marker on the class). Stop condition: `qor_html` compiles with the header included.

## EventListener and add/removeEventListener

Create `html/events/eventlistener.h/.cpp` and `html/events/eventsignal.h/.cpp` per Decisions; edit `events/eventtarget.h`: the registry members, `addEventListener`/`removeEventListener`, virtual `dispatchEvent` (bodies move to a new `eventtarget.cpp` - add it to sources).

## Registry and dispatchEvent

Edit `model/node.h/.cpp`: `bool dispatchEvent(Event&) override` implementing the path walk per Decisions (path built from `parentNode()`; `Document` terminates the walk).

## Named members run dispatch

Edit `elements/htmlelement.h` (`click`/`focus`/`blur` bodies: named signal fire, then `Event` + `dispatchEvent`) and the control/loadable signal sites (`input.h/.cpp`, `select.h/.cpp`, `textarea.h/.cpp`, `option.h/.cpp`, `controls.h`, `img.h/.cpp`, `media.h/.cpp`, `script.h/.cpp`, `head.h`, `embeds.h`) the same way, with the Decisions bubbles/cancelable flags.

## Build gate qor_html

Extend `test/components/formats/html/signal_tests.cpp` (or add `event_tests.cpp` wired into the factory): capture/at-target/bubble order across a three-level path; capture-flag filtering; `stopPropagation` halts the walk; `stopImmediatePropagation` skips same-node listeners; `preventDefault` reflected in `dispatchEvent`'s return; `removeEventListener` and duplicate-registration dedup; `el->click()` reaches both a direct `qor::connect` slot and an `addEventListener` listener; existing named-signal fixtures stay green. Gate run (D78): build `qor_html QORTestHTML`, run `QORTestHTML.exe`. Stop condition: exit 0 with the event fixtures included.

## Done

Complete (5 Dec 2026): gate `QORTestHTML.exe` 72/72 exit 0.

- `html/events/`: `event.h` (header-only `Event` + `EventPhase`; `target`/`currentTarget` are `EventTarget*`), `eventsignal.h` (header-only `EventSignal : qor::SignalBase` with `fire(Event&)` - the `activate` template forced the holder body to stay in the header, deviation from the planned `.cpp`), `eventlistener.h/.cpp` (`SlotBase`-derived, `onSlot` applies the stop-flag and phase filters then calls `handleEvent`), `eventtarget.h/.cpp` (per-type `EventSignal` registry + registration list, `addEventListener`/`removeEventListener` with `(listener, type, capture)` dedup, virtual `dispatchEvent` at-target-only default).
- `Node::dispatchEvent`: path walk from `parentNode()` to the `Document` root - capture root->parent, at-target, bubble parent->root when `bubbles()`; `stopPropagation` halts the walk, `stopImmediatePropagation` filtered in the slot.
- Named members keep their zero-arg signal bodies and additionally dispatch: `HTMLElement::click` (bubbles+cancelable), `focus`/`blur` (neither), `input`/`change` on input/option/select/textarea (bubbles+cancelable), `load` on img/media/script (neither).
- Deviations: `EventListener` carries one `capture` flag (set at `addEventListener`), so the same listener object cannot be registered on one node with both capture values; `once`/`passive` out of scope.
