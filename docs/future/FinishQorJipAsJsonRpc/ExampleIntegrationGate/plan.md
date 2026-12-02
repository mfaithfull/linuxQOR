---
Type: Plan
Title: "Example and integration gate"
Parent: ../plan.md
Level: 1
Cursor: 4
Items:
  - Title: Write the jsonrpcserver example skeleton
    Status: Atomic
    Content:
  - Title: Add the echo and add handlers
    Status: Atomic
    Content:
  - Title: Write the in-process integration test
    Status: Atomic
    Content:
  - Title: Acceptance gate
    Status: Atomic
    Content:
---

## Goal

A runnable `examples/advanced/jsonrpcserver` proves the library end-to-end, and an in-process `QORTestJip` integration case over a real loopback socket is the acceptance gate for the whole tree.

## Resume

Execute from item 0. Item 1 the buildable example skeleton, item 2 the handlers, 3 the integration test, 4 the gate.

## Context

Inherited from the parent plan (`docs/future/FinishQorJipAsJsonRpc/plan.md`): finish qor_jip as a JSON-RPC over TCP library on the qor_http pattern. Locked decisions D87-D93. Siblings: all library work is done — buildable skeleton, model objects, server parse/generate/dispatch, client response filter; `QORTestJip` stands at `[OK](15/15)`.

Evidence: the example shape to copy is `examples/intermediate/server/` (38-line `main.cpp`: platform subsystems, `AppBuilder()...RunWorkflow(new_ref<NetworkServer>(port, new_ref<EchoProtocol>()))`, module files `server.{h,cpp}`/`serverrole.{h,cpp}`) — jip needs no TLS or dual-server machinery, so it follows the intermediate example, not the advanced one, plus `AddMethod` registration from the httpserver example (`main.cpp:51-54`). Registration: `examples/advanced/CMakeLists.txt` currently `add_subdirectory(httpserver)`. The in-process server test pattern: the httpclient tree's `IntegrationTest` (`docs/future/httpclient/IntegrationTest/plan.md`) runs `NetworkServer` + protocol on a loopback port inside the test exe — its local decision binds a **fixed high port** (18080) because `NetworkServer` takes the port in its ctor and reports no bound port, and its Resolution records the harness wiring (subsystems + flyer handlers in `main()`, detached server thread, `std::_Exit` at the end); the jip client side is a raw platform socket (no facade yet, D89) whose received bytes are parsed with the client response filter or the `jsonreader.h` idiom.

## Decisions

Inherited: D88 (example links `qor_jip`, no rename), D89 (raw-socket client in the test, not a facade), D91 (the integration test's malformed-input behaviour is not re-tested here — dispatch already covers it), D78 (`cmakebuild`), D69.

Local: the example registers one `echo` handler (result = params verbatim) and one `add` handler (numeric params summed) to prove params access, listens on port 5090, plain TCP only (TLS deferred); the integration test binds a fixed high loopback port (18090, mirroring the httpclient harness decision — `NetworkServer` reports no bound port), not 5090, and uses a 2 s client recv timeout as the notification read window (the 30 s session idle timeout is far too long for a test).

## Write the jsonrpcserver example skeleton

New `examples/advanced/jsonrpcserver/`: module files `jsonrpcserver.{h,cpp}` + `jsonrpcserverrole.{h,cpp}` copied from `examples/intermediate/server/`, `CMakeLists.txt` linking `qor_jip qor_netserver qor_jsondata` + the standard module libs (pattern: `examples/advanced/httpserver/CMakeLists.txt`), `main.cpp` (platform `Sockets`/`FileSystem`, `DefaultErrorHandler`/`DefaultLogHandler`, `new_ref<JipProtocol>()`, `RunWorkflow(new_ref<NetworkServer>(5090, protocol))` — no handlers yet), and register `add_subdirectory(jsonrpcserver)` in `examples/advanced/CMakeLists.txt`.

Stop: re-read shows the registration line; `cmake --build cmakebuild --target jsonrpcserver` exits 0 and `jsonrpcserver.exe` exists.

## Add the echo and add handlers

New `examples/advanced/jsonrpcserver/handlers.{h,cpp}` (2 units): `EchoHandler` (result = params verbatim) and `AddHandler` (numeric params summed) implementing `IJipHandler`; wire `AddMethod("echo", ...)` + `AddMethod("add", ...)` into `main.cpp` before `RunWorkflow` (D71 construction-time registration). D69: two small example handlers may share the example TU pair.

Stop: re-read shows both `AddMethod` calls in `main.cpp`; `cmake --build cmakebuild --target jsonrpcserver` exits 0.

## Write the in-process integration test

New `test/components/protocols/jip/test_jipintegration.cpp` (1 unit; add to `QORTestJip` sources): start `NetworkServer` + `JipProtocol` (echo + add handlers registered) on fixed loopback port 18090 in-process (Sockets subsystem, flyer handlers, detached server thread, `std::_Exit` end — all per the httpclient IntegrationTest Resolution); connect a raw client socket; three cases — (1) send `{"jsonrpc":"2.0","method":"add","params":[2,3],"id":1}` (no trailing newline), recv, parse with `JipResponseFilter`/reader, assert `result == 5`; (2) send a second request on the same socket, assert the second response (keep-alive pumping); (3) send a notification, assert no bytes arrive within a 2 s recv timeout.

Stop: the test file contains the three named cases.

## Acceptance gate

`cmake -S . -B cmakebuild`; `cmake --build cmakebuild --target QORTestJip jsonrpcserver`; run `QORTestJip.exe` from its build dir; rebuild and run the base suite `cmake --build cmakebuild --target QORTest --config Debug` from `cmakebuild/test/Debug` (D78, `generator/status.md` run recipe).

Stop: `QORTestJip` prints `[OK](18/18)` exit 0; base `QORTest` prints `[OK](678/678)` exit 0 (no regression from the new `qor_jip` target and test); `jsonrpcserver.exe` launches and accepts a connection (manual smoke: one `add` call returns `result: 5`).
