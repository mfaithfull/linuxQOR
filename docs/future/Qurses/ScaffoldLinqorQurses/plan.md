---
Type: Plan
Title: "Scaffold the linqor_qurses X11 backend"
Parent: ../plan.md
Level: 1
Cursor: 7
Items:
  - Title: Inventory the x11 sources and adaptation markers
    Status: Atomic
    Content:
  - Title: Copy the x11 sources into the module tree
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
  - Title: Wire CMake for the Linux build
    Status: Atomic
    Content:
---

## Goal

The X11 backend lives in `src/platform/os/linux/ui/x/qurses` as the `linqor_qurses` SHARED
module: the conformed `x11` sources (including the C scrollbar widget), an injected-platform
seam, and the concrete `qor::ui::lin::x::Qurses` feature class, wired to build green against
`qor_qurses` on the Linux workspace.

## Resume

Cursor 7 (== item count): the plan is fully executed. Item 0 `Inventory the x11 sources and
adaptation markers` verified (census: claimed = 13 of 13 sources; markers tallied across the
backend). Item 1 `Copy the x11 sources into the module tree` done (13 files under
`src/platform/os/linux/ui/x/qurses`). Item 2 `Run the mechanical conformance pass` done (census
clean — zero stale `QURSES_API` / `PDC_LOG` / `create_platform` / `qurses/`-includes / leftover
`using namespace qurses;`; every file carries its license + `// doc:` header; namespaces re-homed
to `qor::ui::qurses` and `qor::ui::lin::x::qurses`). Item 3 `Reshape the platform seam for
injection` done (`create_platform` count 0; the `X11Platform` constructor only binds the screen,
installation moves to the concrete feature). Item 4 `Stand up the concrete feature class and module
registration` done (`qursesx11.h`/`.cpp` declare `qor::ui::lin::x::Qurses : qor::ui::Qurses`;
`linqor_qurses.cpp` registers `TypeRegEntry<qor::ui::lin::x::Qurses, qor::ui::Qurses>`;
`qor_pp_module_provide(QOR_LINQURSES, Qurses)` defines `ImplementsQurses()`; `purpose.md` added).
Item 5 `Write the backend contract docs` done (`linqurses.md`, `x11_platform.md`, `pdcx11.md`,
`qursesx11.md` under `docs/src/platform/os/linux/ui/x/qurses/`). Item 6 `Wire CMake for the Linux
build` done (the `linqor_qurses` SHARED target is wired, `add_subdirectory(qurses)` is registered
in `src/platform/os/linux/ui/x/CMakeLists.txt`; configure and build are Linux-workspace-bound per
the parent's Decisions).

Deviations and decisions taken while executing:

- The `qor_pp_module_provide(QOR_LINQURSES, Qurses)` line sits in `qursesx11.cpp` (the feature
  implementation TU), not `linqor_qurses.cpp`, matching the `termcon.cpp` / `winq_terminal.cpp`
  precedent the item cites; `linqor_qurses.cpp` carries only `ThisModule`.
- `X11Platform` takes a `Screen*` (still storing a `Screen&`) and the feature passes `&screen`:
  the `new_ref` factory chain decays reference arguments to rvalues, so a `Screen&` parameter cannot
  bind. Pointers are the established `new_ref` idiom across the tree.
- Resolving the `pdcsetsc.cpp` write to `Screen::colors_` required the public
  `Screen::set_colors(int)` setter already added during the wincon leg (`core/screen.h` /
  `core/screen.cpp`), mirroring the existing `set_color_started` / `set_line_color` setters.
- The item-5 doc name `x11platform.md` is corrected to `x11_platform.md` to match the `// doc:`
  link comments the conformance pass added.
- The CMake link list uses the wincon `winqor_qurses` infrastructure set (`qor_module`,
  `qor_host`, `qor_current`, `qor_injection`, `qor_error`, `qor_issue`, `qor_qurses`) plus the
  X11 deps (`X11` + Xt/Xmu/Xpm via `find_package(X11)`, Xaw via `find_library`), not the xlib
  link set (which is narrower). The `qor_injection` link is needed for the type registration.
- The `pdcx11.h` include guard had a stale form (`QURSES_X11_PDCX11_H`) that the conformance
  pass's old-guard derivation did not match (the derivation assumed `QURSES_<FILENAME>_H` but the
  actual guard carried an extra folder prefix); fixed manually to
  `QOR_PP_H_OS_LINUX_UI_X_QURSES_PDCX11`.
