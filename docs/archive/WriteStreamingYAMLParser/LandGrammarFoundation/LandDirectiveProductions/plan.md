---
Type: Plan
Title: "Land the directive productions"
Parent: "../plan.md"
Level: 2
Cursor: 3
Items:
  - Title: Write directives pair
    Status: Atomic
    Content:
  - Title: Land the directive fixture set
    Status: Atomic
    Content:
  - Title: Wire directives and run the gates
    Status: Atomic
    Content:
---

# Land the directive productions

Slug: `LandDirectiveProductions` - from "Land the directive productions" (`the` dropped, PascalCased, exactly 24 chars). Siblings in `../plan.md`: charclass, indent/line-break, separator/comment, tag handles/prefixes, properties/anchors.

## Goal

Land the 7 directive classes (grammar section 6) in `parser/states/directives.{h,cpp}`, plus their fixtures; dead-linked, compile-gated.

## Context

Inherited from `../plan.md` (Level 1) and root D7: directive semantics are STRICT, replacing HEAD's lenient line-discard - `%YAML M.m` validates the version (accept 1.2, error otherwise per spec tolerance policy recorded in the file header), stores major/minor in `YamlEnv`; `%TAG` hands storage to the tag-prefix classes (sibling `LandTagHandlePrefixProductions`); a reserved directive (`%name args`) warns-and-passes only where the grammar allows, else error. Grammar range pinned 393-684. Tolerances: root D16, D17, D14 (single chunk expected under ~400 lines). Pre-swap rule (root D9): reject rows expected FAIL against HEAD leniency, logged **pending**.

## Write directives pair

Atomic: one artifact pair `src/components/protocols/yaml/parser/states/directives.{h,cpp}`.

Classes (7 unique): `l_directive`, `ns_reserved_directive`, `ns_directive_name`, `ns_directive_parameter`, `ns_yaml_directive`, `ns_yaml_version`, `ns_tag_directive`. Semantics per Context.

Stop condition: 7 classes present in the pair; nothing else touched.

## Land the directive fixture set

Atomic: one fixture action (root D17): `test/data/yaml_g_dir_*.yaml` (valid `%YAML 1.2`, `%TAG`, reserved directive, malformed `%YAML 1.x` expecting `error`) + `main.cpp` `fixtures[]` rows (existing rows untouched).

Stop condition: fixture files + rows added; reject rows noted **pending**.

## Wire directives and run the gates

Atomic: one gate action (root D16): CMake `add_library` line for `parser/states/directives.cpp`, build, both exes from their Debug dirs.

Stop condition: error grep empty, `Covered: 40/40` unchanged, JSON exit 0, new `yaml_g_dir_*` rows logged pending.

Execution (green): 7 classes in new `parser/states/directives.{h,cpp}` (peek-then-commit helpers `RunLenAt`/`VersionAt`/`CommentUnit`/`UriNoBang`/`DecValueAt`); `YamlEnv` gained cross-state slots `m_yamlMajor`/`m_yamlMinor`/`m_yamlVersionSeen`; `ns_tag_directive` stores via `AddTagHandle` directly (named-handle scan excludes '!' per the tag-handle restriction on ns-uri-char; '%' escape leading discriminator accepted until the ns-uri-char sibling refines it); `%YAML` policy strict 1.2 (latch `Serious`), bare `%YAML` not rescued by reserved branch. CMake `add_library` now lists `parser/states/directives.cpp`; reconfigure needed (new file). Fixtures `yaml_g_dir_{yaml_ok,yaml_bad,yaml_bare,tag,reserved}.yaml` + 5 rows. Gates: build grep empty; `Covered: 54/57` (pending: pre-existing `yaml_g_indent_tab.yaml` + new `yaml_g_dir_yaml_bad.yaml`, `yaml_g_dir_yaml_bare.yaml` reject rows vs HEAD leniency); JSON exit 0.

## Amendment (review correction)

`%YAML` policy revised from strict-1.2 to the spec's 1.x-with-warning (YAML 1.2 section 6.8.1, `test/data/yaml_spec_raw.md`): major != 1 latches `Serious`; major == 1 with minor != 2 is accepted, a `qor::warning` is raised, and the document is processed as 1.2. The declared version is now part of the object model: `model::yaml::Value::HasYamlVersion/GetYamlMajor/GetYamlMinor/SetYamlVersion`, stamped by `states/_4/value.cpp Finish()` onto the exported document root from the env slots.

Warning-resolution pitfall (framework, worth remembering): an `IssueHandler<Warning>` flyer handler must be constructed in a narrow scope around the `warning()` call, not held by a long-lived object. `ParserSink::Reset()` recreates the root state, so the replacement state's handler is pushed before the old state is released; `Flyer::Pop()` clears whatever entry sits at the handler's GUID regardless of ownership, so the out-of-order pop deletes the LIVE entry and every subsequent `new_ref<IssueHandler<Warning>>()` (inside `Warning::Handle`, qor_error) misses - the Warning then escalates Warning->Continuable->Serious and latches the parse. `YamlWarningHandler` (parser/env.h) is therefore instantiated locally at both version-warning sites in directives.cpp.

New fixtures: `yaml_g_dir_yaml_{11,120,20}.yaml`; `main.cpp` gained an `m_version` expectation column (`"none"` = no `%YAML` seen, else `major.minor`). Gates: YAML `Covered: 202/202` (1.1 passes `yaml=1.1`, 1.20 passes `yaml=1.20`, 2.0 rejects); JSON exit 0.
