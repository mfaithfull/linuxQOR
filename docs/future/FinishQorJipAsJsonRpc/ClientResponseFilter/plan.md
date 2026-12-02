---
Type: Plan
Title: "Client response filter"
Parent: ../plan.md
Level: 1
Cursor: 3
Items:
  - Title: Rewrite JipResponseFilter over the JSON value parser
    Status: Atomic
    Content:
  - Title: Write the response-filter tests
    Status: Atomic
    Content:
  - Title: Build and run gate for the client filter
    Status: Atomic
    Content:
---

## Goal

`GetNewResponseFilter()` returns a working client-side filter: it parses each self-delimiting JSON-RPC response off the stream into a `JipResponse`, re-arms for the next message (D65), and exposes the last parsed response — both `Protocol` filter factories now work (D89).

## Resume

Execute from item 0. Item 1 the rewrite, 2 the tests, 3 the gate.

## Context

Inherited from the parent plan (`docs/future/FinishQorJipAsJsonRpc/plan.md`): finish qor_jip as a JSON-RPC over TCP library on the qor_http pattern. Locked decisions D87-D90. Siblings: the server side is complete (parse, generate, dispatch); the example/integration gate follows. The client facade over `qor_netclient` is deferred (D89) — this filter is the seam it will use.

Evidence: `JipResponseFilter` is byte passthrough since MakeQorJipBuildable (`jipresponsefilter.{h,cpp}`); the parse loop to copy is the service filter's own (code buffer + `FeedParser` + `json::value` initial step + reset/re-arm, added by ServerRequestParser) — the two filters are mirrors; `HTTPSink`'s re-arm precedent is D65. `JipProtocol::GetNewResponseFilter()` already returns `new_ref<JipResponseFilter>()` (`jipprotocol.cpp:25-28`).

## Decisions

Inherited: D87 (parser completion = boundary), D89 (filter in scope, facade deferred), D65 (re-arm), D69, D78.

Local: the filter forwards the raw response bytes to the sink buffer unchanged (so a caller pipeline still sees the wire bytes) while exposing `GetLastResponse()` (`ref_of<JipResponse>::type`) and `IsComplete()` for the future facade; no dispatch or validation on the client side — a response object is opaque until the facade interprets it.

## Rewrite JipResponseFilter over the JSON value parser

Edit `jipservicefilter`-mirror into `jipresponsefilter.h` + `jipresponsefilter.cpp` (2 units): add `PODBuffer<uint32_t> m_codeBuffer`, `BufferContext<uint32_t> m_codeContext`, `data::Parser m_responseParser`, `ref_of<JipResponse> m_lastResponse`, `bool m_complete{false}`; ctor sets initial step `new_ref<qor::data::parser::json::value>(&m_responseParser)`; `WriteAcknowledge` = the same loop as the service filter (ack, `FeedParser`, parse/`IsComplete`/`PopNode().AsRef<ValueNode>()->GetObject()` into a `JipResponse`, store `m_lastResponse`, set `m_complete`, reset + re-arm, drain while `m_codeContext.HasData()`), then forward the original source bytes to the sink unchanged and set `itemCount` to the forwarded count; add `GetLastResponse()`/`IsComplete()` accessors.

Stop: re-read shows the parse loop, the re-arm, and both accessors in the two files.

## Write the response-filter tests

New `test/components/protocols/jip/test_jipresponsefilter.cpp` (1 unit; add to `QORTestJip` sources): two cases — (1) feed `{"jsonrpc":"2.0","result":{"a":1},"id":7}` through `WriteAcknowledge`, assert `IsComplete()` and `GetLastResponse()` model members via `jsoncompare.h`; (2) feed a second response into the same filter instance and assert the first is replaced and re-arm worked (successive messages on one connection).

Stop: the test file contains the two named cases.

## Build and run gate for the client filter

`cmake --build cmakebuild --target QORTestJip`, run from its build dir (D78).

Stop: `QORTestJip` prints `[OK](15/15)` with exit code 0.
