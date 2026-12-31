---
Type: Plan
Title: "Scaffold the winqor_qurses Windows backend"
Parent: ../plan.md
Level: 1
Cursor: 7
Items:
  - Title: Inventory the wincon sources and adaptation markers
    Status: Atomic
    Content:
  - Title: Copy the wincon sources into the module tree
    Status: Atomic
    Content:
  - Title: Run the mechanical conformance pass
    Status: Atomic
    Content:
  - Title: Reshape the platform seam for injection
    Status: Atomic
    Content:
  - Title: Stand up the concrete feature class and module registration
    Status: Atomic
    Content:
  - Title: Write the backend contract docs
    Status: Atomic
    Content:
  - Title: Wire CMake and build winqor_qurses green
    Status: Atomic
    Content:
---

## Goal

The Windows backend lives in `src/platform/os/windows/ui/qurses` as the `winqor_qurses` SHARED
module: the conformed `wincon` sources, an injected-platform seam, and the concrete
`qor::ui::win::Qurses` feature class building green against `qor_qurses`.

## Resume

Cursor 7 (== item count): the plan is fully executed. Item 0 `Inventory the wincon sources and
adaptation markers` verified (census: claimed = 10 of 10 sources; the adaptation markers tallied
across the backend). Item 1 `Copy the wincon sources into the module tree` done (10 files under
`src/platform/os/windows/ui/qurses`). Item 2 `Run the mechanical conformance pass` done (census
clean - zero stale `QURSES_API` / `PDC_LOG` / `HAVE_NO_INFOEX` / `qurses/`-includes / leftover
`using namespace qurses;`; every file carries its license + `// doc:` header; namespaces re-homed to
`qor::ui::qurses` and `qor::ui::win::qurses`). Item 3 `Reshape the platform seam for injection` done
(`create_platform` count 0; the `WinConPlatform` constructor only binds the screen, installation
moves to the concrete feature). Item 4 `Stand up the concrete feature class and module registration`
done (`qurseswin.h`/`.cpp` declare `qor::ui::win::Qurses : qor::ui::Qurses`; `winq_qurses.cpp`
registers `TypeRegEntry<qor::ui::win::Qurses, qor::ui::Qurses>`; `qor_pp_module_provide(QOR_WINQURSES,
Qurses)` defines `ImplementsQurses()`; `purpose.md` added). Item 5 `Write the backend contract docs`
done (`winqurses.md`, `wincon_platform.md`, `pdcwin.md`, `qurseswin.md` under
`docs/src/platform/os/windows/ui/qurses/`). Item 6 `Wire CMake and build winqor_qurses green` done
(the `winqor_qurses` SHARED target is wired, `add_subdirectory(qurses)` is registered in
`src/platform/os/windows/ui/CMakeLists.txt`; configure and build both exit 0 with
`winqor_qurses.dll` produced).

Deviations and decisions taken while executing:

- The `qor_pp_module_provide(QOR_WINQURSES, Qurses)` line sits in `qurseswin.cpp` (the feature
  implementation TU), not `winq_qurses.cpp`, matching the `termcon.cpp` / `winq_terminal.cpp`
  precedent the item cites; `winq_qurses.cpp` carries only `ThisModule`.
- `WinConPlatform` takes a `Screen*` (still storing a `Screen&`) and the feature passes `&screen`:
  the `new_ref` factory chain decays reference arguments to rvalues, so a `Screen&` parameter cannot
  bind. Pointers are the established `new_ref` idiom across the tree.
- Resolving the `pdcsetsc.cpp` write to `Screen::colors_` required a new public
  `Screen::set_colors(int)` setter in the core (`core/screen.h` / `core/screen.cpp`), mirroring the
  existing `set_color_started` / `set_line_color` setters. The core's color comment describes backend
  writes "via the Screen friendship", which does not generalise across backends without hard-coding a
  backend name, so a public setter was used instead.
- The item-5 doc name `winconplatform.md` is corrected to `wincon_platform.md` to match the `// doc:`
  link comments the conformance pass added.
