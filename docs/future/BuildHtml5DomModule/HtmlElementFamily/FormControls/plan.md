---
Type: Plan
Title: "Form controls"
Parent: "../plan.md"
Level: 2
Cursor: 0
Items:
  - Title: HTMLFormElement
    Status: Atomic
    Content:
  - Title: HTMLInputElement
    Status: Atomic
    Content:
  - Title: HTMLSelectElement
    Status: Atomic
    Content:
  - Title: HTMLOptionElement
    Status: Atomic
    Content:
  - Title: HTMLTextAreaElement
    Status: Atomic
    Content:
  - Title: Shared controls header
    Status: Atomic
    Content:
  - Title: Build gate qor_html
    Status: Atomic
    Content:
---

## Goal

The form-control classes of the HTML family: `HTMLFormElement`, `HTMLInputElement`, `HTMLSelectElement`, `HTMLOptionElement`, `HTMLTextAreaElement` as own file pairs, plus the shared `controls.h` header (button, optgroup, label, legend, fieldset, output, datalist, meter, progress), all registered in the GI factory.

## Context

Inherited from the HTML element family plan (4 Dec 2026):

- Family goal: `HTMLElement` base + GI-to-class factory + ~66 `HTML*Element` classes (D105) in `html/elements/`, non-deprecated IDL attributes reflected as member functions over sgml content attributes (D97/D95/D107), behavior empty (D98). Sibling family items: HTMLElement base, Element factory + `reflect.h`, Structure/text/head (Refined); Tables, media, and embeds; Build gate.
- Locked decisions: D94-D100, D102 (parent), D105, D106, D107, D108; family plan-locals: `reflect.h` helpers (`reflectString`/`reflectBool`/`reflectInt`/`reflectDouble`/`reflectEnum`, `textOf`/`setText`), factory table, IDL-name/content-attribute mismatch table (`acceptCharset`->`accept-charset`, `htmlFor`->`for`, `noValidate`->`novalidate`, `maxLength`->`maxlength`, `formAction`->`formaction` ...), `qor_pp_module_interface(QOR_HTML)`, license + `// doc:` mirror lines.
- Absent by rule (family Decisions): collection-backed and lookup-backed members - `form.elements`, `select.options`, `input.files`, `input.validity`, `*.form` pointers, `datalist.options` - are not declared (D100); behavior methods empty (D98).

## Decisions

Choices this plan locks:

- Enum reflectors with spec defaults: `input.type` (default `text`), `button.type` (default `submit`), `select.type` returns `select-one`/`select-multiple` derived from the `multiple` bool, `textarea.wrap` (default `soft`).
- `input.checked`/`defaultChecked` are `reflectBool` over the `checked` attribute (presence semantics; no live checkedness state first pass - a known deviation, form state is behavior).
- `option.value` getter falls back to `textOf` when the `value` attribute is absent (spec default); `option.text` is the D108 helper; `option.index` absent (collection-backed).
- `select.value` getter returns the first option child's effective value via the same rule; setter not attempted first pass (empty body, D98). `textarea.value`/`defaultValue` and `output.value`/`defaultValue` use the D108 helper (`value` reads child text, `defaultValue` too first pass).
- `meter`/`progress` numeric reflectors are `reflectDouble` with spec defaults (min 0, max per spec, optimum absent -> nullopt-style default); `progress.value` default 0.
- `form.submit()`/`reset()` and `input.select()`/`checkValidity()` are empty bodies (D98); `form.length` returns 0 (collection deferred).

## HTMLFormElement

Create `html/elements/form.h` + `form.cpp`: `HTMLFormElement : HTMLElement` - `name`, `acceptCharset`, `action`, `enctype`, `method`, `target`, `noValidate` reflectors; `length` -> 0; `submit()`/`reset()` empty; register `form` in the factory.

## HTMLInputElement

Create `html/elements/input.h` + `input.cpp`: `HTMLInputElement : HTMLElement` - `type` (enum, default text), `value`/`defaultValue`, `checked`/`defaultChecked` (bool), `name`, `disabled`, `required`, `readonly`, `placeholder`, `alt`, `src`, `accept`, `pattern`, `autocomplete`, `multiple` (bool), `autofocus` (bool), `size`/`maxLength`/`minLength`/`width`/`height` (int), `step`/`min`/`max` (string reflectors - date/number values stay DOMStrings first pass); `select()`/`checkValidity()` empty; register `input` in the factory.

## HTMLSelectElement

Create `html/elements/select.h` + `select.cpp`: `HTMLSelectElement : HTMLElement` - `name`, `disabled`, `required`, `multiple` (bool), `autofocus` (bool), `size` (int, default 0), `type` (derived per Decisions), `length` -> 0, `value` getter per Decisions (setter empty); register `select` in the factory.

## HTMLOptionElement

Create `html/elements/option.h` + `option.cpp`: `HTMLOptionElement : HTMLElement` - `disabled` (bool), `selected`/`defaultSelected` (bool), `label` (getter falls back to `textOf`), `value` per Decisions, `text` (D108 helper); register `option` in the factory.

## HTMLTextAreaElement

Create `html/elements/textarea.h` + `textarea.cpp`: `HTMLTextAreaElement : HTMLElement` - `name`, `rows`/`cols`/`maxLength` (int with spec defaults), `wrap` (enum, default soft), `placeholder`, `disabled`, `readonly`, `required`, `autofocus` (bool), `value`/`defaultValue` per Decisions; register `textarea` in the factory.

## Shared controls header

Create `html/elements/controls.h`: `HTMLButtonElement` (name, value, disabled, autofocus, type enum default submit, formTarget/formMethod/formAction reflectors), `HTMLOptGroupElement` (disabled, label), `HTMLLabelElement` (htmlFor), `HTMLLegendElement` (empty), `HTMLFieldSetElement` (disabled, name), `HTMLOutputElement` (name, value/defaultValue via helper), `HTMLDataListElement` (empty), `HTMLMeterElement` (value/min/max/low/high/optimum double reflectors with defaults), `HTMLProgressElement` (value/max doubles); register button, optgroup, label, legend, fieldset, output, datalist, meter, progress in the factory.

## Build gate qor_html

Gate run (D78): `cmake -S . -B cmakebuild` then `cmake --build cmakebuild --target qor_html --config Debug` (add `form.cpp`, `input.cpp`, `select.cpp`, `option.cpp`, `textarea.cpp` to the target's source list). Stop condition: exit 0 and `qor_html.dll` rebuilt with the control classes and factory entries.
