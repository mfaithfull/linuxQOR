---
Type: Plan
Title: "Port the qurses curses library into three QOR modules"
Parent:
Level: 0
Cursor: 5
Items:
  - Title: Scaffold the qor_qurses module
    Status: Refined
    Content: ./ScaffoldQorQursesModule/plan.md
  - Title: Scaffold the winqor_qurses Windows backend
    Status: Refined
    Content: ./ScaffoldWinqorQurses/plan.md
  - Title: Scaffold the linqor_qurses X11 backend
    Status: Refined
    Content: ./ScaffoldLinqorQurses/plan.md
  - Title: Port the qurses test suite
    Status: Refined
    Content: ./PortQursesTestSuite/plan.md
  - Title: Adapt the terminal example to Qurses
    Status: Refined
    Content: ./AdaptTerminalToQurses/plan.md
  - Title: Verify end to end
    Status: Atomic
    Content:
---

## Goal

The prepared C++ qurses library (derived from PDCurses, at C:\RAID0\Develop\PDCurses) lives in
QOR as three modules - portable `qor_qurses` under `src/framework/ui/qurses`, Windows backend
`winqor_qurses` under `src/platform/os/windows/ui/qurses`, X11 backend `linqor_qurses` under
`src/platform/os/linux/ui/x/qurses` - with a `qor::ui::Qurses` feature class driving the screen
lifecycle, a ported test suite, and the `examples/intermediate/terminal` example running the
testcurs demo content through the new feature.

## Resume

Item 0 `Scaffold the qor_qurses module` is `Refined`; its child plan
`./ScaffoldQorQursesModule/plan.md` is terminal (all items Atomic) and is now fully executed -
Cursor 7 == item count, `qor_qurses` builds green on Windows. Item 1
`Scaffold the winqor_qurses Windows backend` is `Refined`; its child plan
`./ScaffoldWinqorQurses/plan.md` is terminal (all items Atomic) and is now fully executed -
Cursor 7 == item count, `winqor_qurses` builds green on Windows. Item 2
`Scaffold the linqor_qurses X11 backend` is `Refined`; its child plan
`./ScaffoldLinqorQurses/plan.md` is terminal (all items Atomic) and is now fully executed -
Cursor 7 == item count, the `linqor_qurses` module is wired for the Linux build (the build gate
runs on the Linux workspace). Item 3 `Port the qurses test suite` is `Refined`; its child plan
`./PortQursesTestSuite/plan.md` is now fully executed - Cursor 7 == item count, `QORTestQurses`
builds and runs green on Windows ([OK](24/24), exit 0). The parent resumes at item 5. Item 4 `Adapt the terminal example to Qurses` is `Refined`; its child
plan `./AdaptTerminalToQurses/plan.md` is terminal (all items Atomic) and is now fully executed -
Cursor 5 == item count, `termapp` builds green on Windows and the manual run is confirmed. Item 5
`Verify end to end` is `Atomic` (a build/test gate run; its inputs are the prior items' build
gates); its Windows leg (build qor_qurses/winqor_qurses/QORTestQurses/termapp, run QORTestQurses)
runs here, and its Linux leg (`linqor_qurses` + X11 tests) runs on the Linux workspace. The root tree is terminal - no item needs refinement. Work proceeds via the Handoff below.

## Context

Source tree (C:\RAID0\Develop\PDCurses, prepared conversion, docs/CPP_PLAN1-7.md):

- `qurses/` core: 41 `.cpp` + 12 headers (`qurses.h`, `chtype.h`, `keys.h`, `mouse.h`, `acs.h`,
  `version.h`, `export.h`, `core/internal.h`, `core/platform.h`, `core/screen.h`,
  `core/window.h`, `core/panel.h`), ~9,100 lines. Source list is `QURSES_SOURCES` at
  `CMakeLists.txt:51-104` (the `.cpp` entries are lines 52-92; the 12 headers are 93-104).
