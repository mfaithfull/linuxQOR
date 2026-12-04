---
Type: Plan
Title: "Module skeleton and build"
Parent: "../plan.md"
Level: 1
Cursor: 5
Items:
  - Title: Stamp TU html.h and html.cpp
    Status: Atomic
    Content:
  - Title: html CMakeLists.txt
    Status: Atomic
    Content:
  - Title: purpose.md set (root plus category stubs)
    Status: Atomic
    Content:
  - Title: add_subdirectory(html) wiring
    Status: Atomic
    Content:
  - Title: Configure and build qor_html in cmakebuild
    Status: Atomic
    Content:
---

## Goal

`qor_html` exists at `src/components/data/formats/html` as a configured, building shared library with the D86 skeleton in place and the DOM category directories created.

## Context

Inherited from the parent plan (4 Dec 2026):

- Parent goal: a new `qor_html` component at `src/components/data/formats/html` that provides the HTML5 DOM API over the qor_sgml document model; module outline and top-level interface categories in place, each category refined in a later session.
- Locked decisions: D94 (location, namespace `qor::data::html`, D86 pattern), D95 (DOM owns tree structure, data stays in sgml model structs), D96 (DOMString is `std::u32string`), D97 (WebIDL attributes as member functions), D98 (core structural APIs real, behavior empty), D99 (events as named `qor_signals` members), D100 (first-pass scope). Inherited: D69 (one substantial class per file pair), D78 (`cmakebuild` only), D84 (parse -> model -> emit), D86 (component pattern).
- Sibling root items (later plans, not this one): Core node model; Parse entry point; HTML element family; Event signals on EventTarget; QORTestHTML test app; Deferred interface categories.

Evidence of the pattern to mirror (read 4 Dec 2026):

- `src/components/data/formats/sgml/CMakeLists.txt` is 13 lines: `set(target qor_sgml)`, `add_library(${target} SHARED sgml.cpp)`, includes `cmake/updatebuildnumber.cmake` and `cmake/flags.cmake`, `target_compile_definitions(${target} PRIVATE QOR_SGML qor_pp_ver_major=... minor=... patch=...)`, `target_link_libraries(${target} qor_module qor_error qor_log)`. No `project()` call - `PROJECT_VERSION_*` come from the enclosing scope.
- `sgml/sgml.cpp` stamp TU: license header, `// doc: docs/src/components/data/formats/sgml/sgml.md`, includes `src/configuration/configuration.h`, `#ifdef NDEBUG #include <buildnumber.h> #endif`, `src/qor/module/module.h`, then the module headers; `qor::Module& ThisModule(void)` returns a static `qor::Module("Querysoft Open Runtime: SGML Module", qor_pp_module_ver_string)`.
- `sgml/sgml.h`: guard `QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_SGML`, includes configuration.h, exports via `qor_pp_module_interface(QOR_SGML)`; the macro (`src/configuration/configuration.h:33`) expands to dllexport when the token is a PRIVATE compile definition of the target, dllimport otherwise.
- `qor_signals` target lives at `src/framework/event/signals/CMakeLists.txt` (`set(target qor_signals)`, SHARED, links `qor_module qor_host qor_thread`), so linking it transitively supplies the host/thread cores.
- Nothing consumes `qor_sgml` yet; `qor_html` is its first consumer and links the dll for the `parse`/`parse_sgml`/`emit` facade while including the header-only engine directly.
- json has `purpose.md` in some subfolders (`generator/`, `conversion/`); D86's rule is `purpose.md` per directory.

## Decisions

Choices this plan locks (small, skeleton-local; the load-bearing choices are the parent's D94-D100):

- `CMakeLists.txt` mirrors the sgml 13-line file exactly in shape: no `project()` call, both cmake includes, `PRIVATE QOR_HTML` plus the three `qor_pp_ver_*` definitions, and the parent-locked link list `qor_module qor_error qor_sgml qor_signals`.
- `html.h` is the future public umbrella header: include guard `QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_HTML`, configuration.h include, empty `qor::data::html` namespace, no exports yet - the first `qor_pp_module_interface(QOR_HTML)` export lands with the Parse entry point root item. An export-less MSVC dll yields an empty import library; acceptable because no target links `qor_html` until the QORTestHTML root item.
- `ThisModule` display string: `"Querysoft Open Runtime: HTML Module"`.
- The category directories `model/`, `elements/`, `events/` are created now, each with a one-paragraph `purpose.md` stub, per D86 ("purpose.md per directory") - this also makes the directories exist in git before any class lands.
- Every new file under `src/` carries the license header and the `// doc: docs/src/components/data/formats/html/...` mirror line per AGENTS.md; the docs themselves need not exist yet.

## Stamp TU html.h and html.cpp

Create `src/components/data/formats/html/html.h` and `html.cpp` following the sgml pair above. `html.h`: guard, `#include "src/configuration/configuration.h"`, `namespace qor { namespace data { namespace html { } } }` empty for now. `html.cpp`: license + doc line, the configuration/buildnumber/module include block, includes `html.h`, then `ThisModule` with the locked string. No sgml or signals includes yet - they arrive with the classes that need them.

## html CMakeLists.txt

Create `src/components/data/formats/html/CMakeLists.txt` as the sgml file with the substitutions: target `qor_html`, source `html.cpp`, token `QOR_HTML`, link list `qor_module qor_error qor_sgml qor_signals`.

## purpose.md set (root plus category stubs)

Create four small files: `html/purpose.md` (what `qor_html` is: the HTML5 DOM API over the qor_sgml engine, one profile - modeled on `sgml/purpose.md`'s 13-line shape), and one-paragraph stubs `html/model/purpose.md` (core node classes), `html/elements/purpose.md` (the HTML*Element family), `html/events/purpose.md` (EventTarget and the signal members).

## add_subdirectory(html) wiring

Edit `src/components/data/formats/CMakeLists.txt` to add `add_subdirectory(html)` after `add_subdirectory(sgml)`.

## Configure and build qor_html in cmakebuild

Gate run (D78): `cmake -S . -B cmakebuild` then `cmake --build cmakebuild --target qor_html --config Debug`. Stop condition: exit 0 and `cmakebuild/src/components/data/formats/html/Debug/qor_html.dll` exists. No test app links it yet; that is the QORTestHTML root item.
