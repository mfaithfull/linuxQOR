---
Type: Plan
Title: "Client integration test against the built-in server"
Parent: ../plan.md
Level: 1
Cursor: 4
Items:
  - Title: Write the in-process test server harness
    Status: Done
    Content:
  - Title: Write the end-to-end verb and keep-alive tests
    Status: Done
    Content:
  - Title: Register the integration sources in the test target
    Status: Done
    Content:
  - Title: Acceptance gate for the whole tree
    Status: Done
    Content:
---

## Goal

`QORTestHTTPClient` runs the built-in server in-process on a loopback port and drives the real facade through GET/POST/PUT/DELETE plus a second request on one kept-alive connection — the acceptance gate for the whole plan.

## Context

Inherited from the parent plan: .NET-`HttpClient`-shaped REST facade over the qor_http client parts. Locked decisions D62-D69. Sibling items: Promote the prototype; Base address; Verb coverage; Keep-alive/sink re-arm; Result/error model; Timeouts (all land first — this is item 7, the last).

Evidence: `NetworkServer(port, protocol)` is a bind/listen/accept Workflow (`src/components/io/network/server/netserver.h:23-56`, target `qor_netserver` SHARED); the model for wiring it is `examples/advanced/httpserver` (Application + role + `HTTPProtocol`); `HTTPFilter` serves `/` → `/index.html` and decides keep-alive per request (`server/httpservicefilter.cpp:123-139,141-143`); known caveat (`docs/future/PossibleProtocols.md`): `NetworkServer::accept` has no re-arm or quit path (`netserver.cpp:100,144`) — the harness runs the workflow on a detached thread and lets process exit end it; backlog 2 is fine for sequential test calls.

## Decisions

Inherited: D62-D69.

Local: the harness binds a fixed high loopback port (e.g. 18080) rather than an ephemeral one, since `NetworkServer` takes the port in its ctor and reports no bound port; a bind failure fails the test fast. The server side is the unmodified built-in `HTTPProtocol`/`HTTPFilter` — no test-only server code beyond the harness.

## Write the in-process test server harness

New `test/components/io/network/clients/http/test_testserver.{h,cpp}`: one class — construct `NetworkServer(18080, new_ref<HTTPProtocol>())`, run its workflow on a detached worker thread, expose `Port()`; constructor starts it, destructor is a no-op (accept has no quit path; process exit ends it).

## Write the end-to-end verb and keep-alive tests

New `test/components/io/network/clients/http/test_httpclient_integration.cpp`: against the harness — `Get("/")` returns 200 with body and headers; `Post`/`Put`/`Delete` reach the filter and return a parsed status (the built-in filter's method handling decides which are 200/404 — assert parsed status, not invented ones); a second `Get` on the same `HTTPClient` succeeds on one connection (keep-alive); `Connection: close` header on a call leads to disconnect-then-reconnect on the next.

## Register the integration sources in the test target

Add `test_testserver.{h,cpp}` and `test_httpclient_integration.cpp` to `QORTestHTTPClient` in `test/components/io/network/clients/http/CMakeLists.txt`; extend `qor_libraries` with `qor_netserver qor_workflow qor_role qor_application qor_thread` per the `qor_netserver` link set.

## Acceptance gate for the whole tree

`cmake --build cmakebuild --target QORTestHTTPClient`; run it. Stop condition: `[OK](n/n) exit=0` with the integration cases green — this is the tree's acceptance gate; on pass the root plan is terminal and `## Handoff` points at `/implement` starting at `PromotePrototype`.

## Resolution (28 Nov 2026)

The in-process harness is green: `[OK](28/28) exit=0`, verified over 10 consecutive runs. The earlier "unknown exception" and the case-4 failure were two real gaps, both now fixed in `src/`:

- **Client response never carried the server's persistence decision.** The response grammar parses `Connection` only as a header; `HTTPResponse::m_keepAlive` kept its default `true`, so the facade's `!KeepAlive()` drop (`httpclient.cpp:180`) never fired and case 4 (`Connection: close` reconnect) failed. Fix: `HTTPSink::ApplyKeepAlive()` (`client/responsesink/sink.cpp`) derives `KeepAlive` from the parsed version + `Connection` header on extraction, mirroring the server filter's RFC 9112 decision.
- **A flyer from `m_client.Send()` escaped to the main thread.** `Connect`/`Receive` were wrapped in `try/catch(qor::ErrorBase)` but `Send` was not; an unresolved flyer escalated to Serious and `abort()`ed the process (exit 3, no output, since the integration suite can register before the verb suite). Fix: wrap both `m_client.Send()` calls in `httpclient.cpp`.

Harness wiring that made the in-process server coexist with the sync client: subsystems (`Sockets`, `FileSystem`) and flyer handlers installed in `main()` before the `AppBuilder` (matching `examples/advanced/httpserver`), with `qor_pp_module_requires(IFileSystem)`/`(LogAggregatorService)` added so the subsystem and feature implementations are imported; `HTTPTestRole` adds `ThreadPool` + `async::Service` + `LogAggregatorService`; one process-lifetime `TestHttpServer`. The server thread's `DefaultLogHandler` swallows all levels (`Forward(false).WriteToStandardOutput(false)`) so session-thread Debug chatter doesn't slow the timing-sensitive read-timeout case. The accept loop has no quit path, so the runable ends the process with `std::_Exit(rc)` after flushing — `Role::Shutdown` would otherwise escalate the async-service shutdown flyer to an abort.
