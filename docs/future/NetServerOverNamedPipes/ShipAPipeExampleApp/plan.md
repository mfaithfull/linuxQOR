---
Type: Plan
Title: "Ship a pipe example app"
Parent: "../plan.md"
Level: 1
Cursor: 5
Items:
  - Title: Add the WIN32-guarded add_subdirectory to examples/advanced
    Status: Atomic
    Content:
  - Title: Create the pipeserver CMakeLists and purpose.md
    Status: Atomic
    Content:
  - Title: Create the pipeserver app class
    Status: Atomic
    Content:
  - Title: Create main.cpp role handlers with pipe name from argv
    Status: Atomic
    Content:
  - Title: Build and run the example gate
    Status: Atomic
    Content:
---

## Goal

An `examples/advanced/pipeserver` app demonstrating the jip/jsonrpc protocol served over a named pipe, mirroring `jsonrpcserver`, with the socket example untouched.

## Context

Parent goal: a `qor_pipeserver` component serving pipeline protocols over Windows named pipes on a repaired `io::Pipe` family with IOCP plumbing. Locked decisions (see root `## Decisions`): Windows only; `PipeServer` ctor takes the full pipe name and builds the `\\.\pipe\`-prefixed `Index`; the example takes the pipe name from argv; the gate is background server + client snippet + kill — clean shutdown via a jip server-side command is a later change (user decision 2 Dec 2026). Siblings: Repair the winqor Pipe platform class; Add async connect to the IOCP layer; Complete the framework Pipe contract; Rebuild PipeConnector as a SocketConnector mirror; Build the qor_pipeserver component; Test the pipe stack.

Facts (verified 2 Dec 2026): `examples/advanced/CMakeLists.txt:1-2` adds `httpserver`, `jsonrpcserver`. `jsonrpcserver/main.cpp` (45 lines): `qor_pp_module_requires(Sockets|AsyncIOService|LogAggregatorService|IFileSystem|ICurrentThread)` L20-24; `qor_pp_implement_module(JsonRpcServer::Name)` L26; `int main()` with no argv (port hardcoded 5090); subsystems L30-31; protocol L39-41 `new_ref<JipProtocol>()` + `AddMethod("echo"/"add", handler)`; L43-44 `AppBuilder().Build<JsonRpcServer>(JsonRpcServer::Name)(qor_unlocked).SetRole<JsonRpcServerRole>().RunWorkflow(new_ref<NetworkServer>(5090, jsonRpcProtocol))`. `jsonrpcserver.h:11-23` `JsonRpcServer : qor::Application` with `qor_pp_declare_app_class`/`qor_pp_declare_singleton`; `jsonrpcserver.cpp:7` `qor_pp_redirect_app_class`. `jsonrpcserverrole.cpp:14-48` `Setup()`: `AddFeature<thread::ThreadPool>` (`SetThreadCount(8)` + name), `AddFeature<async::Service>` (`SetPoolSize<async::Context>(2)`), `AddFeature<LogAggregatorService>` (file/stdout forwarding), `Shutdown()` L50-61. CMakeLists (46 lines): `add_executable(main.cpp jsonrpcserver.cpp jsonrpcserverrole.cpp handlers.cpp)`, `portable_libraries` L13-16, `os_libraries` Windows split L22-25, `if (WIN32)` DLL copy L29-46. `handlers.{h,cpp}` carry the echo/add `IJipHandler`s.

## Decisions

- Example name `pipeserver`; reuses `jsonrpcserver`'s `handlers.{h,cpp}` shape (copy, not share — examples stay self-contained).
- `main(int argc, char** argv)`: pipe name from `argv[1]`, default `qorexample/jsonrpc` when absent — the one deliberate divergence from the socket example (which hardcodes its port).
- Windows-only example: `add_subdirectory(pipeserver)` guarded by `if(WIN32)` in `examples/advanced/CMakeLists.txt`.
- Gate (user decision 2 Dec 2026): start the server in the background, run a client snippet in the `QORTestPipes` client shape (jip `echo`/`add` over the named pipe), assert the responses, kill the server. A clean server-side shutdown command in the jip protocol is Deferred.

## Add the WIN32-guarded add_subdirectory to examples/advanced

Edit `examples/advanced/CMakeLists.txt`: add `if(WIN32) add_subdirectory(pipeserver) endif()` beside the existing adds (L1-2).

## Create the pipeserver CMakeLists and purpose.md

Create `examples/advanced/pipeserver/CMakeLists.txt` (copy the jsonrpcserver recipe, Windows `os_libraries` incl. `qor_pipeserver qor_pipeconnector`, no Linux branch) and `examples/advanced/pipeserver/purpose.md`.

## Create the pipeserver app class

Create `examples/advanced/pipeserver/pipeserver.{h,cpp}` app class (`qor_pp_declare_app_class`/`qor_pp_declare_singleton`/`qor_pp_redirect_app_class` mirroring `jsonrpcserver.{h,cpp}`).

## Create main.cpp role handlers with pipe name from argv

Create `examples/advanced/pipeserver/main.cpp` (argv pipe name per the Decisions, `qor_pp_module_requires(AsyncIOService|LogAggregatorService|IFileSystem|ICurrentThread|Pipe)` — no `Sockets`), `pipeserverrole.{h,cpp}` (copy `jsonrpcserverrole` Setup/Shutdown), and `handlers.{h,cpp}` (copy echo/add); wire `RunWorkflow(new_ref<PipeServer>(pipeName, jsonRpcProtocol))`.

## Build and run the example gate

Build `pipeserver`; run it in the background, drive a jip `echo`/`add` request over the named pipe with a client snippet in the `QORTestPipes` client shape, confirm the expected responses, then kill the server (Decisions: clean shutdown command Deferred).