- The abstract interface is `qurses::Platform` (`qurses/core/platform.h:9`); the singleton
  screen state is `Screen::InitScr()/Get()` (`qurses/core/screen.h:44-45`, member `platform_`
  at `:623`, backend friend declarations at `:626-627`, `Window` friend at `:625`). `XInitScr`
  is the XCURSES free function (`initscr.cpp:337-344`, inert - `XCURSES` is defined nowhere in
  the tree, only by CMake for the X11 port).
- The one cross-module problem: `create_platform(Screen&)` (`qurses/core/internal.h:552`) is
  declared by the core but defined by each backend (`wincon/wincon_platform.cpp:19-22`,
  `x11/x11_platform.cpp:45-48`; their constructors set `screen.platform_ = this` at `:13` via
  friend access), and `Screen::InitScr` calls it at `initscr.cpp:57` (inside the
  `if (!s.platform_)` guard at `:56`). Across QOR DLL boundaries the core cannot link the
  backend's definition - the factory becomes injection (Decisions).
- Backends: `qurses/wincon` 8 `.cpp` + `pdcwin.h` + `wincon_platform.{h,cpp}`, ~1,726 lines,
  links user32/advapi32 (`CMakeLists.txt:126`); `qurses/x11` 9 `.cpp` + `scrlbox.c` +
  `pdcx11.h` + `scrlbox.h` + `x11_platform.{h,cpp}`, ~2,517 lines, needs X11 + Xt + Xmu + Xpm +
  Xaw (`find_package(X11)` at `CMakeLists.txt:229`; Xt/Xmu/Xpm are FindX11 result variable
  checks at `:236-250`; Xaw is `find_library` at `:254`; the link block is `:287-292`).
- Tests: 7 files, 1,092 lines total (the per-file figures below sum to 1,092) - headless
  (`smoke_headless.cpp` 142 with a `NullPlatform` double at `:49-79`, `wide_unify` 83,
  `core_conversion` 210, `api_surface` 285, `backend_platform` 77) and console
  (`smoke_console` 109, `core_conversion_console` 186, Windows-only in the PDCurses CMake).
  Each file has one `int main()` and a `CHECK(cond)` macro; the raw `CHECK(` grep count per file
  includes that file's own `#define CHECK` line, so actual call sites are one less per file
  (252 call sites vs 259 matches).
- Demo: `demos/testcurs.cpp`, 1,460 lines, an interactive menu over intro/pad/resize/scroll/
  input/output/ACS/attrib/color/clipboard/wide tests. `HAVE_WIDE` is unconditional at `:29`;
  `HAVE_RESIZE` (`:52-56`) is gated on `PDCURSES && !XCURSES`, `HAVE_COLOR` (`:58-62`) on
  `A_COLOR`, `HAVE_CLIPBOARD` (`:64-68`) on `PDCURSES` (Decisions re-home this). The screen is
  taken as `qurses::Screen::Get()` then `screen.StdScr()` (`:143`, `:161`); the literal
  `Screen::Get().StdScr()` chain is in `initscr.cpp:343`.

QOR side:

- Feature pattern: `qor::ui::Terminal : app::IFeature` (`src/framework/ui/terminal/terminal.h:30`,
  factory + GUID at `:78-80`); Windows backend `qor::ui::win::Terminal : qor::ui::Terminal`
  (`src/platform/os/windows/ui/terminal/termcon.h:13`) registered with
  `TypeRegEntry<qor::ui::win::Terminal, qor::ui::Terminal>` in `winq_terminal.cpp:22`; the
  example forces it with `qor_pp_module_requires(Terminal)` and `IRole::AddFeature<Terminal>()`
  (`examples/intermediate/terminal/termapprole.cpp:19,54`).
