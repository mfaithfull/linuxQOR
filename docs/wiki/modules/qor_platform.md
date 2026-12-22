---
Type: WikiPage
PageType: module
Title: "qor_platform"
Target: qor_platform
Status: current
LastVerified: 2026-12-22
Claims: 6
Summary: "Umbrella of arch+os+compiler; the base the rest of QOR stands on."
Anchors:
  - { kind: in-tree, path: src/platform, symbol: qor_platform, verified: 2026-11-16 }
  - { kind: in-tree, path: src/platform/CMakeLists.txt, symbol: qor_platform, verified: 2026-12-10 }
  - { kind: in-tree, path: src/platform/CMakeLists.txt, anchor: commit:e337763298f67b6be92c3694bd9349e4068cbb4d, verified: 2026-11-28 }
  - { kind: in-tree, path: src/platform/CMakeLists.txt, anchor: commit:0e75ca3be4581b043661ee4d42eb3d11cdd06f87, verified: 2026-11-28 }
  - { kind: in-tree, path: src/platform/CMakeLists.txt, anchor: commit:bac2e5844590344d8d16c5507bafc6d13d4aa505, verified: 2026-11-28 }
  - { kind: in-tree, path: src/platform/CMakeLists.txt, anchor: commit:ed5cb9a4af7e8bc16aa06feec62e2680720cd43a, verified: 2026-12-07 }
  - { kind: in-tree, path: src/platform/CMakeLists.txt, anchor: commit:07859d441151cdae61f03a309fcd41e8a6406b1c, verified: 2026-12-08 }
  - { kind: in-tree, path: src/platform/CMakeLists.txt, anchor: commit:2ec3c27e8e58be27c69e039a818ac5b44315e777, verified: 2026-12-10 }
  - { kind: in-tree, path: src/platform/CMakeLists.txt, anchor: commit:f279e151faf7a79c816a18d84394c3743d37d683, verified: 2026-12-13 }
  - { kind: in-tree, path: src/platform/CMakeLists.txt, anchor: commit:ea1b3e133609598761fd4927adbc6325baa3746f, verified: 2026-12-21 }
  - { kind: in-tree, path: src/platform/platform.cpp, symbol: ThePlatform, verified: 2026-11-16 }
  - { kind: in-tree, path: src/platform/isubsystem.h, symbol: ISubsystem, verified: 2026-11-16 }
Sources:
  - hook-e337763298-qor_platform
  - hook-0e75ca3be4-qor_platform
  - hook-bac2e58445-qor_platform
  - hook-ed5cb9a4af-qor_platform
  - hook-07859d4411-qor_platform
  - hook-2ec3c27e8e-qor_platform
  - hook-f279e151fa-qor_platform
  - hook-ea1b3e1336-qor_platform
Judges:
  - cmake --build cmakebuild --target qor_platform --parallel 8
---

# qor_platform

Umbrella of arch + os + compiler; the base the rest of QOR stands on (`docs/agent/purposes.md`). What
the compiled library actually is: a registry of OS subsystems.

- One singleton, `qor::platform::Platform`, holding a `std::map<GUID, ref_of<ISubsystem>>` with
  `Setup()` over the map in insertion order and `Shutdown()` over it in reverse
  (`src/platform/platform.cpp#ThePlatform`); a subsystem added after `Setup()` is set up immediately,
  which is what makes late registration legal. `ISubsystem` is three virtuals with empty bodies and a
  deleted copy (`src/platform/isubsystem.h#ISubsystem`).
- Two translation units, built SHARED: `platform.cpp` (the registry) and `qor_platform.cpp`
  (the `ThisModule()` identity string every QOR library carries) (`src/platform/CMakeLists.txt`).
- The "umbrella" is the directory, not the dependency: `src/platform/CMakeLists.txt` ends with
  `add_subdirectory(compiler)`, `(architecture)`, `(os)` - 84 `set(target ...)` declarations sit under
  it, 81 of them under `os/` - but the library links only `qor_module qor_host qor_sync qor_thread`
   (`src/platform/CMakeLists.txt`). It links neither `qor_arch` nor `qor_compiler`, the other two
   libs in its own directory.
- The umbrella's `os/` subtree is where per-OS code lives, so a hook on a leaf under it is filed against
  `qor_platform`: `commit:0e75ca3be4` changed `src/platform/os/windows/io/network/socket.cpp` (the
  `winqor_sockets` leaf), moving its `SetRecvTimeout`/`SetSendTimeout` to `DWORD` millisecond values - a
  change to a sibling target, not to the registry this library compiles. `commit:bac2e58445` lands the
  same way - the Windows `api_layer/kernel` and `io/filesystem/pipe` leaves. `commit:ed5cb9a4af` - the
  Windows `api_layer/setup` leaf (`winqor_api_setup`). `commit:07859d4411` - the Windows `api_layer/registry`
  leaf (`winqor_api_registry`). `commit:2ec3c27e8e` - the Windows `api_layer/bthprops` and `io/bluetooth`
  leaves (`winqor_api_bthprops`, `winqor_bluetooth`). `commit:f279e151fa` lands the same way - the Windows
  `io/bluetooth` and `ui/widgets` leaves, and the `api_layer` gained an `advapi` leaf (`winqor_api_adv`,
  `src/platform/os/windows/api_layer/advapi/CMakeLists.txt`) since - all sibling targets, not the registry.

## Failure modes

- It is the widest platform dependency in the tree: 84 `CMakeLists.txt` files under `src/`, `test/`
  and `examples/` name it, from `qor_application`
  (`src/framework/app/application/CMakeLists.txt`) to `qor_socketconnector`
  (`src/components/io/pipeline/connectors/socketconnector/CMakeLists.txt`), and `ThePlatform` has 104
  matches across those trees, `qor::app::Application` among its callers
  (`src/framework/app/application/application.h`). Changing its header rebuilds the framework.
- The `QOR_PLATFORM` private definition gates nothing. `qor_pp_module_interface( _X )` expands to
  `qor_pp_if(qor_pp_is_empty(_X), qor_pp_import, qor_pp_export)`
  (`src/configuration/configuration.h#qor_pp_module_interface`): the token only has to be non-empty, so
  the name carries no switch and every `QOR_PLATFORM` site compiles to `__declspec(dllexport)`
  (`src/platform/compiler/msvc/msvc.h`). A green judge therefore proves the registry compiles, not that
  export/import is being chosen per library.