- The `scrlbox.{c,h}` files were conformed as C (license header prepended, MIT X attribution kept,
  guard renamed, `#endif` comment added; no `configuration.h` include, no namespace re-home).
- Icons (`icon32.xpm`, `icon64.xpm`) were copied from `C:\RAID0\Develop\PDCurses\common\` into
  `src/platform/os/linux/ui/x/qurses/common/` with a `purpose.md`; `pdcscrn.cpp` includes them as
  `"common/icon64.xpm"` resolved via the including file's directory.
- The `x11_platform.h` header needed a `using namespace qor::ui::qurses;` directive added (the
  conformance pass adds it to headers that reference core types).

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
  X11 backend `qor::ui::lin::x::qurses` (the concrete feature class stays `qor::ui::lin::x::Qurses`
  on Linux); backend core-type references are resolved with a using-directive
  (`using namespace qor::ui::qurses;`) while the backend's own namespace is re-homed;
  `ImplementsQurses()` is defined here via `qor_pp_module_provide(QOR_LINQURSES, Qurses)`
  (mirroring `termcon.cpp:17`); `PDC_LOG` is removed, not replicated; `extern "C"` trampolines kept
  initially; contract docs carry `// doc:` links per `memory-bank/codingConventions.md` and obey
  `docs/src/README.md` (no line numbers/counts).
- New dispositions locked this session (user): the X11 build gate is Linux-workspace-bound -
  this child plan wires CMake here (verified only as written/mirroring the xlib precedent), and
  the configure+build+run executes on the Linux workspace, captured by the end-to-end
  verification item's Linux leg; the `pdc_set_args` argc/argv hook is kept in the backend with
  its defaults (argc=1, `"PDCurses"`) and the concrete `Setup()` does not pass real argv - X
  resources still work, command-line resource overrides are dropped for the first port;
  `pdcx11.h` is kept as a conformed module-internal header (mirroring the wincon `pdcwin.h`
  disposition), and `scrlbox.{c,h}` are copied as C, conformed, with the MIT X attribution kept.
- Consequence of the Linux-bound gate (parent decision): this child plan gets no compiler feedback
  on Windows - items 2-6 are verified by inspection/mirroring only, and all compile fallout
  surfaces on the Linux workspace at the end-to-end verification item.
- Sibling titles: scaffold the qor_qurses module (Refined), scaffold the winqor_qurses Windows
  backend (Refined), port the test suite, adapt the terminal example, verify end to end.

Source facts this plan consumes (verified by item 0 at execution):

- Source list: the X11 arm of `C:\RAID0\Develop\PDCurses\CMakeLists.txt:149-161` -
  `pdcdisp.cpp`, `pdckbd.cpp`, `pdcscrn.cpp`, `pdcclip.cpp`, `pdcsetsc.cpp`, `pdcgetsc.cpp`,
  `pdcutil.cpp`, `sb.cpp`, `x11_platform.cpp` (9 `.cpp`), plus `scrlbox.c` (1 C TU) and the
  headers `pdcx11.h`, `scrlbox.h`, `x11_platform.h` (3). `README.md` in the folder is not a
  source. 13 files total; the parent's ~2,517-line figure is approximate and item 0 prints the
  exact census.