- The CMake link list is the `winqor_terminal` infrastructure set with `qor_terminal` replaced by
  `qor_qurses`, plus `user32 advapi32`. Remaining `C4996` `sprintf`/`getenv` deprecation warnings are
  inherent to the ported PDCurses code and are not treated as build failures.

## Context

Inherited from the parent `docs/future/Qurses/plan.md`:

- Parent goal: the prepared C++ qurses library lives in QOR as three modules with a
  `qor::ui::Qurses` feature class, ported tests, and the terminal example running testcurs
  content.
- Parent locked decisions: target/folder names (`qor_qurses` / `winqor_qurses` /
  `linqor_qurses`); `qor::ui::Qurses : app::IFeature` mirrors `qor::ui::Terminal` with
  `TypeRegEntry` backend registration; the abstract interface is the existing `Platform`
  (re-homed to `qor::ui::qurses::Platform`); the `create_platform` factory becomes injection
  (`Screen::SetPlatform`, the backend's concrete `Qurses` installs its platform in `Setup()`);
  namespace mirroring - portable core `qor::ui::qurses`, Windows backend `qor::ui::win::qurses`,
  X11 backend `qor::ui::lin::x::qurses` (the concrete feature class stays `qor::ui::win::Qurses`,
  mirroring `qor::ui::win::Terminal`); backend core-type references are resolved with a
  using-directive (`using namespace qor::ui::qurses;`) while the backend's own namespace is
  re-homed; `ImplementsQurses()` is defined here via `qor_pp_module_provide(QOR_WINQURSES, Qurses)`
  (mirroring `termcon.cpp:17`); `PDC_LOG` is removed, not replicated; `extern "C"` trampolines kept
  initially (the wincon sources carry none); the Windows backend keeps direct Win32 calls in the
  first port and links user32 + advapi32; contract docs carry `// doc:` links per
  `memory-bank/codingConventions.md` and obey `docs/src/README.md` (no line numbers/counts).
- New dispositions locked this session (user): the `HAVE_NO_INFOEX` fallback arm in
  `pdcscrn.cpp:81` is dropped (QOR is x64/modern-Windows only per D17, so the Ex functions bind
  statically from the SDK); `pdcwin.h` is kept as a module-internal header (conformed), not folded
  into `wincon_platform.h` and not split.
- Sibling titles: scaffold the qor_qurses module (Refined), scaffold the linqor_qurses X11
  backend, port the test suite, adapt the terminal example, verify end to end.

Source facts this plan consumes (verified by item 0 at execution):

- Source list: the WINCON arm of `C:\RAID0\Develop\PDCurses\CMakeLists.txt:139-148` -
  `pdcdisp.cpp`, `pdckbd.cpp`, `pdcscrn.cpp`, `pdcclip.cpp`, `pdcsetsc.cpp`, `pdcgetsc.cpp`,
  `pdcutil.cpp`, `wincon_platform.cpp` (8 `.cpp`), plus `pdcwin.h` and `wincon_platform.h`.
  `README.md` in the folder is not a source.
- Seam sites: `create_platform` defined `wincon_platform.cpp:19-22` (the factory the core
  injection replaces); the `WinConPlatform` constructor sets `screen.platform_ = this` at
  `wincon_platform.cpp:13` via friend access; `WinConPlatform : Platform` declared
  `wincon_platform.h:9` with `QURSES_API`.
- Markers to conform: `QURSES_API` (`wincon_platform.h:9`), `QURSES_WINCON_PLATFORM_H` guard,
  `PDC_LOG` call sites (22 across the seven `pdc*.cpp`; the macro definition lives in core
  `internal.h:479-483`, handled by the qor_qurses port - this pass strips only the backend call
  sites), `HAVE_NO_INFOEX` arm (`pdcscrn.cpp:81`, dropped this session), `qurses/...` include paths
  (`pdcwin.h:14`, `wincon_platform.h:4-5`), `namespace qurses` (`wincon_platform.h:7`,
  `wincon_platform.cpp:5,18`), and the `using namespace qurses;` directives (`pdcdisp.cpp:13`,
  `wincon_platform.cpp:5`) that must point at the core namespace. The `pdcwin.h` extern globals
  (`pdc_color`, `pdc_con_out`, `pdc_con_in`, `pdc_quick_edit`, `pdc_last_blink`, `pdc_curstoreal`,
  `pdc_curstoansi`, `pdc_oldf`, `pdc_oldb`, `pdc_oldu`, `pdc_conemu`, `pdc_wt`, `pdc_ansi`).
- Link deps: user32 + advapi32 (`CMakeLists.txt:126`).
- QOR patterns: module CMakeLists + `QOR_<MODULE>` define (`src/platform/os/windows/ui/terminal/
  CMakeLists.txt`), `ThisModule` + `TypeRegEntry` (`winq_terminal.cpp:22`), `ImplementsTerminal()`
  defined via `qor_pp_module_provide(QOR_WINTERMINAL, Terminal)` (`termcon.cpp:17`), concrete
  feature class `qor::ui::win::Terminal : qor::ui::Terminal` (`termcon.h:13`), src-root-relative
  includes resolved by `include_directories(${CMAKE_SOURCE_DIR})`.

## Inventory the wincon sources and adaptation markers

One scripted census over `C:\RAID0\Develop\PDCurses\qurses\wincon`: read the WINCON source list
from `CMakeLists.txt:139-148` and compare against the files on disk; count the adaptation markers
across the backend - `QURSES_API` uses, `PDC_LOG` call sites, the `HAVE_NO_INFOEX` arm,
`create_platform` references, `qurses/...` include paths, `namespace qurses` declarations, the
`using namespace qurses;` directives, and the `pdcwin.h` extern globals. The instrument prints
`claimed = N of N` over the source list and a marker count per category. This item is the
verification leaf for items 2-4: it checks their inputs so those leaves do not pay for discovery.
Stop condition: the instrument line printing the source count and the marker counts.

## Copy the wincon sources into the module tree

One scripted copy of the verified inventory (the 8 `.cpp` plus `pdcwin.h` and
`wincon_platform.h`) from `C:\RAID0\Develop\PDCurses\qurses\wincon` into
`src/platform/os/windows/ui/qurses`. No edits in this leaf - copy only, so the pass stays one kind
over one collection. Inputs: item 0's verified file list. Stop condition: a file-count census over
`src/platform/os/windows/ui/qurses` printing `claimed = N of N` against the inventory count.

## Run the mechanical conformance pass

One scripted pass over the copied collection, enumerated by item 0's census, applying: the license
header (`// Copyright Querysoft Limited 2008 - Present` + `// SPDX-License-Identifier: BSL-1.0`,
with the original PDCurses attribution kept after it per codingConventions), `QOR_PP_H_` include
guards derived from the source path with closing `#endif` comments, `"src/configuration/configuration.h"`
as the first include in every `.cpp`, include paths rewritten `qurses/...` ->
`src/framework/ui/qurses/...` (src-root-relative) for core headers and local headers kept relative,
`QURSES_API` -> `qor_pp_module_interface(QOR_WINQURSES)` on class and function markers, `// doc:`
link comments after each license header pointing at
`docs/src/platform/os/windows/ui/qurses/<name>.md`, namespace re-home `qurses` ->
`qor::ui::win::qurses` for the backend's own code (closing brackets commented
`// qor::ui::win::qurses`), and removal of every `PDC_LOG` call site (the macro definition lives in
core `internal.h`, handled by the qor_qurses port). Core-type references are resolved with a
using-directive (parent decision): each `using namespace qurses;` becomes `using namespace
qor::ui::qurses;` so unqualified `Platform`/`Screen`/`chtype`/`attr_t` resolve against the core
namespace, and any backend header declaring core types adds the directive. The `HAVE_NO_INFOEX`
arm in `pdcscrn.cpp` is deleted so the Ex functions bind statically. `pdcwin.h` is kept as a
conformed module-internal header. Stop condition: a grep census printing zero stale markers
(`QURSES_API`, `PDC_LOG`, `HAVE_NO_INFOEX`, non-src-root includes, files missing the license
header, leftover `using namespace qurses;`).

