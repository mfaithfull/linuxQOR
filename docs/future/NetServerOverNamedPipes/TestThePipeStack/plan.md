---
Type: Plan
Title: "Test the pipe stack"
Parent: "../plan.md"
Level: 1
Cursor: 0
Items:
  - Title: Create the QORTestPipes CMakeLists
    Status: Atomic
    Content:
  - Title: Create the QORTestPipes main.cpp with Role
    Status: Atomic
    Content:
  - Title: Add the WIN32-guarded add_subdirectory to test/CMakeLists.txt
    Status: Atomic
    Content:
  - Title: win::Pipe unit tests
    Status: Atomic
    Content:
  - Title: Connector loopback test
    Status: Atomic
    Content:
  - Title: jip-over-pipe integration test
    Status: Atomic
    Content:
  - Title: Build and run the QORTestPipes gate
    Status: Atomic
    Content:
---

## Goal

A Windows-only `QORTestPipes` app proving the whole stack: platform `win::Pipe`, the rebuilt connector over loopback, and jip/jsonrpc served by `PipeServer` over a pipe.

## Context

Parent goal: a `qor_pipeserver` component serving pipeline protocols over Windows named pipes on a repaired `io::Pipe` family with IOCP plumbing. Locked decisions (see root `## Decisions`): one new `QORTestPipes` app under `test/components/io/pipes/`, `add_subdirectory` guarded by `if(WIN32)` — the repo's first target-level platform guard (user decision 2 Dec 2026); `WaitNamedPipeW` retry is 3 attempts at 500 ms hardcoded; single factory shape with `io::Pipe::cClientOpen` selecting the client open. Siblings: Repair the winqor Pipe platform class; Add async connect to the IOCP layer; Complete the framework Pipe contract; Rebuild PipeConnector as a SocketConnector mirror; Build the qor_pipeserver component; Ship a pipe example app.

Facts (verified 2 Dec 2026): test app recipe verbatim in `test/components/protocols/jip/CMakeLists.txt`: `set(target QORTestJip)`, `include(cmake/flags.cmake)`, `add_executable`, `qor_libraries` list, `if(CMAKE_SYSTEM_NAME MATCHES Windows)` link split (`winqor_api_kernel winqor_filesystem winqor_thread winqor_common winqor_sockets winqor_asyncioservice`), `if (WIN32)` POST_BUILD `$<TARGET_RUNTIME_DLLS>` copy. `test/CMakeLists.txt:129-148` adds subdirectories unconditionally — no platform guard exists anywhere at target level. Role wiring `test/components/protocols/jip/main.cpp:32-57`: `JipTestRole : qor::app::Role` with `IRole::AddFeature<thread::ThreadPool>` (`SetThreadCount(4)`), `IRole::AddFeature<io::async::Service>` (`PoolInstancer::SetPoolSize<io::async::Context>(8)`), `IRole::AddFeature<LogAggregatorService>`; `qor_pp_module_requires(ICurrentThread|Sockets|AsyncIOService|IFileSystem|LogAggregatorService)` L19-23; `main` L59-86 adds subsystems then `AppBuilder().Build<Application>("Test Jip")(qor_unlocked).SetRole<JipTestRole>().Run([...]{ qor::test::Factory::Instance().main(argc, argv); std::_Exit(rc); })`. Integration shape `test_jipintegration.cpp`: `TestEchoHandler`/`TestAddHandler` (`IJipHandler::Handle`), shared `static TestJipServer server(18090)` L255, detached `m_server->Run()` thread L194-201, `WaitUntilListening()` probe L215-249, client helpers `ConnectClient`/`SendAll`/`ReadOneResponse` L263-328, cases L347-428 (sum assert, keep-alive second request, notification silence). `test_testserver.{h,cpp}` is the same pattern for HTTP.

## Decisions

- One app, three test files (unit / connector loopback / jip integration); `test/CMakeLists.txt` gets `if(WIN32) add_subdirectory(components/io/pipes) endif()` — first target-level platform guard, accepted deliberately.
- Pipe names per test use a fixed unique prefix (e.g. `qortest/<case>`) to avoid collisions; no port-style contention concerns.
- The `qor_pp_module_requires` list includes `Pipe` (not `Sockets`) so the `ImplementsPipe()` linker probe (win pipe.cpp:20) is actually exercised.
- The busy/full-server retry test creates its server with `maxInstances = 1` and fills it; the 3×500 ms retry is hardcoded (injection Deferred).
- The jip integration test mirrors `test_jipintegration.cpp` case-for-case (echo/add sum, keep-alive second request, notification silence) with the client opening the pipe through `PipeConnector::ConnectToName`.

## Create the QORTestPipes CMakeLists

Create `test/components/io/pipes/CMakeLists.txt` (copy the jip recipe: `QORTestPipes`, `qor_libraries` incl. `qor_pipeconnector qor_pipeserver qor_jip qor_jsondata`, Windows link set, POST_BUILD DLL copy).

## Create the QORTestPipes main.cpp with Role

Create `test/components/io/pipes/main.cpp` (Role per `main.cpp:32-57`, `qor_pp_module_requires(ICurrentThread|AsyncIOService|IFileSystem|Pipe|LogAggregatorService)` — no `Sockets`).

## Add the WIN32-guarded add_subdirectory to test/CMakeLists.txt

Edit `test/CMakeLists.txt`: add `if(WIN32) add_subdirectory(components/io/pipes) endif()` beside the existing subdirectory adds (L129-148).

## win::Pipe unit tests

Create `test_winpipe.cpp`: create server instance + client open in-process through the factory (`io::Pipe::Open` with `cClientOpen`), exchange bytes, assert EOF (`Read` → 0) after client closes the far end, assert the `WaitNamedPipe` retry against a `maxInstances = 1` server whose single instance is taken, assert `Connect` success on the `ERROR_PIPE_CONNECTED` race.

## Connector loopback test

Create `test_pipeconnector.cpp`: in-process server pipe instance + `PipeConnector` session-mode connect on one side, client `PipeConnector` on the other, both wired into a Push pipeline through an echo filter; assert round-trip bytes and `OnEndOfData` on close.

## jip-over-pipe integration test

Create `test_jipoverpipe.cpp` mirroring `test_jipintegration.cpp`: shared `static` `PipeServer` on a fixed pipe name with `JipProtocol` + echo/add handlers, detached `Run()`, client over `PipeConnector`; same three cases and asserts.

## Build and run the QORTestPipes gate

Build `QORTestPipes` and run it green from its own Debug directory (YAML-gate convention: exe's own directory, all cases pass).
