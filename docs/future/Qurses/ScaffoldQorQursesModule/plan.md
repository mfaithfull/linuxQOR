---
Type: Plan
Title: "Scaffold the qor_qurses module"
Parent: ../plan.md
Level: 1
Cursor: 7
Items:
  - Title: Inventory the core sources and adaptation markers
    Status: Atomic
    Content:
  - Title: Copy the core into the module tree
    Status: Atomic
    Content:
  - Title: Run the mechanical conformance pass
    Status: Atomic
    Content:
  - Title: Redesign the platform seam
    Status: Atomic
    Content:
  - Title: Stand up the feature class and module registration
    Status: Atomic
    Content:
  - Title: Write the public-surface contract docs
    Status: Atomic
    Content:
  - Title: Wire CMake and build qor_qurses green
    Status: Atomic
    Content:
---

## Goal

The portable qurses core lives in `src/framework/ui/qurses` as the `qor_qurses` SHARED module:
conformant sources, an injected-platform seam, and the `qor::ui::Qurses` feature class building
green.

## Resume

Cursor 7 (== item count): the plan is fully executed. Item 0 `Inventory the core sources and adaptation markers` verified
(census: claimed = 53 of 53 files). Item 1 `Copy the core into the module tree` done (52 files under
`src/framework/ui/qurses`; `export.h` dispositioned by item 2). Item 2 `Run the mechanical
conformance pass` done (census clean - zero stale markers, every file carries its license + `// doc:`
header; 41/41 conformed TUs compile clean under MSVC x64). Item 3 `Redesign the platform seam` done
(`create_platform` count 0, `SetPlatform` in `core/screen.h`; `exit(8)` now throws `qor::Serious`;
`ensure_platform()` accounts for the injected-null case; TUs compile clean). Item 4 `Stand up the
feature class and module registration` done (`qursesfeature.h` declares `qor::ui::Qurses :
app::IFeature` with `Setup()/Shutdown()`, the `HasResize`/`HasColor`/`HasClipboard`/`HasWide`
capability queries, the `ImplementsQurses()` marker declaration and the GUID + ExternalFactory
declarations; `qursesfeature.cpp` drives the base lifecycle over the seam - `Setup()` runs
`Screen::InitScr()`, throwing `qor::Serious` when no platform is injected, `Shutdown()` ends the
screen only while alive; `qor_qurses.cpp` provides `ThisModule()`; `purpose.md` added; both new TUs
pass an MSVC `/Zs` syntax check). Item 5 `Write the public-surface contract docs` done (five contract docs present
under `docs/src/framework/ui/qurses/` - `qurses.md`, `core/platform.md`,
`core/screen.md`, `core/window.md`, `qursesfeature.md` - mirroring the `// doc:`
link comments; seam and lifecycle decisions recorded per `docs/src/README.md`; no
code metrics). Item 6 `Wire CMake and build qor_qurses green` done (`src/framework/ui/qurses/
CMakeLists.txt` written mirroring `qor_terminal` - SHARED, `QOR_QURSES` private define + version
defines, `updatebuildnumber.cmake` + `flags.cmake`, 43 TUs = `qor_qurses.cpp` + `qursesfeature.cpp`
+ the 41 core `.cpp`; links resolved to `qor_module qor_error qor_injection` - `qor::Module` from
`qor_module`, `qor::Serious` from `qor_error`, the factory/type-registry surface from
`qor_injection`; `add_subdirectory(qurses)` added to `src/framework/ui/CMakeLists.txt`; configure
and build both exit 0 with `qor_qurses.dll` produced under `cmakebuild/.../Debug`). The child plan
is terminal and complete; the parent resumes at item 1 `Scaffold the winqor_qurses Windows
backend`.

## Context

Inherited from the parent `docs/future/Qurses/plan.md`:

- Parent goal: the prepared C++ qurses library lives in QOR as three modules with a
  `qor::ui::Qurses` feature class, ported tests, and the terminal example running testcurs
  content.
- Parent locked decisions: target/folder names (`qor_qurses` / `winqor_qurses` /
  `linqor_qurses`); `qor::ui::Qurses : app::IFeature` mirrors `qor::ui::Terminal` with
  `TypeRegEntry` backend registration; the abstract interface is the existing `qurses::Platform`;
  the `create_platform` factory becomes injection (`Screen::SetPlatform`, backend installs its
  platform in `Setup()`); namespace mirroring - the portable core is re-homed to
  `qor::ui::qurses` (this supersedes the earlier "keep namespace `qurses`" deviation);
  `ImplementsQurses()` is declared here (`qursesfeature.h`, mirroring `terminal.h:20`) and defined
  by each backend via `qor_pp_module_provide` (mirroring `termcon.cpp:17`); `exit(8)` becomes a
  thrown `qor::Serious`; `PDC_LOG` is removed, not replicated; the stale `#define PDCURSES 1`
  (`qurses.h:4`) is stripped here; `extern "C"` trampolines kept initially; contract docs carry
  `// doc:` links per `memory-bank/codingConventions.md` and obey `docs/src/README.md` (no line
  numbers/counts).
