---
Type: Plan
Title: "Adapt the terminal example to Qurses"
Parent: ../plan.md
Level: 1
Cursor: 5
Items:
  - Title: Inventory the example and the testcurs demo
    Status: Atomic
    Content:
  - Title: Swap the Terminal feature for Qurses in the role
    Status: Atomic
    Content:
  - Title: Port the testcurs demo as the role's run content
    Status: Atomic
    Content:
  - Title: Wire CMake and split the example gate
    Status: Atomic
    Content:
  - Title: Build and run termapp green on Windows
    Status: Atomic
    Content:
---

## Goal

The `examples/intermediate/terminal` example runs the testcurs demo content through
`qor::ui::Qurses`: the role swaps `Terminal` for `Qurses`, the testcurs menu becomes the role's run
content gated on runtime capability queries, CMake links the qurses modules on both platforms, and
the example builds green on Windows with a manually confirmed run (the Linux leg is verified on the
Linux workspace).

## Resume

Cursor 5 == item count: the plan is fully executed. All five items are Atomic and closed. Item 4
`Build and run termapp green on Windows` is complete - the build gate is green (`cmake -B
cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug` configure plus `cmake --build cmakebuild --target termapp`
both exit 0; `termapp.exe` produced at `cmakebuild/examples/intermediate/terminal/Debug`; only
demo-faithful warnings), and the locked manual run gate is confirmed by the user (the interactive
testcurs menu was run and quit cleanly). The parent resumes at its item 5 `Verify end to end`; the
Linux leg (`linqor_qurses` + X11 tests) runs on the Linux workspace.

## Context

Inherited from the parent `docs/future/Qurses/plan.md`:

- Parent goal: the prepared C++ qurses library lives in QOR as three modules with a
  `qor::ui::Qurses` feature class, ported tests, and the terminal example running testcurs
  content.
- Parent locked decisions: `qor::ui::Qurses : app::IFeature` mirrors `qor::ui::Terminal` with
  `TypeRegEntry` backend registration; the example uses `qor_pp_module_requires(Qurses)` +
  `AddFeature<Qurses>()`, which resolves against the linked backend because each backend defines
  `ImplementsQurses()` via `qor_pp_module_provide` (parent decision); namespace mirroring -
  portable core `qor::ui::qurses`, Windows backend `qor::ui::win::qurses`, X11 backend
  `qor::ui::lin::x::qurses`; the terminal example becomes cross-platform -
  `examples/intermediate/CMakeLists.txt` splits the Windows-only gate so `terminal` builds on
  Windows and Linux while `serialui` stays Windows-only; the testcurs menu is gated on the Qurses
  feature's runtime capability queries (`HasResize()`/`HasColor()`/`HasClipboard()`/`HasWide()`)
  instead of the `PDCURSES`/`XCURSES`/`A_COLOR` defines, and the stale `#define PDCURSES 1`
  (`qurses.h:4`) is stripped during the qor_qurses conformance pass; the termapp run is manual
  verification (the menu is interactive); contract docs carry `// doc:` links per
  `memory-bank/codingConventions.md` and obey `docs/src/README.md` (no line numbers/counts).
- Sibling titles: scaffold the qor_qurses module (Refined), scaffold the winqor_qurses Windows
  backend (Refined), scaffold the linqor_qurses X11 backend (Refined), port the test suite
  (Refined), verify end to end.

Source facts this plan consumes (verified by item 0 at execution):

- Example (`examples/intermediate/terminal`): `main.cpp` runs `qor_pp_run_role(TermAppRole)` with a
  lambda that grabs `GetFeature<Terminal>()` and is a render stub returning `EXIT_SUCCESS`
  (`main.cpp:19-40`); `termapprole.h/.cpp` define the role whose `Setup()` adds `ThreadPool`,
  `LogAggregatorService`, and `IRole::AddFeature<qor::ui::Terminal>()` (`termapprole.cpp:29-54`)
  with `qor_pp_module_requires(Terminal)` at `:19`; the example CMakeLists sets target `termapp`,
  links `qor_libraries` (incl. `qor_terminal`) plus `winqor_terminal`/`linqor_terminal` per
  platform (`CMakeLists.txt:11-22`).
- Gate: `examples/intermediate/CMakeLists.txt:3-7` keeps `serialui` and `terminal` Windows-only;
  the split moves `terminal` out so it builds on both, `serialui` stays gated.
- Demo (`C:\RAID0\Develop\PDCurses\demos\testcurs.cpp`, 1,460 lines): an interactive menu over a
  `COMMAND command[]` of test functions - intro/pad/resize/scroll/input/output/ACS/attrib/color/
  clipboard/wide (array `:107-128`, `MAX_OPTIONS` `:105`); `main()` (`:132+`) calls
  `initTest(&win, argc, argv)` (`:140`) then loops `display_menu` (`:156`) + `screen.GetCh()`
  selection (`:158`/`:164`). The screen is taken as `qurses::Screen::Get()` (`:143`) then
  `screen.StdScr()` (`:161`). Feature detection (re-homed per parent decision): `HAVE_WIDE` is
  unconditional at `:29`; `HAVE_RESIZE` (`:52-56`) is gated on `PDCURSES && !XCURSES`, `HAVE_COLOR`
  (`:58-62`) on `A_COLOR` (a local alias to `qurses::A_COLOR`, `:43`), `HAVE_CLIPBOARD` (`:64-68`)
  on `PDCURSES`. Note `PDCURSES` is `#define`d in the ported `qurses.h:4` - stripped during the
  qor_qurses conformance pass - so neither define survives into QOR; the demo gates on the Qurses
  feature's runtime queries instead. The X11 `pdc_set_args` hook keeps its defaults per the backend
  plan, so `initTest`'s argc/argv path is replaced by the feature lifecycle.
