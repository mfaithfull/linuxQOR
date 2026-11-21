---
Type: Plan
Title: "Retire legacy sources and land the records"
Parent: "../plan.md"
Level: 2
Cursor: 0
Items:
  - Title: Delete the legacy state sources
    Status: Atomic
    Content:
  - Title: Set the final CMake source list
    Status: Atomic
    Content:
  - Title: Run the final gate pass
    Status: Atomic
    Content:
  - Title: Land the close records
    Status: Atomic
    Content:
---

# Retire legacy sources and land the records

Slug: `RetireLegacySourcesAndLa` - from "Retire legacy sources and land the records" (`the` dropped, PascalCased, 36 chars, capped at 24: tail `ndRecords` dropped). Siblings in `../plan.md`: status table, the three D18 cluster-fix items, strays. Closes the sweep - and the tree.

## Goal

Remove every superseded source, fix the module source list, prove final green, and land the close-out records.

## Context

Inherited from `../plan.md` (Level 1): reached only at full green; commits stay the user's call. Root plan TODO line lives in `docs/future/TODO.md`. Tolerances: root D16.

## Delete the legacy state sources

Atomic: one deletion action: remove `parser/states/_1/`, `_2/`, `_3/` and the `_4/` leftovers except `value.{h,cpp}`; delete the untracked prior-attempt reference files (`parser/states/scalar.*`, `blockscalar.*`, `flow.*`, `block.h`) - `parser/env.*` STAYS (it is compiled now).

Stop condition: those paths are gone; nothing else deleted.

## Set the final CMake source list

Atomic: one Edit to `src/components/protocols/yaml/CMakeLists.txt` - the `qor_yaml` list becomes exactly: `qor_yaml.cpp yaml.cpp parser/env.cpp parser/charclass.cpp parser/states/foundational.cpp parser/states/directives.cpp parser/states/tagprops.cpp parser/states/flow_quoted.cpp parser/states/flow_collections.cpp parser/states/block_scalars.cpp parser/states/block_collections.cpp parser/states/document.cpp parser/states/_4/value.cpp`.

Stop condition: list matches exactly; nothing else in the file changed.

## Run the final gate pass

Atomic: one gate action (root D16): build both targets, QORTestYAML from its Debug dir with ALL rows green, QORTestJSON exit 0 from its Debug dir (raised timeout).

Stop condition: build grep empty, both gates final-green - this is the tree's final gate.

## Land the close records

Atomic: one record action: update `memory-bank/now.md` focus line to the closed state and close the `docs/future/TODO.md` entry (`[~]` -> `[x]`) with final measures: `Covered` over originals and grammar rows separately, JSON exit 0.

Stop condition: records re-read showing the closed state with the final numbers; commits remain the user's call.
