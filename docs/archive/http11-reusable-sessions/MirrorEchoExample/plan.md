---
Type: Plan
Title: "Mirror the echo example"
Parent: "../plan.md"
Level: 1
Cursor: 5
Items:
  - Title: Add the HTTPServer app class
    Status: Atomic
    Content:
  - Title: Add the HTTPServerRole
    Status: Atomic
    Content:
  - Title: Rewrite main.cpp and delete HTTPServerApp
    Status: Atomic
    Content:
  - Title: Update the example CMakeLists
    Status: Atomic
    Content:
  - Title: Build and smoke test the example
    Status: Atomic
    Content:
---

## Goal

Restructure `examples/advanced/httpserver` into a file-for-file copy of `examples/intermediate/server` with `HTTPProtocol` on port 5080 as the only protocol delta.

## Context

- Parent goal: make `examples/advanced/httpserver` a near-copy of `examples/intermediate/server` (HTTPProtocol instead of EchoProtocol) and make the HTTP server speak HTTP/1.1 correctly over persistent connections, where one session, pipeline and filter are reused across every request on a connection.
- Parent decisions inherited: H1 (example parity is mechanical: `HTTPServer` app class + `HTTPServerRole` with logging wired in `Setup` as `ServerRole::Setup` does, `main.cpp` ending in `RunWorkflow(new_ref<NetworkServer>(5080, new_ref<HTTPProtocol>()))`; deltas are port 5080, `HTTPProtocol`, async::Context pool size); H2 (do not touch the session skeleton).
- Sibling items: `Frame the request body`, `Apply connection policy`, `Drive sessions asynchronously`.
- Echo example files: `examples/intermediate/server/{main.cpp,server.h,server.cpp,serverrole.h,serverrole.cpp,CMakeLists.txt}`. Current httpserver example has only `httpserverapp.{h,cpp}` + `CMakeLists.txt`; its bespoke `Run()`/`UseAggregatedLogging()` wrapper (`httpserverapp.cpp:77-137`) is what gets deleted.

## Decisions

- M1: New files are `httpserver.h`, `httpserver.cpp`, `httpserverrole.h`, `httpserverrole.cpp` in `examples/advanced/httpserver`, mirroring `server.*`/`serverrole.*` name-for-name.
- M2: `HTTPServerRole::logTag` stays `"httpserver"`; `Setup` copies `ServerRole::Setup` (`serverrole.cpp:14-48`) with `thread::ThreadPool` count 8 and `PoolInstancer::SetPoolSize<async::Context>(3)` (the current example's value, `httpserverapp.cpp:65`, not echo's 2).
- M3: `main.cpp` mirrors `examples/intermediate/server/main.cpp` exactly except: `HTTPServer`/`HTTPServerRole`, `#include "src/components/protocols/http/protocol.h"`, `using namespace qor::components::protocols::http`, and `RunWorkflow(new_ref<NetworkServer>(5080, new_ref<HTTPProtocol>()))`.

## Add the HTTPServer app class

Create `examples/advanced/httpserver/httpserver.h` and `httpserver.cpp` as copies of `examples/intermediate/server/server.h`/`server.cpp` with `Server` renamed to `HTTPServer`, `Name` = `"QOR HTTP Server"`, and the include guard renamed. No `Run()`, no logging members: the app class is the bare `qor::Application` subclass with `qor_pp_declare_app_class` and `qor_pp_declare_singleton`.

## Add the HTTPServerRole

Create `httpserverrole.h`/`httpserverrole.cpp` as copies of `serverrole.h`/`serverrole.cpp`: `Setup` adds the `thread::ThreadPool` (8 threads, main thread named), `async::Service` (`SetPoolSize<async::Context>(3)` per M2) and `LogAggregatorService` features with the `DefaultLogHandler` forward-signal connect and `WriteToFileSystem(logPath, logTag)` wiring; `Shutdown` disconnects. `logTag` = `"httpserver"`.

## Rewrite main.cpp and delete HTTPServerApp

Write `examples/advanced/httpserver/main.cpp` per M3: subsystems `Sockets` + `FileSystem`, `DefaultErrorHandler` + `DefaultLogHandler(Level::Debug)` to stdout, `qor_pp_module_requires` block, `qor_pp_implement_module(HTTPServer::Name)`, and the `AppBuilder().Build<HTTPServer>(HTTPServer::Name)(qor_unlocked).SetRole<HTTPServerRole>().RunWorkflow(new_ref<NetworkServer>(5080, new_ref<HTTPProtocol>()))` chain. Delete `httpserverapp.h` and `httpserverapp.cpp`.

## Update the example CMakeLists

Point `examples/advanced/httpserver/CMakeLists.txt` `add_executable` at `main.cpp httpserver.cpp httpserverrole.cpp`. Align the library list with the echo example's (`examples/intermediate/server/CMakeLists.txt:13-25`) keeping what the HTTP example additionally needs (`qor_generator`); drop the response-file `SET` lines if the echo example builds without them.

## Build and smoke test the example

Configure/build the `httpserver` target, run it, and check `curl http://localhost:5080/` returns the `Hello, World!` response and the log files appear under the `httpserver` log path. Stop condition: the example builds and serves one request with the new file layout.
