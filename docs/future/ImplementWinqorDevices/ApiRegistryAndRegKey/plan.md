---
Type: Plan
Title: "Build winqor_api_registry and RegKey"
Parent: ../plan.md
Level: 1
Cursor: 3
Items:
  - Title: Scaffold the winqor_api_registry library
    Status: Atomic
    Content:
  - Title: Scaffold the winqor_devices target with RegKey
    Status: Atomic
    Content:
  - Title: Add the read-only RegKey smoke test
    Status: Atomic
    Content:
---

## Goal

Stand up the close-only advapi32 api_layer library and the portable `RegKey` RAII type inside a new
`winqor_devices` target, and prove the chain with a read-only smoke test.

## Resume

Cursor 3 - all three items closed 8 Dec 2026. Item 0 (Scaffold the winqor_api_registry library):
`winqor_api_registry.dll` builds green, `dumpbin /exports` prints `RegCloseKey`. Item 1 (Scaffold the
winqor_devices target with RegKey): `winqor_devices.dll` builds green with `RegKey` RAII class (move-only,
destructor closes via `RegistryApi::RegCloseKey`), `regkey.h` includes only `handle.h` (portable-header rule
satisfied). Item 2 (Add the read-only RegKey smoke test): `QORTestDevices.exe` builds green with four test
cases (default null, detach on null, move nulls source, live read-only open of USB class reg key). This plan
is terminal; the parent item becomes `Refined` when the tree records its completion.

## Context

- Parent goal (`../plan.md`): implement `winqor_devices` over all 314 `SetupApi` members per
  `docs/future/winqor_devicesDesign.md`; this item is design §9 step 1 - it unblocks the 11
  `HKEY`-returning members (device/interface/class reg keys) that later phases wrap.
- Sibling items at the parent: vocabulary + `DeviceInfoList` anchor (drafted), `InfFile`/`InfLine`,
  `FileQueue`/`DiskSpaceList`, `FileLog`/`ClassImageList`, `ClassInfo`/`SourceList`/`ApiLog`,
  `DriverStore`/`OemMedia`/`DeviceManager`.
- `src/platform/os/windows/api_layer/registry/` does not exist yet; `src/platform/os/windows/io/devices/`
  exists and is empty. `winqor_api_setup` is complete (328 exports verified 7 Dec 2026), so
  `SetupApi::SetupDiOpenClassRegKey` (`setup.h:161`) is callable from tests today.
- House patterns: api_layer library per `api_layer/setup/CMakeLists.txt` (SHARED, PRIVATE module define,
  links `qor_module qor_error qor_issue winqor_api_kernel winqor_sharedbootstrap`, `updatebuildnumber` +
  `flags.cmake`); binding via `qor_pp_useswinapi(<module>, <Name>)` + `CheckReturn` as in
  `api_layer/setup/setup.h`; test executable per `test/uri/` (`qor::test::Factory`, own `test_main.cpp`,
  WIN32 DLL-copy post-build).

## Decisions

- `docs/agent/decisions/D148.md` - `winqor_api_registry` wraps `RegCloseKey` **only**; `RegKey` is a
  close-handle, not a registry API.
- `docs/agent/decisions/D151.md` - read-path-only tests; this plan's single test opens a class reg key
  with `KEY_READ` and lets `RegKey` close it.
- `docs/agent/decisions/D149.md` noted: the `winqor_gui` link belongs to later phases (owner-window
  parameters); this plan's `winqor_devices` target does not link it yet.

## Scaffold the winqor_api_registry library

One pass creating four files and one wiring edit (5 units):

1. `src/platform/os/windows/api_layer/registry/registry.h` - license header, `// doc:
   docs/src/platform/os/windows/api_layer/registry/registry.md`, includes `../kernel/kernel32.h` and
   `<windows.h>` (api_layer is the one place SDK types are allowed); class
   `qor::win::api::RegistryApi` with `qor_pp_module_interface(QOR_WINAPIREGISTRY)` and a single member
   `static LSTATUS RegCloseKey(HKEY hKey);`.
2. `src/platform/os/windows/api_layer/registry/winqor_api_registry.cpp` - module bootstrap plus the
   `RegCloseKey` definition: `qor_pp_useswinapi(advapi32, RegCloseKey)` binding, `CheckReturn<LSTATUS,
   TSuccessCheck<LSTATUS>>` per the setup house pattern (D163: the SDK returns `LSTATUS`, success is `0`, so
   `BoolCheck` would invert the test); license header and `// doc:` line.
3. `src/platform/os/windows/api_layer/registry/CMakeLists.txt` - mirrors `setup/CMakeLists.txt`:
   `set(target winqor_api_registry)`, `add_library(${target} SHARED winqor_api_registry.cpp)`,
   `target_compile_definitions(${target} PRIVATE QOR_WINAPIREGISTRY ...)` plus the version defines,
   links `qor_module qor_error qor_issue winqor_api_kernel winqor_sharedbootstrap`.
