---
Type: Plan
Title: "Drive sessions asynchronously"
Parent: "../plan.md"
Level: 1
Cursor: 1
Items:
  - Title: Add an async read to SocketSource
    Status: Atomic
    Content:
  - Title: Drive the running state from async completion
    Status: Atomic
    Content:
  - Title: Make SessionPipeline pump event-driven
    Status: Atomic
    Content:
  - Title: Smoke test connections beyond the thread pool
    Status: Atomic
    Content:
---

## Goal

Replace the blocking pump loop with io-event-driven sessions so a thread is borrowed only while bytes flow and connection count decouples from the 8-thread pool.

## Context

- Parent goal: make `examples/advanced/httpserver` a near-copy of `examples/intermediate/server` (HTTPProtocol instead of EchoProtocol) and make the HTTP server speak HTTP/1.1 correctly over persistent connections, where one session, pipeline and filter are reused across every request on a connection.
- Parent decisions inherited: H5 (async is a separate final phase, not required for HTTP/1.1 correctness); H2 (the session skeleton — one `NetworkSession`, one `SessionPipeline`, one `HTTPFilter` per connection — is kept; only how it is driven changes).
- Sibling items: `Mirror the echo example`, `Frame the request body`, `Apply connection policy` (this plan lands last and assumes both framing and policy are in).
- `SocketSource::ReadBytes` calls a blocking `Receive` (`src/components/io/pipeline/connectors/socketconnector/socketsource.cpp:16-32`), pinning a pool thread per connection.
- The async machinery already exists: `SocketConnector` holds the `async::Context::Session` (`socketconnector.h:77`) and offers `AsyncReceive(ioContext, buffer, len)` returning `task<int32_t>` (`socketconnector.h:51`); the session is plumbed in at `netserver.cpp:38` and `netsession.h:39`.
- The `running` state (`netsession.h:44-57`) currently loops `m_pipeline->PumpSome(unitsPumped)` synchronously.

## Decisions

- A1: Keep the synchronous `PumpSome` path available; add an async drive path alongside it so the echo example and existing tests keep working while the HTTP session moves to events.
- A2: The async read reads directly into the pipeline source buffer's write space (the same space `FeedParser` consumes), so completion means "bytes are in the source buffer, pump the filter" — no extra copy.
- A3 (2026-11-27): Items 2-4 deferred by user decision. Item 1 (async read on `SocketSource`) is in. The HTTP/1.1 server works thread-per-connection (H5 marks async optional). Resuming items 2-4 requires a design decision on the per-connection execution model: the current `NetworkSession` is a synchronous `Workflow` (`ServeClient` runs `session->Run()` on a pool thread; `running->Enter` blocks in `PumpSome`→`ReadBytes`), so event-driving without pinning a thread needs a self-lifetime coroutine (ref-counted `shared_task`) resumed by the IOCP event processor with the session kept alive by captured refs.

## Add an async read to SocketSource

Add `task<int32_t> ReadBytesAsync(byte* space, size_t bytesToRead)` to `socketsource.h`/`.cpp` delegating to `m_Connector->AsyncReceive(...)` on the connector's session. While editing `socketsource.cpp`, add the missing `// doc: docs/src/components/io/pipeline/connectors/socketconnector/socketsource.md` line after the license header per the repo doc-link convention.

## Drive the running state from async completion

Rework `running->Enter` (`netsession.h:44-57`): request write space from the pipeline source, issue `ReadBytesAsync`, and return without blocking; on task completion, acknowledge the read, pump the pipeline once, apply the connection policy decision, and re-enter `running` or move to `disconnect`. The workflow state must not spin: an empty `Enter` return means "waiting on io".

## Make SessionPipeline pump event-driven

Add to `SessionPipeline` (`sessionpipeline.h`) the accessors the async path needs: expose the source's write-space request/acknowledge and a single-shot pump that runs source→filter→sink once without the blocking `PumpSome` read. Keep the existing constructor wiring untouched.

## Smoke test connections beyond the thread pool

Build the example and the `QORTestHTTP*` suite, run the server, and hold more simultaneous idle keep-alive connections than the 8-thread pool (e.g. 20 scripted clients) while issuing interleaved requests; verify every request is served and no pool thread is pinned while connections idle. Stop condition: all connections complete and the log shows sessions ending only at close.
