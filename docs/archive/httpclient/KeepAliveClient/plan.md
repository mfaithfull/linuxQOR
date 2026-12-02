---
Type: Plan
Title: "Keep-alive, sink re-arm and receive loop"
Parent: ../plan.md
Level: 1
Cursor: 7
Items:
  - Title: Declare HTTPSink::Reset in sink.h
    Status: Atomic
    Content: "Done: public void Reset() added (D65 published API change)."
  - Title: Implement HTTPSink::Reset in sink.cpp
    Status: Atomic
    Content: "Done: clears m_parseDone, installs fresh HTTPResponse, m_context.Reset() (buffer counters+EOS), m_parser.Reset(), SetInitialStep(new response); doc updated."
  - Title: Test two responses through one sink
    Status: Atomic
    Content: "Done: resetReArmsForSecondResponse in test_httpresponsesink.cpp (200 body then 201 zero-length through one sink); suite 5/5."
  - Title: Loop the facade receive until the sink reports complete
    Status: Atomic
    Content: "Done: Receive() calls m_sink.Reset() then pumps m_client.Receive() until m_sink.IsComplete(); break on failing pump. (Pump loop first landed during the VerbCoverage gate.)"
  - Title: Apply the connection policy in the facade
    Status: Atomic
    Content: "Done: m_connected flag; Send connects only when disconnected; on send failure disconnect, reconnect once, retry once (D64); Receive disconnects when !response->KeepAlive(). Gate bug fix: HTTPRequestGenerator latched m_complete so a second Send framed nothing - added HTTPRequestGenerator::Reset() (clears complete/state stack, re-pushes initial clone) called from HTTPSource::SetRequest; requestgenerator.md updated."
  - Title: Test two requests on one kept-alive connection
    Status: Atomic
    Content: "Done: twoGetsShareOneKeptAliveConnection; fixture extended to serve requests per connection until peer close, WaitForRequest(expectedCount, timeoutMs), CapturedRequests(), AcceptedConnections(); Stop() shuts down the active connection to unblock the serve thread. Asserts 2 requests, 1 accepted connection, both responses parsed."
  - Title: Build and run gate for the keep-alive milestone
    Status: Atomic
    Content: "Done: QORTestHTTPResponseSink [OK](5/5) exit=0, QORTestHTTPClient [OK](19/19) exit=0; all 7 QORTestHTTP* suites green (79 cases). First milestone (working keep-alive GET/POST) closed."
---

## Goal

One `HTTPClient` holds one connection: successive calls re-arm the sink, the receive loop pumps until body-framing completion, and the D64 policy (keep-alive default, reconnect-once) is honoured — the first-milestone closer (items 1-4 = working keep-alive GET/POST).

## Context

Inherited from the parent plan: .NET-`HttpClient`-shaped REST facade over the qor_http client parts. Locked decisions D62-D69, especially D64 (connection policy) and D65 (sink re-arm). Sibling items: Promote the prototype; Base address; Verb coverage (all land first); Result/error model; Timeouts; Integration test.

Evidence: three breaks — (a) `HTTPSink` latches `m_parseDone` and never re-arms (`sink.h:43`); (b) `NetworkClient::Receive` pumps once (`netclient.h:40-47`) but a response can span several socket reads; (c) the prototype calls `Connect()` inside every `Send` and ignores `Connection`/version. The server-side re-arm to mirror: `server/httpservicefilter.cpp:66-68` (`Reset()` + `SetInitialStep(new_ref<request>(&m_requestParser))`); the keep-alive decision: `httpservicefilter.cpp:123-139`; `HTTPResponse::KeepAlive()`/`SetKeepAlive` (`response.h:200-205`); sink completion by framing: `IsComplete()` (`sink.h:29`).

## Decisions

Inherited: D64, D65, D69.

Local: the facade calls `m_sink.Reset()` before each receive; completion is decided by `HTTPSink::IsComplete()`, never by socket EOS, on a kept-alive connection; a pump that moves 0 units or reports failure before completion is a connection failure (mapped to an error value later by ResultErrorModel).

## Declare HTTPSink::Reset in sink.h

Add `void Reset();` to the public section of `src/components/protocols/http/client/responsesink/sink.h` (published qor_http API change, D65).

## Implement HTTPSink::Reset in sink.cpp

Mirror the server filter re-arm: `m_parseDone = false`; `m_response = new_ref<HTTPResponse>()`; re-arm the parser with `SetInitialStep(new_ref<response>(&m_parser))` as at `httpservicefilter.cpp:66-68`; clear `m_codeBuffer` and reset `m_context` so stale code points cannot leak into the next response.

## Test two responses through one sink

Extend `test/components/protocols/http/test_httpresponsesink.cpp`: feed response A, assert complete, `Reset()`, feed response B, assert B parsed and `GetResponse()` is B.

## Loop the facade receive until the sink reports complete

In `httpclient.cpp` `Receive()`: `m_sink.Reset()` then loop `m_client.Receive()` (each call one `PumpSome`) until `m_sink.IsComplete()`; break with failure on a 0-unit/failing pump before completion.

## Apply the connection policy in the facade

In `httpclient.cpp`: connect once (first call), not per `Send`; after a response, if `!response->KeepAlive()` (server said close) `Disconnect()`; on a send failure with a connected socket, `Disconnect()`, reconnect once, retry once, then report failure (D64).

## Test two requests on one kept-alive connection

Extend `test_httpclient.cpp` using the loopback listener fixture: serve two canned `200` responses on one connection, issue two `Get`s, assert both parsed and the listener saw two requests on a single accepted socket.

## Build and run gate for the keep-alive milestone

Build `qor_http qor_netclient qor_httpclient QORTestHTTPResponseSink QORTestHTTPClient`; run both test exes. Stop condition: both `[OK](n/n) exit=0` — this closes the first milestone (working keep-alive GET/POST).