4. `src/platform/os/windows/api_layer/registry/purpose.md` - module purpose, the one-member surface,
   binding policy (D148).
5. Edit `src/platform/os/windows/api_layer/CMakeLists.txt`: insert `add_subdirectory(registry)`
   alphabetically between `opengl` and `setup`.

Inputs verified: `setup.h`/`setup/CMakeLists.txt` patterns read; `kernel32.h` binding macros exist
(`qor_pp_useswinapi` precedent throughout `api_layer`). Stop condition: cmake configure succeeds and
building target `winqor_api_registry` exits 0 with zero error lines; `dumpbin /exports` on the DLL prints
a `RegCloseKey` name.

## Scaffold the winqor_devices target with RegKey

One pass creating five files and one wiring edit (6 units):

1. `src/platform/os/windows/io/devices/regkey.h` - license header, `// doc:
   docs/src/platform/os/windows/io/devices/regkey.md`; class `RegKey` in namespace
   `qor::io::win::devices` (the design's namespace) holding a
   `qor::platform::win::PrimitiveHandle`; move-only (copy deleted, move defined, moved-from is null),
   `Detach()`, null test (`operator bool` or `IsNull()`), destructor closes. **No system or `winqor_api*`
   include** - only the `handle.h` include (portability rule; `handle.h` is `winqor_common`, not
   api_layer).
2. `src/platform/os/windows/io/devices/regkey.cpp` - destructor calls `RegistryApi::RegCloseKey` when the
   handle is non-null; includes `api_layer/registry/registry.h` here (allowed in `.cpp`).
3. `src/platform/os/windows/io/devices/winqor_devices.cpp` - module bootstrap (mirror
   `winqor_api_setup.cpp` / `winqor_asyncioservice.cpp`); license header and `// doc:` line.
4. `src/platform/os/windows/io/devices/CMakeLists.txt` - `set(target winqor_devices)`,
   `add_library(${target} SHARED winqor_devices.cpp regkey.cpp)`,
   `target_compile_definitions(${target} PRIVATE QOR_WINDOWSDEVICES ...)` + version defines, links
    `qor_module qor_error winqor_common winqor_api_registry` (gui and setup links arrive in later phases
    per D149 / phase needs - the `winqor_api_setup` link lands in the phase-2 scaffold,
    `../VocabAndDeviceInfoList/plan.md` item 3, unit 7).
5. `src/platform/os/windows/io/devices/purpose.md` - module purpose, the portable-header rule, file table
   (grows each phase), `QOR_WINDOWSDEVICES` compile definition.
6. Edit `src/platform/os/windows/io/CMakeLists.txt`: add `add_subdirectory(devices)`.

Inputs verified: item 1 above built green (registry library exists and links); `PrimitiveHandle` API read
at `common/handles/handle.h:9-47`; `io/CMakeLists.txt` current content read (async, filesystem, network).
Stop condition: building target `winqor_devices` exits 0; a grep of `regkey.h` for `#include` prints only
the `handle.h` line (no system, no `winqor_api*` header).

## Add the read-only RegKey smoke test

One pass creating three files and one wiring edit (4 units):

1. `test/devices/test_main.cpp` - mirror `test/uri/test_main.cpp`: `qor::test::Factory::Instance().main`,
   `AppBuilder` titled "Test Devices", `ThisModule()` registration.
2. `test/devices/test_regkey.cpp` - `qor::test` cases (D151-compliant): (a) default-constructed `RegKey`
   is null and `Detach()` on null is safe; (b) move constructor nulls the source; (c) live read-only
   open: `SetupApi::SetupDiOpenClassRegKey(&GUID_DEVCLASS_USB, KEY_READ)` wrapped in a `RegKey` - assert
   non-null (the USB class key exists on every Windows install), leave the close to the destructor.
3. `test/devices/CMakeLists.txt` - mirror `test/uri/CMakeLists.txt`: `set(target QORTestDevices)`,
   `add_executable(${target} test_main.cpp test_regkey.cpp)`, link set plus `winqor_devices
   winqor_api_setup winqor_api_kernel winqor_common`, WIN32 `$<TARGET_RUNTIME_DLLS:...>` post-build copy.
4. Edit `test/CMakeLists.txt`: add `add_subdirectory(devices)` inside the existing `if(WIN32)` block
   (beside `components/io/pipes`).

Inputs verified: item 2 above built green (`winqor_devices` target exists); `SetupApi::SetupDiOpenClassRegKey`
confirmed wrapped and exported (FinishWinqorApiSetup verification, 7 Dec 2026); `test/uri` pattern read.
Stop condition: `QORTestDevices` builds and its executable exits 0 with all cases passing.