- Sibling titles: winqor_qurses Windows backend, linqor_qurses X11 backend, test suite port,
  terminal example adaptation, end-to-end verification.

Source facts this plan consumes (verified by item 0 at execution):

- Source list: `QURSES_SOURCES`, `C:\RAID0\Develop\PDCurses\CMakeLists.txt:51-104` - 41 core
  `.cpp` (lines 52-92) plus `qurses.h`, `chtype.h`, `keys.h`, `mouse.h`, `acs.h`, `version.h`,
  `export.h`, `core/internal.h`, `core/platform.h`, `core/screen.h`, `core/window.h`,
  `core/panel.h` (lines 93-104).
- Seam sites: `create_platform` declared `qurses/core/internal.h:552`, called
  `qurses/core/initscr.cpp:57` (inside the `if (!s.platform_)` guard at `:56`); `Screen::platform_`
  member `screen.h:623`; backend friend declarations `screen.h:626-627` (`Window` friend `:625`);
  `exit(8)` failure path `initscr.cpp:62`; `platform()`/`ensure_platform()` accessors
  `screen.h:372-373`; XCURSES `pdc_set_args` declaration `internal.h:554-558` (the declaration is
  at `:557`, under `#ifdef XCURSES`).
- Markers to conform: `QURSES_API` (`qurses/export.h`), `QURSES_*` include guards, `extern "C"`
  trampolines, `PDC_LOG` (defined `internal.h:479-483`, empty fallback `:482`) and the separate
  empty `QURSES_LOG(x)` (`internal.h:562`), C4251 pragma (`screen.h:37-40`), `qurses/...` include
  paths, and the stale `#define PDCURSES 1` (`qurses.h:4`).
- QOR patterns: module CMakeLists + `QOR_<MODULE>` define (`src/framework/ui/terminal/
  CMakeLists.txt`), `ThisModule` + `Library` (`qor_terminal.cpp`), feature class + GUID +
  factory (`terminal.h:30,78-80`) + `ImplementsTerminal()` declaration (`terminal.h:20`),
  src-root-relative includes resolved by `include_directories(${CMAKE_CURRENT_SOURCE_DIR})`
  (`CMakeLists.txt:4`).

## Inventory the core sources and adaptation markers

One scripted census over `C:\RAID0\Develop\PDCurses`: read `QURSES_SOURCES` from
`CMakeLists.txt:51-104` and compare against the files on disk under `qurses/` (41 core `.cpp` +
12 headers); count the adaptation markers across the core - `QURSES_API` uses, `extern "C"`
trampolines, `QURSES_*` include guards, `create_platform` references, C4251 pragmas, `exit()`
calls, the XCURSES `pdc_set_args` declaration, `PDC_LOG`/`QURSES_LOG` definitions, and the
`#define PDCURSES 1` in `qurses.h`. The instrument prints `claimed = N of N` over the source list
and a marker count per category. This item is the verification leaf for items 2-4: it checks their
inputs so those leaves do not pay for discovery. Stop condition: the instrument line printing the
source count and the marker counts.

## Copy the core into the module tree

One scripted copy of the verified inventory (41 core `.cpp` + the 12 headers, `core/` subfolder
preserved) from `C:\RAID0\Develop\PDCurses\qurses` into `src/framework/ui/qurses`, including
`export.h` (dispositioned by the next item once `QURSES_API` is fully replaced). No edits in this
leaf - copy only, so the pass stays one kind over one collection. Inputs: item 0's verified file
list. Stop condition: a file-count census over `src/framework/ui/qurses` printing `claimed = N of
N` against the inventory count.

## Run the mechanical conformance pass