## Reshape the platform seam for injection

Edits over the enumerated backend units: `wincon_platform.cpp` (drop the `create_platform` factory
definition at `:19-22`; the `WinConPlatform` constructor no longer sets `screen.platform_` itself -
the concrete feature installs the platform through the core's `Screen::SetPlatform`),
`wincon_platform.h` (drop the factory declaration coupling, keep the `Platform` overrides), and the
concrete `qor::ui::win::Qurses::Setup()` (construct the `WinConPlatform`, install it via
`Screen::SetPlatform` before the core init runs). One action - factory out, injection in - over the
enumerated units; inputs verified by item 0's seam census and item 1's copy. Stop condition: a grep
printing `create_platform` count 0 across `src/platform/os/windows/ui/qurses` and `SetPlatform`
referenced from the concrete feature's `Setup()`.

## Stand up the concrete feature class and module registration

Three named new files, one action: `qurseswin.h` declaring `qor::ui::win::Qurses : qor::ui::Qurses`
with `Setup()/Shutdown()` overriding the base lifecycle (the concrete class carries no new GUID -
the base `qor::ui::Qurses` GUID + factory declaration in `qursesfeature.h` serves it, mirroring how
`qor::ui::win::Terminal` rides `TerminalGUID` at `terminal.h:78-80`), plus its `.cpp`;
`winq_qurses.cpp` with `ThisModule()`, the `TypeRegEntry<qor::ui::win::Qurses, qor::ui::Qurses>`
registration mirroring `winq_terminal.cpp:22`, and `qor_pp_module_provide(QOR_WINQURSES, Qurses)`
defining `ImplementsQurses()` (mirroring `termcon.cpp:17` - the framework declares it but does not
define it, so this is what makes the example/test `qor_pp_module_requires(Qurses)` resolve against
the linked backend); and `purpose.md` for the new folder (rule of 7 / every folder needs one). The
concrete `Setup()` is the injection point: it builds the `WinConPlatform` and installs it before the
core screen init. Stop condition: a re-read printing the three files present, the `Qurses` class
marker in `qurseswin.h`, and the `qor_pp_module_provide(QOR_WINQURSES, Qurses)` line in
`winq_qurses.cpp`.

## Write the backend contract docs

Enumerated docs under `docs/src/platform/os/windows/ui/qurses/`: `winqurses.md` (umbrella header),
`winconplatform.md` (the `WinConPlatform` overrides over `qor::ui::qurses::Platform`), `pdcwin.md`
(the module-internal header and its globals), and `qurseswin.md` (the concrete feature class
contract). They mirror the `// doc:` link comments added by the conformance pass and record the seam
and lifecycle decisions, per `docs/src/README.md` (contract docs express intent/guarantees/decisions
and must NOT contain line numbers, line counts, or function counts). One kind (write doc) over the
enumerated units, within the leaf budget. Inputs: the link comments verified by the previous item's
census. Stop condition: a re-read printing the doc files present.

## Wire CMake and build winqor_qurses green

Two CMake edits plus the build gate: write `src/platform/os/windows/ui/qurses/CMakeLists.txt`
mirroring `src/platform/os/windows/ui/terminal/CMakeLists.txt` (SHARED, `QOR_WINQURSES` private
define + version defines, `updatebuildnumber.cmake` + `flags.cmake` includes, sources = the copied
tree, link list = the winqor_terminal links plus `qor_qurses` and `user32 advapi32`), and add
`add_subdirectory(qurses)` to `src/platform/os/windows/ui/CMakeLists.txt`. Regenerate with
`cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug` (D78, never `build/`) and build the single
`winqor_qurses` target. Stop condition: configure and build both exit 0 with the `winqor_qurses`
target produced.