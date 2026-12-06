# Selector matcher

`matches` accepts the css selector subset the library parses, plus:

- `:where`/`:matches` (like `:is`),
- `:has` (relative selector lists),
- `:nth-*` (an+b of S),
- state-backed named pseudo-classes: `:checked`/`:default` via the checked/selected attributes on input/option, `:disabled`/`:enabled`/`:required`/`:optional`/`:read-only`/`:read-write` via the disabled/readonly/required attributes and control element kinds, `:any-link`/`:link` via href on a/area/link.

Pseudo-classes with no state in this model (`:visited`, `:focus*`, `:hover`, `:active`, `:target`, `:valid`/`:invalid`/`:in-range`/`:out-of-range`, `:placeholder-shown`, `:current`/`:past`/`:future`) parse but never match.

`detail::collectMatches` collects descendants of a root in document order matching any selector in the list; the root itself is never included.
