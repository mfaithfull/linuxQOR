---
Type: Plan
Title: "HTTPClient: a .NET-CLR-style REST client over the qor_http client parts"
Parent:
Level: 0
Cursor: 7
Items:
  - Title: Promote the curlike prototype to a built component
    Status: Refined
    Content: ./PromotePrototype/plan.md
  - Title: Base address and per-request URI resolution
    Status: Refined
    Content: ./BaseAddress/plan.md
  - Title: Verb coverage and generic Send
    Status: Refined
    Content: ./VerbCoverage/plan.md
  - Title: Keep-alive, sink re-arm and receive loop
    Status: Refined
    Content: ./KeepAliveClient/plan.md
  - Title: Result and error model
    Status: Refined
    Content: ./ResultErrorModel/plan.md
  - Title: Timeouts
    Status: Refined
    Content: ./Timeouts/plan.md
  - Title: Client integration test against the built-in server
    Status: Refined
    Content: ./IntegrationTest/plan.md
---

## Goal

Give qor an `HTTPClient` object in the shape of the .NET CLR's `HttpClient`: set a target address once (scheme/host/port), then make REST-style calls — `Get`, `Post`, `Put`, `Delete`, `Head`, `Options` (the REST-compatible subset of curl) — each returning a response object with status, headers and body. This plan records the gap between what `src/components/protocols/http/client` already provides and that façade.

## Resume

Tree terminal (refined 28 Nov 2026): all seven items `Refined`, each child plan holds only `Atomic` items. Decisions confirmed by the user and promoted to `docs/agent/DECISIONS.md` D62–D69 (the old local D1–D5 proposals are superseded). Execute pre-order from Cursor 0: items 1–4 are the first milestone (a working keep-alive GET/POST), 5–6 hardening, 7 the acceptance gate.

## Context

What already exists on the client side (all tested in isolation):

- `HTTPRequest` (`src/components/protocols/http/request/request.h:31`) is a full request model: method, real `URI` (qor_uri) with the four RFC 9110 target forms (`request.h:23-29`, `GetRequestTarget` `:69-82`), headers, trailers, body, version, and query helpers `AppendQueryParams`/`ParamsToQueryStr` (`:235-236`).
- `HTTPRequestGenerator` + state machine (`client/requestgenerator/state.h`) serializes an `HTTPRequest` to wire bytes: request line, caller headers, and the RFC-required ones the caller omitted — `Host` derived from the URI authority (`HostFieldValue` `state.h:75-92`, emitted `:302-310`), auto `Content-Length` (`:296-300`), chunked framing with trailers (`:288-295`, `RequestGenBody` `:441-493`). Buffer-resumable via `Context::HasSpace`.
- `HTTPSource` (`client/requestsource/source.h:18`, `source.cpp:19-24`) is the `pipeline::Source` that wraps the generator.
- The response grammar (`client/responseparser`) parses status line, fields and body, with full body-framing decision logic — Forbidden / Chunked / Content-Length / UntilEOS (`bodytoken.cpp:299-416`).
- `HTTPSink` (`client/responsesink/sink.h:20`, `sink.cpp`) is the `pipeline::Sink` that feeds the parser and exposes `GetResponse()`/`IsComplete()`.
- `NetworkClient` (`src/components/io/network/client/netclient.h:71-93`) is the protocol-agnostic socket client: `Configure(host,port,...)`, `Connect`, `Send` (reset + one `PumpSome` on the request pipeline, `:31-38`), `Receive` (same on the response pipeline, `:40-47`), `Disconnect`; the protocol object is only null-checked at `Connect` (`netclient.cpp:57-69`).
- A working prototype of the facade exists, unbuilt: `examples/experimental/curlike/httpclient.{h,cpp}` — `HTTPClient` holding `NetworkClient` + `HTTPSource` + `HTTPSink` + two `ByteBuffer`s, wired in the ctor (`httpclient.cpp:29-42`), `Send(req)`/`Receive()` (`:49-68`), GET overloads mirroring cpp-httplib signatures (`httpclient.h:53-148`). It is not in `examples/experimental/CMakeLists.txt` (only `flow`, `osspecific`, `resourced` are added).
- Unit tests exist for the parts: `QORTestHTTPRequestGen`, `QORTestHTTPResponseParse`, `QORTestHTTPResponseSink` (`test/components/protocols/http/CMakeLists.txt`). No client integration test.
- Dead legacy to ignore or delete: `src/components/io/network/clients/http/` is a cpp-httplib port (`client.h:55` `HTTPClient` with `Get/Post/Put/Patch/Delete/Options/send` and the full curl-ish setter set). It is not built — `clients/CMakeLists.txt` contains only `#add_subdirectory(socket)` — and its includes (`protocols/http/result.h`, `datasink.h`, `forms.h`) no longer exist in the tree. Its API surface is, however, the best available statement of the target shape.
- Server side is ahead: `HTTPFilter` now decides keep-alive per request (`server/httpservicefilter.cpp:123-139`) and the response generator emits `Connection`; the client side has no counterpart.