- Seam sites: `create_platform` defined `x11_platform.cpp:45-48` (the factory the core injection
  replaces); the `X11Platform` constructor sets `screen.platform_ = this` at
  `x11_platform.cpp:13` via friend access; `X11Platform : Platform` declared
  `x11_platform.h:19` with `QURSES_API`.
- argc/argv hook: `pdc_saved_argc`/`pdc_saved_argv` are accessor function declarations
  `x11_platform.h:12-13`, defined `x11_platform.cpp:29-37` (backed by statics `:20-22`);
  `pdc_set_args` defined `x11_platform.cpp:39-43`; read by `X11Platform::scr_open` at
  `pdcscrn.cpp:517-518` (fed to `XtVaAppInitialize` `:522-523`). The core's `pdc_set_args`
  declaration (`core/internal.h:554-558`, declaration at `:557`, under `#ifdef XCURSES`) is dropped
  by the qor_qurses port; the backend owns the hook. The core's `XInitScr`/`XCursesExit`
  (`core/initscr.cpp:334-352`, `core/screen.h:661-664`, both under `#ifdef XCURSES`) are inert in
  QOR - `XCURSES` is defined nowhere in the tree (only by CMake for the X11 port) - so the concrete
  feature replicates the lifecycle in `Setup()`.
- Markers to conform: `QURSES_API` (1, `x11_platform.h:19`), `QURSES_X11_PLATFORM_H` /
  `QURSES_X11_PDCX11_H` guards, `PDC_LOG` call sites (62 across the seven `pdc*.cpp` plus
  `sb.cpp`; the macro definition lives in core `internal.h:479-483`, handled by the qor_qurses
  port - this pass strips only the backend call sites), `create_platform` references
  (`x11_platform.cpp`), `qurses/...` include paths (`pdcx11.h:6`, `x11_platform.h:4`),
  `namespace qurses` declarations across the backend TUs and headers, and the `using namespace
  qurses;` directives that must point at the core namespace. The `pdcx11.h` extern globals
  (`pdc_color`, `pdc_xic`, `pdc_app_data`, `pdc_app_context`, `pdc_toplevel`, `pdc_drawing`,
  `pdc_normal_gc`, `pdc_cursor_gc`, `pdc_italic_gc`, `pdc_bold_gc`, `pdc_fheight`, `pdc_fwidth`,
  `pdc_fascent`, `pdc_fdescent`, `pdc_wwidth`, `pdc_wheight`, `pdc_blinked_off`,
  `pdc_window_entered`, `pdc_resize_now`, `pdc_vertical_cursor`, `pdc_visible_cursor`) plus the
  `PDC_*` internal-helper declarations (`PDC_display_cursor`, `PDC_blink_cursor`, `PDC_blink_text`,
  `PDC_kb_setup`, `PDC_redraw_cursor`). No `HAVE_NO_INFOEX` (wincon-only). `scrlbox.{c,h}` carry no
  markers (clean C, MIT X License per the folder README and each file's own O'Reilly/X Consortium
  header).
- Link deps: X11 + Xt + Xmu + Xpm + Xaw - `find_package(X11)` at `CMakeLists.txt:229`, Xt/Xmu/Xpm
  are FindX11 result variable checks at `:236-250`, Xaw is `find_library(PDCURSES_XAW_LIB Xaw)` at
  `:254` (guard/error `:255-259`), and the link block is `:287-292`.
- QOR patterns: linux ui module CMakeLists + `QOR_<MODULE>` define
  (`src/platform/os/linux/ui/x/xlib/CMakeLists.txt`), `ThisModule` + `TypeRegEntry` in a
  `linqor_<name>.cpp` registration file (`linqor_termscreen.cpp:44`, `linqor_egl.cpp:44`), the
  plain `X11` link target as the X11 precedent (`xlib/CMakeLists.txt:15`), src-root-relative
  includes resolved by `include_directories(${CMAKE_SOURCE_DIR})`.

## Inventory the x11 sources and adaptation markers

