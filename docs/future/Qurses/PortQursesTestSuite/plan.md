---
Type: Plan
Title: "Port the qurses test suite"
Parent: ../plan.md
Level: 1
Cursor: 0
Items:
  - Title: Inventory the test sources and the QOR harness pattern
    Status: Atomic
    Content:
  - Title: Port the headless core tests to the QOR harness
    Status: Atomic
    Content:
  - Title: Rework backend_platform for the injection seam
    Status: Atomic
    Content:
  - Title: Port the console tests, gated to Windows
    Status: Atomic
    Content:
  - Title: Stand up the test app
    Status: Atomic
    Content:
  - Title: Wire CMake and register the test app
    Status: Atomic
    Content:
  - Title: Build and run QORTestQurses green on Windows
    Status: Atomic
    Content:
---

## Goal

The qurses test suite lives in `test/ui/qurses` as the `QORTestQurses` test app: the 7 PDCurses
tests ported to the QOR harness (`qor_pp_test_suite_case` + `qor_pp_assert_that`, driven by
`qor::test::Factory`), headless tests running anywhere via the injection seam, console tests gated
to Windows, building and running green on Windows.

## Resume

Cursor 0: all seven items are Atomic and none has executed. Work starts at item 0 `Inventory the
test sources and the QOR harness pattern` and proceeds in order. The build/run gate (item 6)
assumes `qor_qurses` (item 0 of the root) and `winqor_qurses` (item 1 of the root) are built -
the root sequence provides them.

## Context

Inherited from the parent `docs/future/Qurses/plan.md`:

- Parent goal: the prepared C++ qurses library lives in QOR as three modules with a
  `qor::ui::Qurses` feature class, ported tests, and the terminal example running testcurs
  content.
- Parent locked decisions: the abstract interface is `qor::ui::qurses::Platform`; the
  `create_platform` factory becomes injection (`Screen::SetPlatform`, a backend's concrete
  `Qurses` installs its platform in `Setup()`); namespace mirroring - portable core
  `qor::ui::qurses`, Windows backend `qor::ui::win::qurses`, X11 backend `qor::ui::lin::x::qurses`;
  contract docs carry `// doc:` links per `memory-bank/codingConventions.md` and obey
  `docs/src/README.md` (no line numbers/counts).
- Sibling titles: scaffold the qor_qurses module (Refined), scaffold the winqor_qurses Windows
  backend (Refined), scaffold the linqor_qurses X11 backend (Refined), adapt the terminal example,
  verify end to end.

Source facts this plan consumes (verified by item 0 at execution):

- Test sources: `C:\RAID0\Develop\PDCurses\tests`, 7 files, 1,092 lines total (the per-file figures
  sum to 1,092) - headless (`smoke_headless.cpp` 142 lines with a `NullPlatform : qurses::Platform`
  double at `:49-79`, `wide_unify.cpp` 83, `core_conversion.cpp` 210, `api_surface.cpp` 285,
  `backend_platform.cpp` 77) and console (`smoke_console.cpp` 109, `core_conversion_console.cpp`
  186, Windows-only in the PDCurses CMake at `:183-193`). Each test file has one `int main()` and
  uses a `CHECK(cond)` macro (raw `CHECK(` grep counts: api_surface 69, backend_platform 7,
  core_conversion 64, core_conversion_console 56, smoke_console 23, smoke_headless 21, wide_unify
  19 - each includes that file's own `#define CHECK` line, so actual call sites are one less per
  file, 252 total).
- `backend_platform.cpp` is the one test that cannot port as-is: it calls
  `qurses::create_platform(qurses::Screen::Get())` at `:32` (the factory the QOR port removes) and
  includes the concrete backend header under `#ifdef XCURSES` (`x11_platform.h` at `:13`,
  `wincon_platform.h` at `:15` under `#else`, `:12-16` - the gate is `XCURSES`, which CMake
  defines for the X11 port, not literally "Linux"), then `dynamic_cast`s to the concrete platform
  (`:67-73`). It links the backend module and is headless-safe (constructing a platform needs no
  live terminal/display).
- QOR harness pattern (`test/ui/terminal`): `test_main.cpp` builds an `app::Application`, runs
  `qor::test::Factory::Instance().main(argc, argv)`, and defines `ThisModule()`
  (`test_main.cpp:21-41`) with `qor_pp_module_requires(ICurrentThread)`/`qor_pp_module_requires(IFileSystem)`
  at `:12-13`; test cases are `qor_pp_test_suite_case(Suite, name) { ... }` with
  `qor_pp_assert_that(x).isTrue()` (`primary.cpp:41-44`), and `primary.cpp:39` shows the
  requires/provide pairing directly (`bool requiresConsole = qor::ImplementsIConsole();`, satisfied
  by `winqor_console`). CMakeLists sets a target, includes `flags.cmake` +
  `updatebuildnumber.cmake`, links a `qor_libraries` list plus platform-specific modules, and gates
  console-only work per `CMAKE_SYSTEM_NAME` (`test/ui/terminal/CMakeLists.txt`).
