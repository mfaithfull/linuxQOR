---
Type: Plan
Title: "Fix directive and URI validation"
Parent: "../plan.md"
Level: 1
Cursor: 3
Items:
  - Title: Add the reserved-directive fallback
    Status: Atomic
    Content:
  - Title: Validate percent URI escapes
    Status: Atomic
    Content:
  - Title: Enforce the tag-prefix first-char rule
    Status: Atomic
    Content:
---

# FixDirectiveUriValidation

Slug: `FixDirectiveUriValidation` (23 chars; no collision).

## Goal

Close the four LOW directive-classification gaps of review §3.4-3.7 - reserved-directive fallback, `%XX` URI-escape validation at three call sites, the `ns-global-tag-prefix` first-character rule, and the reserved-directive line-end tolerance - with accept-side and reject-side fixtures.

## Context

Inherited from `../plan.md`: behaviour changes only here and in `../FixThreeConformanceBugs/plan.md`; fixtures are the regression record; gate = build `QORTestYAML` + run from its own Debug directory; `// doc:` line + contract doc for every edited source file; grammar by pinned grep ranges. Review §4 stage 3 folds all four into the directive-classification paths; runs after the three conformance fixes.

Grammar anchor: `l-directive ::= '%' ( yaml-directive | tag-directive | reserved-directive )` - a `%` line that fails the first two alternatives is a *reserved directive*: legal, warn-and-continue.

## Add the reserved-directive fallback

§3.4 + §3.7. `states/directives/entry/l_directive.cpp` classifies by directive name (~:68 `m_kind = yaml ? 0 : (tag ? 1 : 2)`) and throws on a bad version/handle (:84 and the kind-1 throws); `%YAML foo`, `%TAG foo`, `%TAG !x` must classify as reserved directives instead of hard errors. §3.7: at the single-`CommentLineUnit` tail (~:223, kind check ~:231), kinds 0/1 throw but kind 2 (reserved) silently tolerates content after the directive with no line break - against the mandatory `s-l-comments` tail (note: the tail is now the `l-comment*` loop from the conformance item; re-read the file, line numbers have moved). Fix: on classification failure fall through to the reserved-directive path; apply the line-end rule uniformly to all three kinds. The warn channel exists: `YamlWarningHandler` (scoped handler, `parser/env.h`) + `warning()`, already used at `l_directive.cpp:103-106` for version tolerance - reserved directives warn-and-continue through it; record the choice in the contract doc. Fixtures: `%YAML foo` parses; `%TAG !x` parses; `%bad directive\n---\nx` parses; reject-side: reserved-directive content with no line break is rejected. Gate green.

## Validate percent URI escapes

§3.5. `charclass::ns_uri_char` (`parser/charclass.cpp:300-317`) documents that callers match the two hex digits after `%` - no caller does. Live sites (verified 24 Nov 2026): verbatim tag `states/properties/tag/tag_property_probe_base.cpp:93` (`ns_uri_char`); shorthand suffix `tag_property_probe_base.cpp:35` - the review cites `ns_uri_char` there but the scan actually uses `ns_tag_char`, which includes `%` (0x25), so the suffix accepts bare `%` too; fix that scan; `%TAG` prefix `states/directives/entry/l_directive.cpp:160` (`ns_uri_char`). The other `ns_uri_char` callers (`c_verbatim_tag`, `ns_tag_prefix`, `ns_global_tag_prefix`, `c_ns_local_tag_prefix`, `ns_tag_directive`) are dead classes deleted in stage 1. Fix: one shared helper (e.g. `UriEscOk` next to `ns_uri_char`) matching `'%' ns-hex-digit{2}`; call it at all three live sites. Fixtures: `!<%zz>`, `!foo%zz`, `%TAG !x %zz` rejected; `!<%zz>`-style legal escapes (`!<%20>`) parse. Gate green.

## Enforce the tag-prefix first-char rule

§3.6. `l_directive.cpp:160` scans `%TAG` prefixes with `ns_uri_char` (which includes `,[]{}`); the grammar requires the first char to be `ns-tag-char`, so `%TAG ! !,x` must classify as a reserved directive. Fix: first-character check with `ns_tag_char` at the prefix scan, rest stays `ns_uri_char` + the escape helper. Fixture: `%TAG ! !,x\n---\nx` parses as reserved (not accepted as a tag directive). Gate green; directive paths then match the grammar.