The gap, item by item:

1. **Promote the prototype.** The facade must move out of `examples/experimental/curlike` into a built target with tests. It needs both `qor_http` (source/sink/request) and `qor_netclient` (NetworkClient), so it cannot live inside `qor_http` (which does not link the network client); see D62.
2. **Base address.** The prototype takes host+port per construction and never puts scheme/authority into the request URI, so `HostFieldValue` yields empty and `Host` is only correct if the caller builds the full URI. The facade must parse the base URL once (qor_uri `URIBuilder` exists) and merge each call's path/query into it, so `Get("/things")` produces an origin-form target plus a correct `Host` for free — the .NET `BaseAddress` behaviour.
3. **Verb coverage.** Only GET exists. `Post/Put/Delete/Head/Options/Patch` are thin wrappers over a generic `Send(HTTPRequest)`; the generator already frames bodies (`Content-Length`, chunked) and the sink already parses any response. `Params`-and-headers overloads follow the cpp-httplib signature set already sketched in the dead `clients/http/client.h`.
4. **Keep-alive and receive loop.** Three breaks today: (a) `HTTPSink` latches `m_parseDone` and never re-arms, so one sink cannot read a second response on a persistent connection — it needs the parser re-arm the server filter does (`server/httpservicefilter.cpp:66-68`); (b) `NetworkClient::Receive` pumps once, but a response can span several socket reads — the facade must loop until `HTTPSink::IsComplete()` (completion by body framing, not by EOS, on a kept-alive connection); (c) the prototype calls `Connect()` inside every `Send` and never honours the response's `Connection`/version policy.
5. **Result/error model.** Failures are faked as a response carrying `"Failed to Send"` (`curlike/httpclient.cpp:65-67`, `httpclient.h:104-107`). Define a qor-native `Result { Error error; HTTPResponse response; }` (the dead port's `Error` enum is a vocabulary starting point; qor's error flyers exist) so callers can distinguish DNS/connect/timeout/parse failures from HTTP statuses.
6. **Timeouts.** Only the socket-level `timeout_sec` in `NetworkClient::Configure` exists. The receive loop in item 4 needs a read deadline so a silent server cannot hang a call; connect timeout should be surfaced too.
7. **Integration test.** End-to-end `QORTestHTTPClient`: run the built-in server (`examples/advanced/httpserver` model: `NetworkServer` + `HTTPProtocol`) on a loopback port in-process, then GET/POST/PUT/DELETE against it and assert status, headers, body, and a second request on the same kept-alive connection.

Deferred (explicitly out of the REST subset first pass): TLS/https (server side already has TLS endpoints; client side needs a TLS socket connector — decide separately), redirect following, compression, streaming content receivers / progress callbacks, basic/bearer auth helpers (trivial `AddHeader` once the facade exists).

## Decisions

Confirmed by the user 28 Nov 2026; recorded in `docs/agent/DECISIONS.md`, not restated here:

- D62: facade module home (`qor_httpclient` at `clients/http/`, links `qor_http` + `qor_netclient`; curlike links the module).
- D63: synchronous .NET-style API; base-URL ctor; methods return `Result`; async later.
- D64: one connection per instance, keep-alive default, reconnect-once.
- D65: `HTTPSink::Reset()` re-arm (qor_http published-API change).
- D66: dead cpp-httplib port deleted; `client.h` is the overload checklist.
- D67: minimal first-pass overload surface.
- D68: https seam reserved (scheme parsed, `UnsupportedScheme`, `SecureSocketConnector` named), TLS deferred.
- D69: one substantial class per file.

Deferred (unchanged): TLS/https implementation, redirect following, compression, streaming content receivers / progress callbacks, basic/bearer auth helpers (trivial `AddHeader` once the facade exists).

## Handoff

Root terminal 28 Nov 2026. Execute with `/implement` (or `/to-tickets` to fan out) starting at the deepest complete plan for the chosen item: begin at `./PromotePrototype/plan.md` and follow document order — items 1–4 are the first milestone (a working keep-alive GET/POST), 5–6 hardening, 7 (`./IntegrationTest/plan.md`) the acceptance gate. TLS is a separate plan when needed; its seam is named in D68.

**Tree complete 28 Nov 2026:** all seven items executed. The acceptance gate (`./IntegrationTest/plan.md`) is green — `QORTestHTTPClient` `[OK](28/28) exit=0` over repeated runs, driving the real facade against the built-in `NetworkServer`/`HTTPFilter` in-process. Two `src/` gaps surfaced and fixed by the gate: the client response now derives `KeepAlive` from the parsed `Connection` header (`client/responsesink/sink.cpp` `ApplyKeepAlive`), and `HTTPClient::Send` no longer lets a socket flyer escape to the main thread (`clients/http/httpclient.cpp`). Next work is the deferred set (TLS/https via the D68 seam, redirects, compression, streaming receivers, auth helpers).