One scripted census over `C:\RAID0\Develop\PDCurses\qurses\x11`: read the X11 source list from
`CMakeLists.txt:149-161` and compare against the files on disk; count the adaptation markers
across the backend - `QURSES_API` uses, `PDC_LOG` call sites, `create_platform` references,
`qurses/...` include paths, `namespace qurses` declarations, the `using namespace qurses;`
directives, the `pdcx11.h` extern globals, and the `pdc_saved_argc`/`pdc_saved_argv`/`pdc_set_args`
hook. Confirm `scrlbox.{c,h}` are marker-free C and carry the MIT X attribution. The instrument
prints `claimed = 13 of 13` over the source list and a marker count per category. This item is the
verification leaf for items 2-4: it checks their inputs so those leaves do not pay for discovery.
Stop condition: the instrument line printing the source count and the marker counts.

## Copy the x11 sources into the module tree

One scripted copy of the verified inventory (the 9 `.cpp` plus `scrlbox.c`, and the headers
`pdcx11.h`, `scrlbox.h`, `x11_platform.h`) from `C:\RAID0\Develop\PDCurses\qurses\x11` into
`src/platform/os/linux/ui/x/qurses`. `README.md` is not copied. No edits in this leaf - copy only,
so the pass stays one kind over one collection. Inputs: item 0's verified file list. Stop
condition: a file-count census over `src/platform/os/linux/ui/x/qurses` printing `claimed = 13 of
13` against the inventory count.

## Run the mechanical conformance pass

One scripted pass over the copied collection, enumerated by item 0's census, applying: the license
header (`// Copyright Querysoft Limited 2008 - Present` + `// SPDX-License-Identifier: BSL-1.0`,
with the original PDCurses attribution kept after it per codingConventions; `scrlbox.{c,h}` keep
their MIT X attribution), `QOR_PP_H_` include guards derived from the source path with closing
`#endif` comments, `"src/configuration/configuration.h"` as the first include in every `.cpp`
(not in `scrlbox.c` - a C TU cannot include the C++ configuration header), include paths rewritten
`qurses/...` -> `src/framework/ui/qurses/...` (src-root-relative) for core headers and local
headers kept relative, `QURSES_API` -> `qor_pp_module_interface(QOR_LINQURSES)` on class and
function markers, `// doc:` link comments after each license header pointing at
`docs/src/platform/os/linux/ui/x/qurses/<name>.md`, namespace re-home `qurses` ->
`qor::ui::lin::x::qurses` for the backend C++ code (closing brackets commented
`// qor::ui::lin::x::qurses`), and removal of every `PDC_LOG` call site (the macro definition lives
in core `internal.h`, handled by the qor_qurses port). Core-type references are resolved with a
using-directive (parent decision): each `using namespace qurses;` becomes `using namespace
qor::ui::qurses;` so unqualified `Platform`/`Screen`/`chtype` resolve against the core namespace,
and any backend header declaring core types adds the directive. `pdcx11.h` is kept as a conformed
module-internal header (Decisions); `scrlbox.{c,h}` are conformed as C (license/guard, no namespace
re-home, no configuration.h). The `pdc_set_args` hook is kept as-is. Stop condition: a grep census
printing zero stale markers (`QURSES_API`, `PDC_LOG`, non-src-root includes, files missing the
license header, leftover `using namespace qurses;`).

## Reshape the platform seam for injection

Edits over the enumerated backend units: `x11_platform.cpp` (drop the `create_platform` factory
definition at `:45-48`; the `X11Platform` constructor no longer sets `screen.platform_` itself -
the concrete feature installs the platform through the core's `Screen::SetPlatform`; the
`pdc_saved_argc`/`pdc_saved_argv`/`pdc_set_args` hook stays with its defaults), and
`x11_platform.h` (drop the factory declaration coupling, keep the `Platform` overrides and the
hook accessors). The concrete `qor::ui::lin::x::Qurses::Setup()` constructs the `X11Platform`,
installs it via `Screen::SetPlatform` before the core init runs. One action - factory out,
injection in - over the enumerated units; inputs verified by item 0's seam census and item 1's
copy. Stop condition: a grep printing `create_platform` count 0 across `src/platform/os/linux/ui/x/
qurses` and `SetPlatform` referenced from the concrete feature's `Setup()`.