- Registration point: `test/ui/CMakeLists.txt` currently only `add_subdirectory(terminal)`; the
  qurses app is added alongside. Target name `QORTestQurses` (named by the root's verify item).
- Dependency: the tests use the `qor::ui::qurses` core API (`qurses.h` ->
  `src/framework/ui/qurses/qurses.h`), so `qor_qurses` must build first; `backend_platform` also
  links the platform backend (`winqor_qurses` on Windows). The test app's
  `qor_pp_module_requires(Qurses)` resolves against the linked backend because each backend defines
  `ImplementsQurses()` via `qor_pp_module_provide` (parent decision).

## Inventory the test sources and the QOR harness pattern

One scripted census over `C:\RAID0\Develop\PDCurses\tests`: list the 7 test files with line counts,
`int main()` presence, and `CHECK(` counts (noting each file's count includes its own `#define
CHECK` line); confirm each is a standalone `main()` + `CHECK` program (the shape that ports to
`qor_pp_test_suite_case` + `qor_pp_assert_that`). Confirm the QOR harness pattern by reading
`test/ui/terminal/test_main.cpp` (Factory + `ThisModule` + the requires lines),
`test/ui/terminal/primary.cpp` (suite-case + assert shape + the `ImplementsIConsole` pairing), and
`test/ui/terminal/CMakeLists.txt` (target + links + platform gating). Confirm `backend_platform.cpp`'s
`create_platform` call and backend-header include are the only seam-breaking sites. The instrument
prints `claimed = 7 of 7` over the test files and the per-file CHECK counts. This item is the
verification leaf for items 1-3: it checks their inputs so those leaves do not pay for discovery.
Stop condition: the instrument line printing the file count and the CHECK counts.

## Port the headless core tests to the QOR harness

One scripted pass porting the four headless core test files into `test/ui/qurses`, enumerated by
item 0's census: `smoke_headless.cpp` (its `NullPlatform` double re-homed to
`qor::ui::qurses::Platform` and injected through `Screen::SetPlatform` instead of
`create_platform`; the layout `static_assert`s kept), `wide_unify.cpp`, `core_conversion.cpp`, and
`api_surface.cpp`. Each `CHECK(cond)` becomes `qor_pp_assert_that(cond).isTrue()` inside a
`qor_pp_test_suite_case`; the `main()`/`CHECK` scaffolding and printf reporting are replaced by the
suite-case structure; `qurses/...` includes rewritten `src/framework/ui/qurses/...`
(src-root-relative); the tests' `qurses::` references are re-homed to `qor::ui::qurses::` (or a
`using namespace qor::ui::qurses;` is added), matching the core re-home; the QOR license header +
`// doc:` link per codingConventions. These run anywhere via the injection seam. Stop condition: a
grep census printing zero `CHECK(`/`create_platform`/`int main` remnants across the four ported
files and the suite-case marker present in each.

## Rework backend_platform for the injection seam

One file, one action: port `backend_platform.cpp` into `test/ui/qurses` replacing the
`create_platform` call (`:32`) with the injection seam - construct the concrete backend platform
available on the current platform (`qor::ui::win::qurses::WinConPlatform` on Windows,
`qor::ui::lin::x::qurses::X11Platform` on Linux), install it via `Screen::SetPlatform`, then check
`Screen::Get().platform()` dispatches to it and exercise the virtual surface headless. The
backend-header include and the `dynamic_cast` dispatch check become platform-specific (guarded by
`CMAKE_SYSTEM_NAME` / the platform macro, replacing the source's `#ifdef XCURSES` gate). The
`CHECK` -> `qor_pp_assert_that` conversion as in item 1. This test links the platform backend
module. Stop condition: a grep printing `create_platform` count 0 in the ported file and
`SetPlatform` present.

## Port the console tests, gated to Windows

One scripted pass porting the two console test files into `test/ui/qurses`, enumerated by item 0's
census: `smoke_console.cpp` and `core_conversion_console.cpp` (the Windows-only pair, matching the
PDCurses `WIN32` gate at `CMakeLists.txt:183-193`). Same `CHECK` -> `qor_pp_assert_that` +
suite-case conversion and include/license conformance as item 1; these need a live console, so they
are compiled and run only on Windows (the CMake gates the two sources under `CMAKE_SYSTEM_NAME
MATCHES Windows`). Stop condition: a grep census printing zero `CHECK(` remnants across the two
ported files and the suite-case marker present in each.

## Stand up the test app

Three named new files, one action: `test_main.cpp` mirroring `test/ui/terminal/test_main.cpp`
(builds the application, runs `qor::test::Factory::Instance().main(argc, argv)`, defines
`ThisModule()` for the qurses test module); `purpose.md` for the new folder (rule of 7 / every
folder needs one); and a README or note is not required. The test app's `qor_pp_module_requires`
list covers the modules the tests need (`ICurrentThread`, `IFileSystem`, and `Qurses` - the latter
resolves against the linked backend's `qor_pp_module_provide`, mirroring `primary.cpp:39`'s
`ImplementsIConsole` pairing). Stop condition: a re-read printing `test_main.cpp` and `purpose.md`
present and the `ThisModule` marker in `test_main.cpp`.

## Wire CMake and register the test app

Two CMake edits plus the target: write `test/ui/qurses/CMakeLists.txt` mirroring
`test/ui/terminal/CMakeLists.txt` (`project(QORQursesTests ...)`, `set(target QORTestQurses)`,
`add_executable` over `test_main.cpp` + the ported test sources, `flags.cmake` +
`updatebuildnumber.cmake` includes, version defines, a `qor_libraries` list plus `qor_qurses`, and
the platform backend - `winqor_qurses` on Windows, `linqor_qurses` on Linux; the two console test
sources gated under `CMAKE_SYSTEM_NAME MATCHES Windows`), and add `add_subdirectory(qurses)` to
`test/ui/CMakeLists.txt`. Stop condition: both CMake files written and mirroring the precedent;
the build gate is item 6.

## Build and run QORTestQurses green on Windows

Regenerate with `cmake -B cmakebuild -S . -DCMAKE_BUILD_TYPE=Debug` (D78, never `build/`), build
the single `QORTestQurses` target, and run it from its own build directory (tests run from their
own build directory, no ctest - D8). Stop condition: configure and build exit 0, and the run prints
`[OK](n/n)` with exit 0. The Linux leg (the X11 backend dispatch in `backend_platform`) is verified
on the Linux workspace via the end-to-end verification item.