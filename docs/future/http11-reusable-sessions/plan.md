---
Type: Plan
Title: "Support HTTP 1.1 with reusable sessions"
Parent:
Level: 0
Cursor: 3
Items:
  - Title: Mirror the echo example
    Status: Refined
    Content: ./MirrorEchoExample/plan.md
  - Title: Frame the request body
    Status: Refined
    Content: ./FrameRequestBody/plan.md
  - Title: Apply connection policy
    Status: Refined
    Content: ./ApplyConnectionPolicy/plan.md
  - Title: Drive sessions asynchronously
    Status: Refined
    Content: ./DriveSessionsAsync/plan.md
---

## Goal

Make `examples/advanced/httpserver` a near-copy of `examples/intermediate/server` (HTTPProtocol instead of EchoProtocol) and make the HTTP server speak HTTP/1.1 correctly over persistent connections, where one session, pipeline and filter are reused across every request on a connection.

## Resume

All four items are `Refined`; the tree is terminal. Execution starts at Cursor 0 with `./MirrorEchoExample/plan.md` and proceeds in document order; each child plan holds its own Atomic items and its own Cursor.

## Context

- Request: the http server example at `examples/advanced/httpserver` should be almost identical to the echo server example at `examples/intermediate/server`; the only difference is `HTTPProtocol` instead of `EchoProtocol`. We need a proposal for how to support HTTP 1.1 with reusable sessions.
- The session object is already reused across requests on one TCP connection. `NetworkServer`'s accept loop (`src/components/io/network/server/netserver.cpp:82-106`) posts each accepted socket to a pool thread that runs one `NetworkSession` (`netserver.cpp:112-138`). `NetworkSession` (`src/components/io/network/server/netsession.h:23-91`) has states `connected -> running -> disconnect`; `Workflow::Run` (`src/framework/app/workflow/workflow.cpp:52-55`) re-enters the current state until `SetState`/`SetComplete`, so `running` self-loops, calling `m_pipeline->PumpSome(...)` (`netsession.h:48`) and leaving to `disconnect` only when a read returns 0 bytes or fails. `HTTPFilter` re-arms its parser after each complete request (`src/components/protocols/http/filter.cpp:48-49`), exactly like `EchoServiceFilter` (`src/components/protocols/echo/echoservicefilter.cpp:56-57`). The reusable-session skeleton exists; HTTP/1.1 correctness is blocked by framing and policy gaps, not the session model.
- The request grammar is `request-line *( field-line ) CRLF` (`src/components/protocols/http/server/requestparser/requesttoken.cpp:16-26`): it stops at the blank line and never consumes the body.
- The response generator already emits `Content-Length`, `Date` and chunked framing (`src/components/protocols/http/server/responsegenerator/state.h:277-320`) but not `Connection`.
- `SocketSource::ReadBytes` calls a blocking `Receive` (`src/components/io/pipeline/connectors/socketconnector/socketsource.cpp:21`), so each connection pins a pool thread for its whole life; the `async::Context::Session` is already plumbed into the socket (`netserver.cpp:38`, `netsession.h:39`).

## Decisions

- H1: Example parity is mechanical. Replace the bespoke `HTTPServerApp` Run/logging wrapper with an `HTTPServer` app class plus an `HTTPServerRole` (logging wired in `Setup` as `ServerRole::Setup` does), and a `main.cpp` that ends in `RunWorkflow(new_ref<NetworkServer>(5080, new_ref<HTTPProtocol>()))`. The only deltas from the echo example are port `5080`, `HTTPProtocol`, and the `async::Context` pool size.
- H2: Do not change the session skeleton in the framing/policy phases. One socket -> one `NetworkSession` -> one `SessionPipeline` -> one `HTTPFilter`, reused across requests, is the model to keep.
- H3: Body framing lives in `HTTPFilter` before the parser re-arm. A request is "complete" only once headers and body are consumed, so the stream sits at the next request line before the connection is reused.
- H4: Keep-alive is decided per request from version and the `Connection` header; the server emits `Connection` in the response and closes on its own when keep-alive is off, when `maxRequestsPerConnection` is hit, or on idle timeout.
- H5: Async, event-driven sessions are a separate final phase; they decouple connection count from thread count and are not required for HTTP/1.1 correctness on the current thread-per-connection model.

## Mirror the echo example

Restructure `examples/advanced/httpserver` to match `examples/intermediate/server` one-for-one: an `HTTPServer` app class for `Server` (`examples/intermediate/server/server.h`), an `HTTPServerRole` for `ServerRole` (`examples/intermediate/server/serverrole.h`/`.cpp`) carrying the LogAggregator wiring, and a `main.cpp` whose workflow call is `RunWorkflow(new_ref<NetworkServer>(5080, new_ref<HTTPProtocol>()))` (echo uses `12345` + `EchoProtocol` at `examples/intermediate/server/main.cpp:36-37`). This makes the two examples diff-able and isolates the protocol as the single variable.

## Frame the request body

The central fix for reuse. Extend the request grammar / `HTTPFilter` so that after the header-terminating CRLF the body is consumed before the parser re-arms (`filter.cpp:48-49`): if `Content-Length` is present read exactly that many octets into the code buffer and `HTTPRequest::SetBody(...)`; if `Transfer-Encoding: chunked`, decode chunks. Make `WriteAcknowledge` (`filter.cpp:32-58`) loop while a complete request remains buffered instead of handling one per call, so a single TCP segment carrying request N's body plus request N+1's headers is served without first doing a blocking `Receive`. Without this, the next read parses the body as a request line and reuse is broken.

## Apply connection policy

Add HTTP/1.1 connection semantics to the `running` state (`netsession.h:44-57`): compute `keepAlive = (version >= 1.1 && Connection != close) || (version == 1.0 && Connection == keep-alive)`; stay in `running` when true, else `SetState(disconnect)` after the response is flushed. Emit the `Connection` header in the response by extending `ResponseGenRequiredHeaders` (`state.h:277-320`). Add `maxRequestsPerConnection` and an idle read timeout so a session is recycled rather than living forever.

## Drive sessions asynchronously

Replace the blocking `PumpSome` loop (`netsession.h:48`, blocking `Receive` at `socketsource.cpp:21`) with async reads on the `async::Context::Session` already held by the session (`netsession.h:39`): the `running` state issues an async read and returns, resuming on completion. A thread is then borrowed only while bytes flow, decoupling connection count from the 8-thread pool. This is the true reusable-session pool: one session object per connection, driven by io events, reused across all its requests, destroyed at close.

## Handoff

Execution order is document order: `Mirror the echo example` first (nothing else is diff-able until the example matches), then `Frame the request body` (without it reuse is broken), then `Apply connection policy` (makes keep-alive correct on the current model), then `Drive sessions asynchronously` (scales it). The tree is terminal: every item has a child plan of Atomic items. Start the work with `/implement` on the deepest complete plan for the chosen item — `./MirrorEchoExample/plan.md` for the first pass — or `/to-tickets` to fan the four child plans out as tickets.
