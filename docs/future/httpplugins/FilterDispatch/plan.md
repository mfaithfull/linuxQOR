---
Type: Plan
Title: "Filter dispatch"
Parent: "../plan.md"
Level: 1
Cursor: 6
Items:
  - Title: Replace the hardcoded dispatch block
    Status: Atomic
    Content:
  - Title: Add the response body-source concept
    Status: Atomic
    Content:
  - Title: Stream the body source in the generator
    Status: Atomic
    Content:
  - Title: Resume generation across pumps in the filter
    Status: Atomic
    Content:
  - Title: Pump the session while output is pending
    Status: Atomic
    Content:
  - Title: Extend the filter test suite
    Status: Atomic
    Content:
---

## Goal

Replace the hardcoded if/else in `HTTPFilter::HandleRequest` with a registry lookup and handler call, and make response generation resumable so bodies stream through the sink window in chunks across pumps; keep-alive and logging stay untouched.

## Context

From the root plan (`../plan.md`): make `examples/advanced/httpserver` extensible by registering path+verb handlers on the `HTTPProtocol` after creation and before use, dispatching them in `HTTPFilter`, with the exemplar static-content plugin in a new `src/components/httphandlers` component.

Locked decisions this node plans under (promoted to D70–D77): P3/D72 (exact match, then longest-prefix mount; verb miss → 405+Allow; no match → fallback or 404; null registry keeps today's behaviour), P4/D73 (handler fills the filter's response; keep-alive/generation/logging stay in the filter), P7/D76 (response body-source concept; generator streams it in budget-sized chunks across re-runs; filter persists the generator across pumps), P8/D77 (filter reports pending output; session pumps until the response is fully written; `SocketSource::ReadBytes` zero stays `EndOfStream`; budget = filter buffer size, configurable on the protocol).

Code anchors: the block to replace is `src/components/protocols/http/server/httpservicefilter.cpp:141-178` — the `/` → `/index.html` rewrite (`:141-144`), the `//TODO` comment (`:148`), the `/redirect` branch and Hello-World fallback (`:149-178`), and the 405 branch. The keep-alive block (`:127-139`) stays; the generation block (`:180-189`) is rewritten into the resumable loop. The generator is already resumable: `responsegenerator.cpp:42-57` loops `while(!IsComplete() && m_context->HasSpace())` and notes "Run generator again after flushing"; states carry Enter/Resume (`responsegenerator/state.h`). The session pumps once per request at `netsession.h:52` (`PumpSome`); Push-mode pumping reads the socket then drains the filter's sink via `Sink::Push`/`WriteBytes` (`sink.cpp:157-194`); a zero socket read is `EndOfStream` (`source.cpp:186-190`) and stays that way. The registry and the filter's `m_handlers` member land in the Handler interface and registry node. Siblings: Handler interface and registry, HttpHandlers component, Static content handler, Wire the httpserver example, Tests and build gate.

## Decisions

Inherits P3, P4, P7, P8 (D72, D73, D76, D77) from the root. The `/` → `/index.html` rewrite moves out of the filter into the static handler (root P5/D74), so the filter no longer rewrites paths. The body-source is a small `HTTPBodySource` class (path + declared size) in its own file pair under `response/` per D69.

## Replace the hardcoded dispatch block

Edit `src/components/protocols/http/server/httpservicefilter.cpp`: delete lines `141-178`. Where the registry is non-null, call its lookup with `Request->GetPath()` and `Request->GetMethod()`; on a handler hit call `handler->Handle(Request, response)`; on a verb miss set 405 and add `Allow` from the matched mount's verbs; on no match call the fallback handler if set, else 404 with a `text/plain` body. Where the registry is null, keep the current hardcoded behaviour verbatim so the existing suite stays green. Leave the keep-alive block and the `inform(...)` log line exactly as they are; the generation block is rewritten by the resumable-generation item below.

## Add the response body-source concept

Create `src/components/protocols/http/response/bodysource.{h,cpp}`: `HTTPBodySource` holds a file path and the declared size used for `Content-Length` (D76). Edit `response/response.h`: add `SetBodySource`/`GetBodySource` (a `ref_of` or value member), and make `GetContentLength()` return the source's declared size when a source is set and the string body is empty. `ResponseGenRequiredHeaders` (`responsegenerator/state.h:296-300`) emits `Content-Length` from `GetContentLength()`, so the declared size must be correct up front.

## Stream the body source in the generator

Edit `responsegenerator/state.h`: add a `ResponseGenBodySource` state that opens the source file (a stream member on the state), reads into a chunk buffer sized by the context's free space, and emits bytes through the context, using Enter/Resume so it continues across `Run()` calls until the declared size is written; `ResponseGenBody::Enter` (`state.h:456-512`) selects this state when the response carries a body source, else the existing string-body path. The generator's existing resume-across-runs behaviour (`responsegenerator.cpp:42-57`) carries it; no change to `Run()`.

## Resume generation across pumps in the filter

Edit `server/httpservicefilter.{h,cpp}`: replace the one-shot generation block (`:180-189`) with persisted members — the `HTTPResponseGenerator` and its `Context` plus the pending `ref_of<HTTPResponse>` — created in `HandleRequest` and re-run per pump: each pump builds a fresh `Context` over the sink's current `WriteCapacity()` window, calls `Run()` on the same generator, and acknowledges the written bytes; the generator's state stack carries the position. Expose `bool HasPendingOutput() const` (true while a generator is incomplete). `WriteAcknowledge` with an empty source but pending output generates the next chunk instead of returning idle.

## Pump the session while output is pending

Edit `src/components/io/network/server/sessionpipeline.h` to forward `HasPendingOutput()` from the filter, and `src/components/io/network/server/netsession.h`: in `running->Enter` (`:48-69`), after the first `PumpSome`, loop `PumpSome` again while `m_pipeline->HasPendingOutput()` and progress is made, so the whole response reaches the socket through `Sink::Push`/`WriteBytes` before the session decides keep-alive or disconnect. `SocketSource::ReadBytes` zero stays `EndOfStream` (D77) — the extra pumps drain the filter's sink, they do not re-read the client.

## Extend the filter test suite

Edit `test/components/protocols/http/test_httpfilter.cpp`: keep the existing null-registry cases; add cases that build a registry with a stub `IHTTPHandler` (defined in the test file) and register it on a protocol, then drive the filter through `RunFilter` (`:29-51`) to assert — registered handler wins on its path+verb; verb miss returns 405 with the `Allow` header; unregistered path returns 404; a fallback handler answers unmatched paths. Add a streaming case: a handler sets a `HTTPBodySource` over a temp file larger than the filter's buffer (use the protocol's configurable budget to shrink it), and the test pumps the filter until `HasPendingOutput()` is false, asserting the full file bytes arrive across pumps with the declared `Content-Length`.