## Stand up the concrete feature class and module registration

Three named new files, one action: `qursesx11.h` declaring `qor::ui::lin::x::Qurses :
qor::ui::Qurses` with `Setup()/Shutdown()` overriding the base lifecycle (the concrete class
carries no new GUID - the base `qor::ui::Qurses` GUID + factory declaration in
`qursesfeature.h` serves it, mirroring how `qor::ui::win::Terminal` rides `TerminalGUID` at
`terminal.h:78-80`), plus its `.cpp`; `linqor_qurses.cpp` with `ThisModule()`, the
`TypeRegEntry<qor::ui::lin::x::Qurses, qor::ui::Qurses>` registration mirroring
`linqor_termscreen.cpp:44`, and `qor_pp_module_provide(QOR_LINQURSES, Qurses)` defining
`ImplementsQurses()` (mirroring `termcon.cpp:17` - the framework declares it but does not define
it, so this is what makes the Linux example/test `qor_pp_module_requires(Qurses)` resolve against
the linked backend); and `purpose.md` for the new folder (rule of 7 / every folder needs one). The
concrete `Setup()` is the injection point: it builds the `X11Platform` and installs it before the
core screen init, keeping the `pdc_set_args` hook with its defaults (Decisions); `Shutdown()` frees
the screen (mirroring the inert `XCursesExit`). Stop condition: a re-read printing the three files
present, the `Qurses` class marker in `qursesx11.h`, and the `qor_pp_module_provide(QOR_LINQURSES,
Qurses)` line in `linqor_qurses.cpp`.

## Write the backend contract docs

Enumerated docs under `docs/src/platform/os/linux/ui/x/qurses/`: `linqurses.md` (umbrella header),
`x11platform.md` (the `X11Platform` overrides over `qor::ui::qurses::Platform`), `pdcx11.md` (the
module-internal header and its globals), and `qursesx11.md` (the concrete feature class contract).
They mirror the `// doc:` link comments added by the conformance pass and record the seam and
lifecycle decisions, per `docs/src/README.md` (contract docs express intent/guarantees/decisions
and must NOT contain line numbers, line counts, or function counts). One kind (write doc) over the
enumerated units, within the leaf budget. Inputs: the link comments verified by the previous item's
census. Stop condition: a re-read printing the doc files present.

## Wire CMake for the Linux build

Two CMake edits, wired here; the build gate runs on the Linux workspace (Decisions): write
`src/platform/os/linux/ui/x/qurses/CMakeLists.txt` mirroring
`src/platform/os/linux/ui/x/xlib/CMakeLists.txt` (`set(target linqor_qurses)`, SHARED,
`QOR_LINQURSES` private define + version defines, `updatebuildnumber.cmake` + `flags.cmake`
includes, sources = the copied tree including `scrlbox.c`, link list = the xlib links plus
`qor_qurses` and the X11 deps - `X11` plus Xt/Xmu/Xpm via `find_package(X11)` (`CMakeLists.txt:229`,
result variables `:236-250`) and Xaw via `find_library` (`:254`), per the PDCurses link block
`:287-292`), and add `add_subdirectory(qurses)` to `src/platform/os/linux/ui/x/CMakeLists.txt`. The
linux tree is configured out on Windows (`src/platform/os/CMakeLists.txt:5-8`), so configure+build
is not run here. Stop condition: both CMake files written and mirroring the precedent; the
configure+build+run gate executes on the Linux workspace and is captured by the end-to-end
verification item's Linux leg.