- The requires/provide pairing (load-bearing, previously undocumented in the plan):
  `qor_pp_module_requires(_X)` (`src/configuration/configuration.h:35`) expands to
  `bool requires_X = qor::Implements_X();` - a link-time forcing. `ImplementsTerminal()` is
  declared in the framework header (`terminal.h:20`) but defined by no framework source; the
  Windows backend defines it via `qor_pp_module_provide(QOR_WINTERMINAL, Terminal)`
  (`termcon.cpp:17`, macro at `configuration.h:37`), which is what makes `termapp` link
  (`docs/wiki/modules/qor_terminal.md:90-95`). `codingConventions.md` documents
  `qor_pp_module_interface`/`qor_pp_module_requires` but not `qor_pp_module_provide` (Decisions
  assign the qurses equivalent).
- Wiring points: `src/framework/ui/CMakeLists.txt` (add_subdirectory list),
  `src/platform/os/windows/ui/CMakeLists.txt`, `src/platform/os/linux/ui/x/CMakeLists.txt`
  (xlib/egl enabled, rest commented), `test/ui/CMakeLists.txt` (currently only `terminal`),
  `examples/intermediate/CMakeLists.txt` (terminal example gated Windows-only today, shared
  with serialui).
- Build facts: top project `LANGUAGES C CXX` (`CMakeLists.txt:2`) so `scrlbox.c` compiles;
  `include_directories(${CMAKE_CURRENT_SOURCE_DIR})` (`CMakeLists.txt:4`) makes src-root-relative
  includes resolve; only `cmakebuild` is configured (D78); tests run from their own build
  directory, green = `[OK](n/n)` + exit 0, no ctest (D8).
- X11 precedent: linux ui modules link the plain `X11` target (`src/platform/os/linux/ui/x/xlib/
  CMakeLists.txt:15`); `linqor_qurses` additionally needs Xt/Xmu/Xpm/Xaw.
- Windows precedent: raw Win32 console calls exist in platform modules
  (`src/platform/os/windows/ui/termscreen/termscreen.cpp:44`); api_layer (`Kernel32::...`) is
  the wincon/console idiom but not universal.

Conventions: `memory-bank/codingConventions.md` (license header + `// doc:` links, `QOR_PP_H_`
guards, `configuration.h` first include, `qor_pp_module_interface(QOR_<MODULE>)` export, module
CMakeLists pattern), `memory-bank/systemPatterns.md` item 6 (adding a module) and its MSVC
`_gcc`-export rule, `memory-bank/techContext.md` (build/test discipline), and `docs/src/README.md`
(the shadow-doc tree: contract docs record intent/guarantees/decisions and must NOT contain line
numbers, line counts, or function counts).

## Decisions

