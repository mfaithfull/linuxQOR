# HTML Selectors

`selectors/matcher.h/.cpp` implements the DOM side of D136: free functions
`matches(const Element&, const model::css::ComplexSelector&)` and the
`SelectorList` overload match an element against the qor_css selector AST
(`parseSelector` supplies the AST; syntax errors throw `qor::Serious`).
Matching runs right-to-left over `ComplexSelector` compounds: combinators
walk parent (`>`), ancestor (` `), previous-sibling (`+`) and
preceding-sibling (`~`) chains through the DOM wrappers; type selectors
compare case-insensitively ASCII against the stored GI; attribute selectors
implement `=`, `~=`, `|=`, `^=`, `$=`, `*=` with the `i` flag; the structural
pseudo-classes (`:root`, `:empty`, `:first/:last/:only-child`,
`:first/:last/:only-of-type`, the four `:nth-*` with `an+b` over element
siblings, `:not`, `:is`) are computed over the DOM tree; pseudo-elements
never match. `detail::collectMatches` walks the descendants of a root in
document order (root excluded) and backs the `querySelector`/
`querySelectorAll` members on `Document`, `Element` and `DocumentFragment`;
`querySelectorAll` returns a live selector-kind `NodeList` that re-queries on
every access (D135 deviation from the spec's static list).
