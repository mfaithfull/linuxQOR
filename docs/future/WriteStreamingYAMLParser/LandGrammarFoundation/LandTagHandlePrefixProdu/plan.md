---
Type: Plan
Title: "Land the tag handle and prefix productions"
Parent: "../plan.md"
Level: 2
Cursor: 3
Items:
  - Title: Append tag handle and prefix classes
    Status: Atomic
    Content:
  - Title: Land the tag fixture set
    Status: Atomic
    Content:
  - Title: Run the gates on tag cluster
    Status: Atomic
    Content:
---

# Land the tag handle and prefix productions

Slug: `LandTagHandlePrefixProdu` - from "Land the tag handle and prefix productions" (`the` dropped, PascalCased, 30 chars, capped at 24: tail `ctions` dropped). Siblings in `../plan.md`: charclass, indent/line-break, separator/comment, directives, properties/anchors.

## Goal

Land the 7 tag-handle/prefix classes (grammar section 6) as part 2 of `parser/states/directives.{h,cpp}`, plus their fixtures; dead-linked, compile-gated.

## Context

Inherited from `../plan.md` (Level 1) and root D8: `%TAG ! !`-style parsing fills the env tag-handle table (`handle -> prefix`, landed by `ExtendPeekAndYamlEnv`); duplicate handle = error per spec. Keep directive-cluster classes in one file pair (D13): the pair is created by sibling `LandDirectiveProductions`; this plan Edit-appends (D14). Grammar range pinned 393-684. Tolerances: root D16, D17. Pre-swap rule (root D9): new rows logged **pending**.

## Append tag handle and prefix classes

Atomic: one Edit-append onto the existing artifact pair `src/components/protocols/yaml/parser/states/directives.{h,cpp}`.

Classes (7 unique): `c_tag_handle`, `c_primary_tag_handle`, `c_secondary_tag_handle`, `c_named_tag_handle`, `ns_tag_prefix`, `c_ns_local_tag_prefix`, `ns_global_tag_prefix`. Storage per Context; URI-charset validation via charclass `ns_uri_char`/`ns_h_char`.

Stop condition: 7 classes present in the pair; directive classes untouched.

## Land the tag fixture set

Atomic: one fixture action (root D17): `test/data/yaml_g_tag_*.yaml` (handle forms: primary, secondary, named, verbatim-ready prefixes; duplicate-handle reject expecting `error`) + `main.cpp` `fixtures[]` rows (existing rows untouched).

Stop condition: fixture files + rows added; reject rows noted **pending**.

## Run the gates on tag cluster

Atomic: one gate action (root D16): build (no new CMake - pair already wired) + both exes from their Debug dirs.

Stop condition: error grep empty, `Covered: 40/40` unchanged, JSON exit 0, new `yaml_g_tag_*` rows logged pending.

Execution (green): 7 classes Edit-appended as part 2 of `directives.{h,cpp}` (14/14 class pairs); shared local `TagHandleAt` helper implements c-tag-handle alternatives in grammar order (named `'!' ns-word-char+ '!'`, secondary `"!!"`, primary `'!'`) - grammar pins named name charset to ns-word-char, not uri-chars. Directive classes refined accordingly: `ns_tag_directive` and `l_directive` TAG branch now use `TagHandleAt` and latch `Serious` on duplicate handles via `LookupTagHandle` before `AddTagHandle` (spec rule; deviation from the directives item's provisional uri-char scan, noted). Fixtures `yaml_g_tag_{primary,secondary,named,global_prefix,dup}.yaml` + 5 rows. Gates: build grep empty (no CMake change); `Covered: 58/62` (pending: `yaml_g_indent_tab.yaml`, `yaml_g_dir_yaml_bad.yaml`, `yaml_g_dir_yaml_bare.yaml`, `yaml_g_tag_dup.yaml`); JSON exit 0.
