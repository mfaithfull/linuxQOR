# HTML CSS Integration

`CSSStyleDeclaration` (`css/cssstyledeclaration.h`) is the live (D135) view
over an element's `style` attribute, exposed as `HTMLElement::style()`. It is
a small non-owning copyable handle storing `Element*` plus a cached
`std::vector<model::css::Declaration>` and the attribute text it was parsed
from (D137): every accessor re-parses via qor_css `parseDeclarationList` when
the current `style` attribute text differs from the cache, so external
`setAttribute("style", ...)` is visible; mutators update the vector and write
it back through `serializeDeclarationList` -> `setAttribute`, removing the
attribute when the list becomes empty. API (D97): `cssText()` get/set,
`getPropertyValue`, `getPropertyPriority` (`"important"` or `""`),
`setProperty` (empty value removes the property), `removeProperty` (returns
the old value), `length()` + `item()`. DOM camelCase names map to dashed
property names (`backgroundColor` -> `background-color`, `cssFloat` ->
`float`); names match case-insensitively ASCII. Empty names or names
containing ASCII whitespace, `:` or `!` throw `qor::Serious` (D102);
out-of-range `item` returns empty.
