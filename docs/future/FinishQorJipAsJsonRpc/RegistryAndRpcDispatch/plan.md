---
Type: Plan
Title: "Registry and RPC dispatch"
Parent: ../plan.md
Level: 1
Cursor: 8
Items:
  - Title: Write the handler interface
    Status: Atomic
    Content:
  - Title: Write the method registry
    Status: Atomic
    Content:
  - Title: Own and inject the registry in JipProtocol
    Status: Atomic
    Content:
  - Title: Implement single-request dispatch semantics
    Status: Atomic
    Content:
  - Title: Implement batch dispatch
    Status: Atomic
    Content:
  - Title: Implement the parse-error path
    Status: Atomic
    Content:
  - Title: Write the dispatch tests
    Status: Atomic
    Content:
  - Title: Build and run gate for dispatch
    Status: Atomic
    Content:
---

## Goal

`JipProtocol` gains a method registry (`AddMethod(name, handler)`, D71 shape) and the service filter implements full JSON-RPC 2.0 dispatch: validation, lookup, notifications, batch, and the five standard error objects (D90, D91-D93).

## Resume

Execute from item 0. Items 1-3 build the registry seam, 4-6 the dispatch semantics (single request, batch, parse error), 7-8 the tests and gate.

## Context

Inherited from the parent plan (`docs/future/FinishQorJipAsJsonRpc/plan.md`): finish qor_jip as a JSON-RPC over TCP library on the qor_http pattern. Locked decisions D87-D93. Siblings: buildable, model, request parser, response generator are done (the filter parses requests and answers with an interim echo response); client filter and example gate follow.

Evidence: the seam to mirror is qor_http's — `IHTTPHandler` + `HTTPHandlerRegistry` published from the library (`server/handler/`, D70), `HTTPProtocol` owning `ref_of<HTTPHandlerRegistry>` with `AddHandler`/`SetFallbackHandler`, sizing and injecting per-connection in `GetNewRequestFilter()` (`new_ref<HTTPFilter>(m_scheme, GetRequestBufferSize(), m_handlers)`, `protocol.cpp:27-32`, `protocol.h:44` — D71), dispatch contract `Handle(req, resp)` filling the response while the filter owns framing/logging (D73). jip side: `JipServiceFilter::HandleRequest(ref_of<JipRequest>::type)` is the dispatch point; `FindMember` helper already added by the generator sibling; response model construction pattern from that sibling. `JipProtocol::GetNewRequestFilter()` currently `new_ref<JipServiceFilter>()` (`jipprotocol.cpp:20-23`). Parse-failure detection: `data::Parser::IsInError()` (`src/components/data/parser/parser.h:37`) — the loop's `IsComplete()`/`DrainParse()` shape (`httpservicefilter.cpp:59-68`) never distinguishes an error, so the error check is new here.

## Decisions

Inherited: D90 (full 2.0: notifications, batch, -32700/-32600/-32601/-32602/-32603), D91 (parse error -> `-32700` with `id: null` then close the connection — no resync under D87), D92 (handler throws `JipRpcError(code, message)`; other exceptions -> `-32603`), D93 (`id` must be string/number/null; bad id -> `-32600` with `id: null`), D70-D73 (interface/registry/injection/dispatch contract, applied by analogy — no new D-entry), D71 (construction-time registration, read-only registry on the hot path), D69, D78.