- QOR role pattern: `qor_pp_run_role(Role)(lambda)` drives the run content after `Role::Setup()`;
  the feature's `Setup()/Shutdown()` bracket the screen lifecycle.

## Inventory the example and the testcurs demo

One scripted census: list the example files (`main.cpp`, `termapprole.h`, `termapprole.cpp`,
`CMakeLists.txt`) and the demo file; confirm the role's feature-add sites (`termapprole.cpp:19,54`),
the run-content lambda (`main.cpp:19-40`), the gate (`examples/intermediate/CMakeLists.txt:3-7`),
and the demo's menu/command-array shape (`:105-128`), `main()` opening (`:132-164`), and the
feature-detection sites (`:29` HAVE_WIDE, `:52-68` HAVE_RESIZE/HAVE_COLOR/HAVE_CLIPBOARD). The
instrument prints `claimed = N of N` over the example files and the demo's test-function count.
This item is the verification leaf for items 1-3: it checks their inputs so those leaves do not pay
for discovery. Stop condition: the instrument line printing the file counts and the demo's
test-function count.

## Swap the Terminal feature for Qurses in the role

Edits over the enumerated role units, one action: `termapprole.h` swaps the `terminal.h` include for
`src/framework/ui/qurses/qursesfeature.h`; `termapprole.cpp` swaps `qor_pp_module_requires(Terminal)`
for `qor_pp_module_requires(Qurses)` and `IRole::AddFeature<qor::ui::Terminal>()` for
`IRole::AddFeature<qor::ui::Qurses>()` (the `ThreadPool`/`LogAggregatorService` adds stay). The
`qor_pp_module_requires(Qurses)` resolves at link time against the linked backend's
`qor_pp_module_provide(..., Qurses)` (parent decision). Inputs verified by item 0's census. Stop
condition: a grep printing zero `ui::Terminal` references in the role units and `Qurses` present in
both `qor_pp_module_requires` and `AddFeature`.

## Port the testcurs demo as the role's run content

One action: replicate the testcurs demo into the example as conformed QOR sources - the menu loop,
`display_menu`, and the test functions (intro/pad/resize/scroll/input/output/ACS/attrib/color/
clipboard/wide) - and wire the role's run content (`main.cpp`'s `qor_pp_run_role` lambda) to drive
the menu after the `Qurses` feature's `Setup()` has initialized the screen. The menu entries are
gated at runtime on the Qurses feature's capability queries (`HasResize()`/`HasColor()`/
`HasClipboard()`/`HasWide()`, implemented per backend - parent decision) instead of the
`PDCURSES`/`XCURSES`/`A_COLOR` defines; the std screen is `Screen::Get()` then `StdScr()`. The demo's
`initTest` argc/argv path is replaced by the feature lifecycle (the X11 `pdc_set_args` hook keeps its
defaults per the backend plan); `qurses/...` includes rewritten `src/framework/ui/qurses/...`
(src-root-relative); the tests' `qurses::` references are re-homed to `qor::ui::qurses::` (or a
`using namespace qor::ui::qurses;` is added); the QOR license header + `// doc:` link per
codingConventions. Stop condition: a re-read printing the ported demo sources present in the example,
the run-content lambda driving the menu, and the menu gated on the capability queries (no
`PDCURSES`/`XCURSES`/`A_COLOR` defines).

## Wire CMake and split the example gate

Two CMake edits, one action: the example `CMakeLists.txt` swaps the `winqor_terminal`/
`linqor_terminal` links for `winqor_qurses` (Windows) / `linqor_qurses` (Linux) plus `qor_qurses`,
dropping `qor_terminal` from `qor_libraries` as the Terminal feature is replaced; and
`examples/intermediate/CMakeLists.txt` splits the Windows-only gate so `add_subdirectory(terminal)`
runs on both platforms while `serialui` stays Windows-only. Stop condition: both CMake files
written, the gate split, and the example links the qurses modules per platform.

## Build and run termapp green on Windows

Regenerate with `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug` (D78, never `build/`), build the
single `termapp` target. The run is manual verification (parent decision): the testcurs menu is
interactive (reads keys via `screen.GetCh()`), so a non-interactive clean-exit check is not possible;
a human runs the example and confirms a clean quit. Stop condition: configure and build exit 0 with
the `termapp` target produced, plus a confirmed manual run exiting cleanly. The Linux leg (the
example building and running against `linqor_qurses`) is verified on the Linux workspace via the
end-to-end verification item.