- Target and folder names: `qor_qurses` (`src/framework/ui/qurses`), `winqor_qurses`
  (`src/platform/os/windows/ui/qurses`), `linqor_qurses` (`src/platform/os/linux/ui/x/qurses` -
  the request's "qureses" is a typo). All SHARED libraries, `QOR_<MODULE>` private compile
  definition, file-static `Library` singleton + `ThisModule`.
- `qor::ui::Qurses : app::IFeature` mirrors `qor::ui::Terminal`: `Setup()/Shutdown()` drive the
  screen lifecycle, GUID + factory declaration as in `terminal.h:78-80`. Platform backends
  register concrete derived classes via `TypeRegEntry` (the `winqor_terminal` pattern); the
  example uses `qor_pp_module_requires(Qurses)` + `AddFeature<Qurses>()`.
- The abstract interface is `qurses::Platform` in the source and becomes
  `qor::ui::qurses::Platform` in the port; `WinConPlatform`/`X11Platform` already derive from it
  and move into the backend modules unchanged in shape.
- Platform seam: `create_platform` is replaced by injection - the core `Screen` gains
  `SetPlatform`, and the backend's concrete `Qurses` class installs its `Platform` in `Setup()`
  before the core init runs. No cross-DLL factory symbol; headless tests inject a
  `NullPlatform` through the same seam. The `platform()`/`ensure_platform()` accessors live at
  `core/screen.h:372-373` (not `:48/:56`); the seam redesign reads the injected pointer through
  them and `ensure_platform()` must account for the injected-null case.
- Namespace mirroring: the imported `qurses::` code is re-homed into three namespaces -
  `qor::ui::qurses` for the portable core, `qor::ui::win::qurses` for the Windows backend and
  `qor::ui::lin::x::qurses` for the X11 backend (the `qor::ui::lin::x` prefix matches the existing
  `src/platform/os/linux/ui/x` modules). This replaces the earlier "keep namespace `qurses`"
  deviation. These deep namespaces need extra care, especially the closing brackets at the end of
  files - e.g. `}}}}}` closed with `// qor::ui::lin::x::qurses`; a miscounted brace fails the
  build and is easy to miss.
- Backend core-type references (locked this session, user): backend code references core types
  (`Platform`, `Screen`, `chtype`, `attr_t`) unqualified, and after the split they live in the
  sibling namespace `qor::ui::qurses`, so they will not resolve. The backend conformance pass
  fixes them with a using-directive - the backend's `using namespace qurses;` becomes
  `using namespace qor::ui::qurses;` (added to any header that needs it) - while the backend's
  own namespace declarations are re-homed to `qor::ui::win::qurses` / `qor::ui::lin::x::qurses`.
  Full qualification of every reference is rejected (larger rewrite, no benefit).
- `ImplementsQurses` symbol (locked this session, user): `qursesfeature.h` declares
  `bool qor_pp_module_interface(QOR_QURSES) ImplementsQurses();` (mirroring `terminal.h:20`);
  each backend defines it via `qor_pp_module_provide(QOR_WINQURSES, Qurses)` /
  `qor_pp_module_provide(QOR_LINQURSES, Qurses)` (mirroring `termcon.cpp:17`). The framework
  module declares but does not define it, so `qor_pp_module_requires(Qurses)` in the example and
  test app resolves against the linked backend - faithful to the Terminal precedent and keeping
  the link forcing meaningful (the framework defining it directly would satisfy the require even
  with no backend linked).
- `exit(8)` failure path (locked this session, user): `Screen::InitScr` throws `qor::Serious`
  (the appropriate qor error) on `scr_open` failure instead of `exit(8)`; the feature's
  `Setup()` lets it propagate to the issue handler. Returning a status the feature reports is
  rejected (a failed screen init is fatal, not recoverable).
- testcurs feature detection (locked this session, user): the ported demo gates its menu entries
  on runtime capability queries exposed by the `Qurses` feature (`HasResize()`, `HasColor()`,
  `HasClipboard()`, `HasWide()`), implemented per backend, instead of the `PDCURSES`/`XCURSES`/
  `A_COLOR` defines. The stale `#define PDCURSES 1` (`qurses.h:4`) is stripped during the
  `qor_qurses` conformance pass so neither define survives into QOR. Platform preprocessor macros
  and a hardcoded full feature set are rejected (the queries keep the cross-platform example
  honest about what each backend actually supports).
- `PDC_LOG` is removed, not replicated: the imported code's conditional function-execution trace
  macro is stripped from the ported sources (its definition and every call site) rather than
  carried into the QOR code. Its definition is `core/internal.h:479-483` (empty fallback `:482`);
  `internal.h:562` is the separate empty `QURSES_LOG(x)` macro.
- The `extern "C"` trampolines in the core are kept initially (they compile clean and the
  prepared code is byte-faithful to pdcurses); removal is deferred.
- The Windows backend keeps direct Win32 calls in the first port (termscreen precedent), links
  user32 + advapi32; api_layer conformance is deferred as a follow-up.
- The `HAVE_NO_INFOEX` fallback arm (`pdcscrn.cpp:81`) is dropped in the Windows port: QOR is
  x64/modern-Windows only (D17), so the `CONSOLE_SCREEN_BUFFER_INFOEX` Ex functions bind statically
  from the SDK.
- `pdcwin.h` is kept as a conformed module-internal header in `winqor_qurses` (not folded into
  `wincon_platform.h`, not split); it carries the `PDCCOLOR` typedef and the backend's extern
  globals shared by the seven `pdc*.cpp` files. `pdcx11.h` is kept the same way in `linqor_qurses`.
- The terminal example becomes cross-platform: `examples/intermediate/CMakeLists.txt` splits the
  Windows-only gate so `terminal` builds on Windows and Linux while `serialui` stays
  Windows-only.
- termapp run gate (locked this session, user): the testcurs menu is interactive (reads keys via
  `screen.GetCh()`), so a non-interactive clean-exit check is not possible. The termapp run is
  manual verification - a human runs the example and quits; the leaf's stop condition is build-green
  plus a confirmed manual run, not an automated exit check.
- Conformance compile gate (locked this session, user): the `qor_qurses` conformance leaf (~9,100
  lines) ends with a compile smoke-check of the conformed sources, so namespace-re-home fallout is
  caught there rather than deferred to the build leaf (a scratch build of the copied TUs is
  acceptable; full CMake wiring remains its own leaf). The smaller backend/test conformance leaves
  keep grep-census stop conditions and their build leaf owns compile fallout.
- X11 compile/run verification is Linux-workspace-bound (this workspace is Windows; the
  `src/platform/os/CMakeLists.txt` gating excludes `linux` automatically). The module work is
  in scope; only its Linux build leg is environment-bound, so no item is Deferred for it. Note the
  consequence: the `linqor_qurses` child plan gets no compiler feedback on Windows - items 2-6 are
  verified by inspection/mirroring only, and all compile fallout surfaces on the Linux workspace
  at the end-to-end verification item.

## Scaffold the qor_qurses module

The portable core (41 `.cpp` + 12 headers, ~9,100 lines) moves to `src/framework/ui/qurses` as
the `qor_qurses` SHARED module, conformed to QOR conventions, with the platform seam redesigned
from the `create_platform` factory to injection, and the `qor::ui::Qurses` feature class added
over the `Screen::InitScr/Get` singleton lifecycle (hard failures such as `initscr.cpp:62`
`exit(8)` become a thrown `qor::Serious` instead of process exits). Planning is complete: the
child plan `./ScaffoldQorQursesModule/plan.md` holds seven Atomic items - inventory, copy,
mechanical conformance pass (compile-gated), seam redesign, feature class + registration
(declaring `ImplementsQurses`), public-surface contract docs, CMake wiring + build green.

## Scaffold the winqor_qurses Windows backend

`src/platform/os/windows/ui/qurses`: the `winqor_qurses` SHARED module from `qurses/wincon`
(~1,726 lines). `WinConPlatform : qor::ui::qurses::Platform` moves into the module; the concrete
`qor::ui::win::Qurses : qor::ui::Qurses` is registered via `TypeRegEntry` in `ThisModule`
(mirroring `winq_terminal.cpp:22`), defines `ImplementsQurses` via `qor_pp_module_provide`
(mirroring `termcon.cpp:17`), and injects the platform in `Setup()`. First port keeps direct Win32
calls and links user32 + advapi32; `HAVE_NO_INFOEX` is dropped and `pdcwin.h` is kept as a
conformed module-internal header (Decisions). Planning is complete: the child plan
`./ScaffoldWinqorQurses/plan.md` holds seven Atomic items - inventory, copy, mechanical
conformance pass (using-directive for core types), seam reshape for injection, concrete feature
class + registration + provide, backend contract docs, CMake wiring + build green.

## Scaffold the linqor_qurses X11 backend

`src/platform/os/linux/ui/x/qurses`: the `linqor_qurses` SHARED module from `qurses/x11`
(~2,517 lines, incl. `scrlbox.c` which compiles under the top project's `LANGUAGES C CXX`).
`X11Platform : qor::ui::qurses::Platform` moves in; `qor::ui::lin::x::Qurses` registers via
`TypeRegEntry` and defines `ImplementsQurses` via `qor_pp_module_provide`. Dependencies: X11 +
Xt + Xmu + Xpm + Xaw (`find_package(X11)` at `CMakeLists.txt:229`, Xt/Xmu/Xpm checks `:236-250`,
Xaw `find_library` `:254`, link block `:287-292`); the XCURSES `pdc_set_args` argc/argv hook
(`x11_platform.h:12-14`) moves out of core `internal.h` and is kept in the backend with its
defaults (Decisions); `pdcx11.h` stays a conformed module-internal header and `scrlbox.{c,h}`
copy as C with MIT attribution. Planning is complete: the child plan
`./ScaffoldLinqorQurses/plan.md` holds seven Atomic items - inventory, copy, mechanical
conformance pass (using-directive for core types), seam reshape for injection, concrete feature
class + registration + provide, backend contract docs, CMake wiring for the Linux build (the
build gate runs on the Linux workspace, captured by the end-to-end verification item's Linux leg).

## Port the qurses test suite

`test/ui/qurses` test app mirroring `test/ui/terminal`: the 7 PDCurses tests (1,092 lines) are
ported to the QOR harness (`qor::test::Factory` + `qor_pp_assert_that`). Headless tests
(`smoke_headless` with its `NullPlatform` double, `wide_unify`, `core_conversion`,
`api_surface`, `backend_platform`) run anywhere via the injection seam; console tests
(`smoke_console`, `core_conversion_console`) are gated to Windows. Registered in
`test/ui/CMakeLists.txt`. Planning is complete: the child plan `./PortQursesTestSuite/plan.md`
holds seven Atomic items - inventory, port the headless core tests, rework `backend_platform` for
the injection seam, port the console tests gated to Windows, stand up the test app, wire CMake,
and build/run `QORTestQurses` green on Windows.

## Adapt the terminal example to Qurses

`examples/intermediate/terminal`: replace `qor::ui::Terminal` with `qor::ui::Qurses`
(`termapprole`: `qor_pp_module_requires(Qurses)`, `AddFeature<Qurses>()`) and replicate the
testcurs demo menu (1,460 lines) as the role's run content, gating menu entries on the Qurses
feature's runtime capability queries. CMake links `winqor_qurses` on Windows / `linqor_qurses` on
Linux; the `examples/intermediate/CMakeLists.txt` gate is split so the terminal example builds on
both. Planning is complete: the child plan `./AdaptTerminalToQurses/plan.md` holds five Atomic
items - inventory, swap the Terminal feature for Qurses, port the testcurs demo as the role's run
content, wire CMake + split the gate, and build `termapp` green on Windows with a manual run.

## Verify end to end

Regenerate `cmakebuild` (D78), build `qor_qurses`, `winqor_qurses`, `QORTestQurses` and `termapp`
one target per command; run `QORTestQurses` from its own build directory expecting `[OK](n/n)` +
exit 0; launch `termapp` and confirm a clean exit manually (the menu is interactive). The Linux
leg (`linqor_qurses` + X11 tests) is verified on the Linux workspace. Atomic - a build/test gate
run whose inputs are the prior items' build gates; the termapp leg is manual.

## Handoff

The tree is terminal - every item is `Refined` or `Atomic`. The deepest complete plan for each
item (the work itself lives in the child plan):

- Item 0 `Scaffold the qor_qurses module` -> `./ScaffoldQorQursesModule/plan.md` (7 Atomic items)
- Item 1 `Scaffold the winqor_qurses Windows backend` -> `./ScaffoldWinqorQurses/plan.md` (7 Atomic items)
- Item 2 `Scaffold the linqor_qurses X11 backend` -> `./ScaffoldLinqorQurses/plan.md` (7 Atomic items)
- Item 3 `Port the qurses test suite` -> `./PortQursesTestSuite/plan.md` (7 Atomic items)
- Item 4 `Adapt the terminal example to Qurses` -> `./AdaptTerminalToQurses/plan.md` (5 Atomic items)
- Item 5 `Verify end to end` -> Atomic (no child plan); its inputs are the prior items' build gates

Execute a chosen item with `/implement`, or break it into tickets with `/to-tickets`. The X11
backend's build/run leg and the Linux end-to-end leg run on the Linux workspace (this workspace is
Windows; the `src/platform/os/CMakeLists.txt` gate excludes the linux tree here).