Local: no fallback handler (a miss is always -32601, unlike HTTP's 404/fallback); a top-level scalar value (not array/object) is an invalid request -> `-32600` with `id: null`; a batch member that is itself an array is invalid -> `-32600` element response (spec: no nested batches); batch responses are collected and emitted as one array only when at least one member was a request (spec: a batch of only notifications gets no response bytes).

## Write the handler interface

New `src/components/protocols/jip/jiphandler.h` (1 unit): `class IJipHandler` with `virtual void Handle(ref_of<JipRequest>::type request, ref_of<JipResponse>::type response) = 0` (D73 contract: fills the response model, never touches the pipeline), virtual dtor, export macro `qor_pp_module_interface_gcc(QOR_JIP)` on the class. Also declare `class JipRpcError : public qor::ErrorBase` (or the module's exception base) with `int GetCode() const` and `const char* GetMessage() const` — the D92 signal type; a small exception type, not a substantial class, so it shares the header (D69). License header + `// doc: docs/src/components/protocols/jip/jiphandler.md`.

Stop: re-read shows the pure-virtual `Handle`, the export macro, and `JipRpcError` with code/message accessors.

## Write the method registry

New `src/components/protocols/jip/jipmethodregistry.{h,cpp}` (2 units): `class JipMethodRegistry` — `void AddMethod(const std::string& name, ref_of<IJipHandler>::type handler)` into a `std::map<std::string, ref_of<IJipHandler>::type>`; `ref_of<IJipHandler>::type Lookup(const std::string& name) const` returning null on miss. Export macro; doc lines.

Stop: re-read shows AddMethod/Lookup over the name map in both files.

## Own and inject the registry in JipProtocol

Edit `jipprotocol.h` + `jipprotocol.cpp` (2 units): member `ref_of<JipMethodRegistry> m_handlers` (created in the ctor), `void AddMethod(const std::string& name, ref_of<IJipHandler>::type handler)` (D71: completes before the first accept), `size_t m_requestBufferSize{16384}` + `GetRequestBufferSize()` (mirror `protocol.h:29-31,44`), `GetNewRequestFilter()` passes size and registry: `new_ref<JipServiceFilter>(GetRequestBufferSize(), m_handlers)` (mirror `protocol.cpp:31`); add the `(size_t itemCount, ref_of<JipMethodRegistry> handlers = null)` ctor to `JipServiceFilter` (null default keeps today's behaviour for constructions that register nothing, mirroring `httpservicefilter.h:28`).

Stop: re-read shows `AddMethod`/`GetRequestBufferSize` on the protocol and the size+registry threaded into the filter ctor.

## Implement single-request dispatch semantics

Edit `jipservicefilter.cpp` (+ small header additions) (1 unit): in `HandleRequest` — top-level object: validate `jsonrpc == "2.0"`, `method` is a string, and `id` (when present) is string/number/null (D93) else `-32600` (echo the request's `id` value, or null when the id itself is invalid); `Lookup(method)` null -> `-32601`; else call `handler->Handle` inside `try`, catching `JipRpcError` -> error object with its code/message (D92) and any other exception -> `-32603`; notification (no `id` member) -> no response generated. A top-level scalar (neither object nor array) -> `-32600` with `id: null`. Null registry -> `-32601` for every method (keeps the interim echo out of the published behaviour). Add helper `SetError(ref_of<JipResponse>, int code, const char* message, id-value-ref)` building `{"jsonrpc":"2.0","error":{"code":..,"message":..},"id":..}` (filter-internal errors; handlers use D92).

Stop: re-read shows the validation checks, the `JipRpcError`/`-32603` catch pair, the notification check, and `SetError` in the filter.

## Implement batch dispatch

Edit `jipservicefilter.cpp` (1 unit): in `HandleRequest`, top-level array: iterate members, run the single-request path per member (a member that is itself an array -> `-32600` element response), collect the non-null responses, emit one array response iff at least one member had an `id` (batch of only notifications -> no bytes).

Stop: re-read shows the batch loop, the nested-array rejection, and the at-least-one-id emission rule.

## Implement the parse-error path

Edit `jipservicefilter.h` + `jipservicefilter.cpp` (2 units): in the `WriteAcknowledge` parse loop, after `Parse()`/`DrainParse()`, check `m_requestParser.IsInError()`: emit one `-32700` response with `id: null` through `GenerateResponse`/`SetError`, set `m_keepAlive = false`, and stop parsing (no re-arm, no further values — D91: the stream has no discoverable boundary past the error). Override `KeepAlive()` returning `m_keepAlive` (default true, `inlinefilter.h:115-118`) so `NetworkSession` closes the connection once the `-32700` drains.

Stop: re-read shows the `IsInError()` branch, the `-32700` emission, and the `KeepAlive()` override in the two files.

## Write the dispatch tests

New `test/components/protocols/jip/test_jipdispatch.cpp` (1 unit; add to `QORTestJip` sources) + amend `test_jipresponsegen.cpp` to register an echo handler (its null-registry path now answers `-32601`): eleven cases against a filter with a registered `echo` handler — (1) method hit -> result echoed; (2) unknown method -> error.code -32601; (3) `{"jsonrpc":"2.0","id":1}` (no method) -> -32600; (4) notification `{"jsonrpc":"2.0","method":"echo","params":{}}` -> zero response bytes; (5) batch `[request, notification, badrequest]` -> array of exactly 2 responses; (6) bad id type `"id":{}` -> -32600 with `id` null; (7) top-level scalar `42` -> -32600 with `id` null; (8) batch containing a nested array -> -32600 element response; (9) handler throwing `JipRpcError(-32602,...)` -> error.code -32602 with the request id echoed; (10) handler throwing `std::runtime_error` -> -32603; (11) malformed bytes `{"jsonrpc":` -> -32700 with `id` null and `KeepAlive()` false.

Stop: the test file contains the eleven named cases; `test_jipresponsegen.cpp` registers its echo handler.

## Build and run gate for dispatch

`cmake --build cmakebuild --target QORTestJip`, run from its build dir (D78).

Stop: `QORTestJip` prints `[OK](13/13)` with exit code 0.
