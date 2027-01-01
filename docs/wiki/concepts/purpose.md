# Purpose - docs/wiki/concepts

Two kinds of concept page live here. `docs/wiki/schema.md` ("Pages") defines a concept as one idea the
tree assumes and no file states; both kinds below answer that question.

## Domain pages

One page per **external** row of `docs/learning/RCU/RESOURCES.md` - the domain vocabulary the
wiki carries without pretending it is a claim about this tree. The learning catalog stays in
`docs/learning/`; a wiki page that copies its index has forked the truth, and the two catalogs
never sync.

- A domain page is `Type: WikiPage`, `PageType: concept`, and carries **no `Anchors:`** -
  there is no path, symbol or commit in this tree that can make it stale.
- `Judges:` is the D56 sentinel (`docs/agent/decisions/D56.md`): `none - this page describes a
  domain, not this tree; it is not falsifiable against a build`. The list is non-empty, so
  `wiki-lint schema` passes it, and `wiki-lint freshness` leaves these pages `undated` by design
  - a page nothing dates is a page nothing can stale-date.
- Their count is the external-row count: the day the domain-page count diverges from the external
  rows of the RESOURCES file is a finding. A `Local:` row is this tree and gets module/gotcha
  handles - or a pattern page below - not a domain page.

## Pattern pages

One page per signature pattern the tree assumes but no single file states end to end
(`docs/assessment_jan_2027.md` priority (b): flyer, pipeline, role/feature, workflow,
module/host). A pattern page is a claim about this tree, so it is falsifiable like one:

- It carries `Anchors:` into the mechanism's files (path#symbol with `verified:` dates) and real
  build `Judges:` - no D56 sentinel, because something in the tree can make the page red.
- `flyer` is the first pattern page; pipeline, role/feature, workflow and module/host are the
  four the assessment names next.

Not here: claims that belong on a module page (those are module/gotcha/invariant/decision
pages), `docs/learning/` index content, or a domain fact the tree itself can falsify.