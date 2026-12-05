---
Type: Plan
Title: "CSS style attribute"
Parent: "../plan.md"
Level: 1
Cursor: 0
Items:
  - Title: CSSStyleDeclaration class
    Status: Atomic
    Content:
  - Title: style member on HTMLElement
    Status: Atomic
    Content:
  - Title: Build gate qor_html
    Status: Atomic
    Content:
---

## Goal

`CSSStyleDeclaration` as a live view (D135) over an element's `style` attribute, backed by the qor_css declaration-list entries (D137), exposed as `HTMLElement::style()`.

## Context

Inherited from the parent plan (4 Dec 2026):

- Parent goal: complete the D100-deferred HTML5 DOM interface categories on the finished `qor_html` module; this plan is the fourth root item, after the qor_css prerequisites (its D137 entries are consumed here) and Collections and DOM views (whose live-handle idiom this reuses), before Traversal and selectors, Range and Selection, Events and dispatch.
- Locked decisions: D135 (live views), D137 (qor_css exports `parseDeclarationList`/`serializeDeclarationList`; `qor_html` links `qor_css`). Inherited from qor_css: D114 (declaration = name + value text + important flag), D115/D96 (`std::u32string`), D127 (generator escaping), D131 (`!important` stripped from value text by the parser). Inherited from html5dom: D95 (attribute data lives in the sgml `DocumentAttribute` vector), D97 (member functions), D102 (`qor::Serious` misuse). Inherited: D69, D78, D86.
- Sibling state: qor_css prerequisites (Refined - `cssparse.h` entries exist, `QORTestCSS.exe` green); Collections and DOM views (Refined - `DOMTokenList`/`DOMStringMap` handles over `Element*` are the pattern to copy).

Evidence (read 4 Dec 2026):

- `model::css::Declaration{ std::u32string name, value; bool important; }` with defaulted `operator==`; the D137 entries return/take `std::vector<Declaration>`.
- `Element::getAttribute`/`setAttribute`/`removeAttribute`/`hasAttribute` are case-insensitive ASCII over the flat `Attributes` vector (`model/element.h`); `HTMLElement` carries no per-wrapper state beyond `Element`'s storage handles - `classList()`/`dataset()` return by-value handles.
- `qor_html` `CMakeLists.txt` links `qor_module qor_error qor_sgml qor_signals`; `qor_css` is not yet linked.

## Decisions

Choices this plan locks:

- **Files** (D69): `html/css/cssstyledeclaration.h/.cpp` + a real `purpose.md` for the new `html/css/` directory; license header + `// doc:` mirror lines; `cssstyledeclaration.cpp` joins the `qor_html` sources; `CMakeLists.txt` link list gains `qor_css` (D137).
- **Live handle** (D135): `CSSStyleDeclaration` stores `Element*` plus a cached `std::vector<model::css::Declaration>` and the source attribute text it was parsed from. On every accessor, if the current `style` attribute text differs from the cached source, re-parse via `parseDeclarationList` (external `setAttribute("style", ...)` is therefore visible). Mutators update the vector and write it back through `serializeDeclarationList` -> `setAttribute("style", ...)` (removing the attribute when the list becomes empty).
- **API** (D97, spec surface): `cssText()` get (serialize current list) / set (re-parse and replace); `getPropertyValue(name)` (value without `!important`); `getPropertyPriority(name)` (`"important"` or `""`); `setProperty(name, value, priority = "")` (empty value removes the property per spec; `priority == "important"` sets the flag); `removeProperty(name)` (returns the old value); `length()`; `item(i)` (property name at index, declaration order).
- **Name mapping**: DOM camelCase accessors map to dashed property names by inserting `-` before each ASCII uppercase and lowercasing (`backgroundColor` -> `background-color`); property names match case-insensitively ASCII; the one spec alias implemented is `cssFloat` -> `float` (deviation list: other CSS-wide aliases stay out).
- **Misuse**: empty property name or one containing ASCII whitespace, `:`, or `!` throws `qor::Serious` (D102); out-of-range `item` returns empty (matches the collection convention).
- **`HTMLElement::style()`** returns a `CSSStyleDeclaration` by value (no stored wrapper state, like `classList()`); repeated calls see the same live attribute.

## CSSStyleDeclaration class

Create `html/css/cssstyledeclaration.h/.cpp` + `html/css/purpose.md` per Decisions (include `src/components/data/formats/css/cssparse.h` and `model/declaration.h`). Stop condition: `qor_html` compiles with the class and the `qor_css` link in place.

## style member on HTMLElement

Edit `elements/htmlelement.h`: `CSSStyleDeclaration style()` member (include `../css/cssstyledeclaration.h`); no changes to the reflector block.

## Build gate qor_html

Add `test/components/formats/html/style_tests.cpp` (wire into the QORTestHTML `CMakeLists.txt` + `main.cpp` factory): `setProperty`/`getPropertyValue`/`getPropertyPriority` incl. `!important`; `removeProperty` return value; `cssText` get/set round-trip; camel/dashed mapping and `cssFloat`; live semantics - `setAttribute("style", ...)` observed through an existing handle, and `style().setProperty(...)` observed through `getAttribute("style")`; empty-value removal deletes the declaration and an emptied list removes the attribute; misuse throws via try/catch + flag. Gate run (D78): build `qor_html QORTestHTML`, run `QORTestHTML.exe`. Stop condition: exit 0 with the style fixtures included.
