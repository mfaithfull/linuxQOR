---
Type: Plan
Title: "Module skeleton and build"
Parent: ../plan.md
Level: 1
Cursor: 0
Items:
  - Title: Write css CMakeLists and stamp TU
    Status: Atomic
    Content:
  - Title: Write purpose.md and directory layout
    Status: Atomic
    Content:
  - Title: Wire add_subdirectory and build qor_css
    Status: Atomic
    Content:
---

## Goal

A building `qor_css` shared-library skeleton at `src/components/data/formats/css` with the json-mirrored directory layout, ready to receive model, parser, and generator code.

## Resume

Cursor 0: `Write css CMakeLists and stamp TU` is the first unexecuted item.

## Context

Parent goal: a new `qor_css` component at `src/components/data/formats/css` that parses CSS stylesheets into an object model and regenerates CSS text from that model, mirroring the parser/generator/model shape of `qor_json`, gated by a `QORTestCSS` test app: parse validation first, then round-trip model-equality validation.

Parent locked decisions (linked, not restated): D112 (location, target `qor_css`, namespaces `qor::data::{model,parser,generator}::css`), D113 (CSS Syntax L3 normative), D114 (first-pass scope), D115 (`std::u32string`, ASCII-only generator output), D116 (parser mirrors json), D117 (generator mirrors json, §9 serialization), D118 (structural `operator==`), D119 (`QORTestCSS` at `test/components/formats/css`). Inherited: D69, D78 (`cmakebuild` only), D84, D86, D96.

Sibling titles: CSS object model, CSS parser, CSS generator, QORTestCSS test app, Round-trip validation, Deferred CSS categories.

Evidence (read 4 Dec 2026): `src/components/data/formats/json/CMakeLists.txt` is the template — `set(target qor_jsondata)`, `add_library(SHARED ...)`, `updatebuildnumber.cmake` + `flags.cmake` includes, `target_compile_definitions` with the format token and version defines, link list `qor_module qor_host qor_current qor_sync qor_injection qor_workflow qor_pipeline qor_parser qor_issue qor_error qor_log qor_generator`. `src/components/data/formats/html/html.cpp` is the stamp-TU precedent (`ThisModule`, module interface token). `src/components/data/formats/CMakeLists.txt` currently adds `json`, `sgml`, `html`, `ttf`.

## Decisions

Inherits all parent decisions; locks none of its own.

## Write css CMakeLists and stamp TU

Create `src/components/data/formats/css/CMakeLists.txt` — `set(target qor_css)`, `add_library(${target} SHARED css.cpp)`, the two cmake includes, `target_compile_definitions(${target} PRIVATE QOR_CSS qor_pp_ver_*)`, and the json link list (D112/D86) — and `src/components/data/formats/css/css.cpp`, the module stamp TU mirroring `html.cpp`: license header, `ThisModule()` returning a named `qor::Module`, the `QOR_CSS` module interface token. Stop condition: both files exist and `Select-String -Pattern qor_css` over the CMakeLists prints the `set(target qor_css)` line.

## Write purpose.md and directory layout

Create `src/components/data/formats/css/purpose.md` (what the library is, the three parts, the spec sources per D113) and the empty layout directories `model/`, `parser/`, `generator/` beside it, mirroring json. Stop condition: `Get-ChildItem src/components/data/formats/css` prints `CMakeLists.txt`, `css.cpp`, `purpose.md`, `generator`, `model`, `parser`.

## Wire add_subdirectory and build qor_css

Add `add_subdirectory(css)` to `src/components/data/formats/CMakeLists.txt` (after `ttf`) and build in `cmakebuild` (D78): configure if needed, then `cmake --build cmakebuild --target qor_css`. Stop condition: the build prints `qor_css` (or `qor_css.dll`) with no errors.