One scripted pass over the copied collection, enumerated by item 0's census, applying: the license
header (`// Copyright Querysoft Limited 2008 - Present` + `// SPDX-License-Identifier: BSL-1.0`,
with the original PDCurses attribution kept after it per codingConventions), `QOR_PP_H_` include
guards derived from the source path with closing `#endif` comments, `"src/configuration/configuration.h"`
as the first include in every `.cpp`, include paths rewritten `qurses/...` ->
`src/framework/ui/qurses/...` (src-root-relative), `QURSES_API` -> `qor_pp_module_interface(QOR_QURSES)`
on class and function markers, `// doc:` link comments after each license header pointing at
`docs/src/framework/ui/qurses/<name>.md`, deletion of `export.h` once no `QURSES_API` reference
remains, and deletion of the stale `#define PDCURSES 1` (`qurses.h:4`) so neither `PDCURSES` nor
`XCURSES` survives into QOR. Namespace `qurses` is re-homed to `qor::ui::qurses` (parent mirroring
decision), with closing brackets commented `// qor::ui::qurses`. This leaf is compile-gated (parent
decision): after the grep census, a compile smoke-check of the conformed sources (a scratch build
of the copied TUs is acceptable; full CMake wiring is item 6) confirms the namespace re-home did
not break compilation. Stop condition: a grep census printing zero stale markers (`QURSES_API`,
`QURSES_` guards, non-src-root includes, files missing the license header, `PDCURSES` define) AND
the conformed sources compiling clean.

## Redesign the platform seam

Edits over four enumerated core files: `core/screen.h` (drop the `create_platform` coupling and
the backend forward declarations at `:17-18`, add `SetPlatform`, keep the friend declarations for
`Window`), `core/initscr.cpp` (replace the `create_platform(s)` call at `:57` with the
injected-platform requirement, convert the `exit(8)` failure at `:62` into a thrown `qor::Serious`
the feature reports via its `Setup()` - parent decision), `core/internal.h` (drop the
`create_platform` declaration at `:552` and the XCURSES `pdc_set_args` declaration at
`:554-558` - the X11 backend owns that hook in its own module), `core/screen.cpp` (the
`platform()`/`ensure_platform()` accessors at `screen.h:372-373` read the injected pointer, and
`ensure_platform()` accounts for the injected-null case). One action - factory out, injection in -
over the enumerated units; inputs verified by item 0's seam census and item 1's copy. Stop
condition: a grep printing `create_platform` count 0 across `src/framework/ui/qurses` and
`SetPlatform` present in `core/screen.h`.

## Stand up the feature class and module registration

Three named new files, one action: `qursesfeature.h` declaring `qor::ui::Qurses : app::IFeature`
with `Setup()/Shutdown()`, the `ImplementsQurses()` module marker declaration
(`bool qor_pp_module_interface(QOR_QURSES) ImplementsQurses();`, mirroring `terminal.h:20` - the
framework declares but does not define it; each backend defines it via `qor_pp_module_provide`,
mirroring `termcon.cpp:17`), the runtime capability queries the testcurs port gates on
(`HasResize()`/`HasColor()`/`HasClipboard()`/`HasWide()`), and the GUID + factory declaration
mirroring `terminal.h:78-80`, plus its `.cpp`; `qor_qurses.cpp` with `ThisModule()` and the
file-static `Library` singleton mirroring `qor_terminal.cpp`; and `purpose.md` for the new folder
(rule of 7 / every folder needs one). The feature's `Setup()` is the injection point the backend's
concrete class overrides; the base implementation reports an error when no platform was installed.
Stop condition: a re-read printing the three files present and the `Qurses` class marker +
`ImplementsQurses()` declaration in `qursesfeature.h`.

## Write the public-surface contract docs

Five enumerated docs under `docs/src/framework/ui/qurses/`: `qurses.md` (umbrella header),
`platform.md` (the abstract interface backends derive from), `screen.md` (singleton lifecycle +
injected platform), `window.md` (window model), `qursesfeature.md` (the feature class contract,
including the capability queries). They mirror the `// doc:` link comments added by the conformance
pass and record the seam and lifecycle decisions, per `docs/src/README.md` (contract docs express
intent/guarantees/decisions and must NOT contain line numbers, line counts, or function counts).
One kind (write doc) over five units, within the leaf budget. Inputs: the link comments verified by
the previous item's census. Stop condition: a re-read printing five doc files present.

## Wire CMake and build qor_qurses green

Two CMake edits plus the build gate: write `src/framework/ui/qurses/CMakeLists.txt` mirroring
`src/framework/ui/terminal/CMakeLists.txt` (SHARED, `QOR_QURSES` private define + version defines,
`updatebuildnumber.cmake` + `flags.cmake` includes, sources = the copied tree, link list resolved
for the `app::IFeature` dependency - mirror `qor_terminal`'s links and add whatever provides
`qor::app::IFeature`, e.g. `qor_role`), and add `add_subdirectory(qurses)` to
`src/framework/ui/CMakeLists.txt`. Regenerate with `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug`
(D78, never `build/`) and build the single `qor_qurses` target. (The conformance compile smoke-check
was item 2; this leaf is the full target build.) Stop condition: configure and build both exit 0
with the `qor_qurses` target produced.