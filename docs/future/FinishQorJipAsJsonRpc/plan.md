---
Type: Plan
Title: "Finish qor_jip as a JSON-RPC over TCP library"
Parent:
Level: 0
Cursor: 7
Items:
  - Title: Make qor_jip buildable
    Status: Refined
    Content: ./MakeQorJipBuildable/plan.md
  - Title: Adopt the JSON model in the jip objects
    Status: Refined
    Content: ./AdoptJsonModel/plan.md
  - Title: Server request parser
    Status: Refined
    Content: ./ServerRequestParser/plan.md
  - Title: Server response generator
    Status: Refined
    Content: ./ServerResponseGenerator/plan.md
  - Title: Registry and RPC dispatch
    Status: Refined
    Content: ./RegistryAndRpcDispatch/plan.md
  - Title: Client response filter
    Status: Refined
    Content: ./ClientResponseFilter/plan.md
  - Title: Example and integration gate
    Status: Refined
    Content: ./ExampleIntegrationGate/plan.md
---

## Goal

Turn the half-built jip skeleton at `src/components/protocols/jip` into a built, tested JSON-RPC 2.0 over TCP protocol library on the qor_http server pattern: self-delimiting JSON values on the stream, qor_jsondata's model/parser/generator doing all JSON work, and a method registry for dispatch.

## Resume

Tree terminal (refined 2 Dec 2026): all seven items `Refined`, each child plan holds only `Atomic` items. Execute pre-order from Cursor 0: item 1 is the green baseline, 2 the model swap, 3-4 the JSON data path through the server filter, 5 the RPC semantics, 6 the client side, 7 (`./ExampleIntegrationGate/plan.md`) the acceptance gate.

## Context

Origin: `docs/future/PossibleProtocols.md` strong-fit row "JSON-RPC over TCP — i.e. finish qor_jip" and its caveat "qor_jip is unconfigured and unbuildable (missing parser TUs, echo-header graft) — finishing it doubles as cleanup of a declared-but-never-built target". The framing note there ("length-prefixed framing") is superseded by D87 (self-delimiting JSON values).

Evidence of the current state (read 2 Dec 2026):

- jip skeleton, 9 files at `src/components/protocols/jip/`: echo-derived. `CMakeLists.txt:3-5` lists `jipresponseparser.cpp` and `jiprequestparser.cpp` which do not exist; `jipservicefilter.h:9` includes `requestnode.h` which does not exist; `jipresponsefilter.h:11` includes `echoresponse.h` (grafted from the echo copy) and its `.cpp` references a `response` parser state and `ResponseNode` that do not exist. `JipRequest`/`JipResponse` are `std::string` placeholders, each marked `//TODO: replaced with the proper JSON Object` (`jiprequest.h:9`, `jipresponse.h:9`). `JipServiceFilter::HandleRequest` echoes the request bytes back (`jipservicefilter.cpp:44-60`).
- `qor_jip` is not configured: `src/components/protocols/CMakeLists.txt` adds only `echo`, `uri`, `yaml`, `http`.
- `qor_jsondata` (`src/components/data/formats/json`) is complete and verified: RFC 8259 parser states producing model nodes, model-driven generator states, the ref-counted model (`model/value.h` etc.), Property conversion; `QORTestJSONGenerator [OK](36/36)`, parse-generate roundtrip verified, base `QORTest [OK](678/678)` (`generator/status.md`). Test helpers to reuse: `test/components/formats/json/jsonreader.h` (`ParserSink<json::object>` fed through `UnicodeTextFilter`), `jsonwriter.h`, `jsoncompare.h`.
- The qor_http server pattern to mirror: `HTTPProtocol` (`protocol.h`) owns the handler registry and buffer sizing; `HTTPFilter` (`server/httpservicefilter.cpp`) widens bytes to `uint32_t` code points (`FeedParser` `:96-127`), parses one complete request then re-arms in a loop that drains every request already in the buffer (`:50-84`), answers `KeepAlive()`, and streams oversized output across pumps via `HasPendingOutput`/`ProducePendingOutput` (D76/D77). Handler interface/registry/dispatch contract: D70-D73.
- `NetworkSession` pumps client-first exchanges and honours the filter's `KeepAlive`/`HasPendingOutput` hooks (`netsession.h:48-85`); idle read timeout 30 s, recycle at 100 requests.
- The echo protocol (`src/components/protocols/echo`) is the copy source and shows the token/node idiom jip's missing TUs followed: `echorequestparser.h` (`request` state, token enum) + `requestnode.h` (`RequestNode : NodeAdapter<EchoRequest>`).
- Test targets register directly in `test/CMakeLists.txt` (e.g. `:144 add_subdirectory(components/protocols/http)`); example targets in `examples/advanced/CMakeLists.txt`.

## Decisions

User-confirmed 2 Dec 2026; recorded in `docs/agent/DECISIONS.md`, not restated here:

- D87: self-delimiting JSON values as framing — parser completion is the message boundary.
- D88: keep `qor_jip` at `src/components/protocols/jip` (no rename).
- D89: scope = server filter + client response filter; client facade deferred.
- D90: full JSON-RPC 2.0 — requests, notifications, batch, standard error codes.
- D91: parse error -> `-32700` with `id: null`, then close the connection (no resync under D87).
- D92: handlers signal RPC errors by throwing `JipRpcError(code, message)`; other exceptions -> `-32603`.
- D93: request `id` must be string/number/null; a bad id is `-32600` with `id: null`.

Inherited patterns, linked not restated: D70-D73 (handler interface, registry ownership/injection, dispatch contract), D76/D77 (resumable generator, multi-pump output), D65 (parser re-arm), D69 (one substantial class per file), D78 (`cmakebuild` only).

Deferred (out of this effort): the JSON-RPC client facade over `qor_netclient` (its own future plan, mirror of `docs/future/httpclient/`); TLS endpoint wiring (the `TlsConfig` path already exists at the connector boundary, D61); id resumption/multiplexing; the `netserver.cpp:80` backlog TODO and the `netclient.cpp:60-67` protocol-plumbing caveat from `PossibleProtocols.md` — infrastructure work owned by no item here.

## Handoff

Root terminal 2 Dec 2026. Execute with `/implement` (or `/to-tickets` to fan out) starting at `./MakeQorJipBuildable/plan.md` and follow document order — item 1 is the green-baseline gate, 2-4 the JSON data path, 5 the RPC semantics, 6 the client side, 7 (`./ExampleIntegrationGate/plan.md`) the acceptance gate. The client facade is a separate plan when needed; its seam is named in D89.
