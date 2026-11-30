---
Type: Plan
Title: "Handler interface and registry"
Parent: "../plan.md"
Level: 1
Cursor: 0
Items:
  - Title: Add the IHTTPHandler interface
    Status: Atomic
    Content:
  - Title: Add HTTPHandlerRegistry
    Status: Atomic
    Content:
  - Title: Put the registry on HTTPProtocol
    Status: Atomic
    Content:
  - Title: Take the registry in HTTPFilter
    Status: Atomic
    Content:
  - Title: Make the buffer budget configurable
    Status: Atomic
    Content:
  - Title: Shadow docs for new and changed headers
    Status: Atomic
    Content:
---

## Goal

Give `qor_http` a published handler interface and a path/verb registry that `HTTPProtocol` owns and injects into every per-connection `HTTPFilter`, so registration happens on the protocol before the servers start.

## Context

From the root plan (`../plan.md`): make `examples/advanced/httpserver` extensible by registering path+verb handlers on the `HTTPProtocol` after creation and before use, dispatching them in `HTTPFilter`, with the exemplar static-content plugin in a new `src/components/httphandlers` component.

Locked decisions this node plans under (promoted to D70–D77): P1/D70 (interface + registry published from `qor_http` at `server/handler/`, plugins link `qor_http`, never the reverse), P2/D71 (`HTTPProtocol` owns `ref_of<HTTPHandlerRegistry>`, exposes `AddHandler`/`SetFallbackHandler`, `GetNewRequestFilter()` keeps its signature and passes the shared ref; read-only on the hot path), P3/D72 (exact match, then longest-prefix mount; verb miss → 405+Allow; no match → fallback or 404; null registry keeps today's behaviour), P4/D73 (handler fills the filter's response; keep-alive/generation stay in the filter), P8/D77 (chunk budget is the filter's buffer size, configurable on `HTTPProtocol` before the pipeline is set).

Code anchors: `HTTPProtocol::GetNewRequestFilter()` at `src/components/protocols/http/protocol.cpp:27-30` builds `new_ref<HTTPFilter>(m_scheme, GetRequestBufferSize())`; the filter ctor is `httpservicefilter.h:25`; `HTTPRequest::GetMethod`/`GetPath` at `request/request.h:43,89`. D69: one substantial class per file. Siblings: Filter dispatch, HttpHandlers component, Static content handler, Wire the httpserver example, Tests and build gate.

## Decisions

Inherits P1–P4 (D70–D73) and P8 (D77) from the root; adds nothing new.

## Add the IHTTPHandler interface

Create `src/components/protocols/http/server/handler/handler.h`: abstract `IHTTPHandler` exported with `qor_pp_module_interface_gcc(QOR_HTTP)`, one pure virtual `Handle(ref_of<HTTPRequest>::type Request, ref_of<HTTPResponse>::type Response)` plus virtual dtor. Handlers are held in `ref_of`, so the concrete classes will be built with `new_ref` (as `HTTPRequest`/`HTTPResponse` already are). Include guard follows the `QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_*` spelling; license header + `// doc:` line per AGENTS.md.

## Add HTTPHandlerRegistry

Create `src/components/protocols/http/server/handler/handlerregistry.{h,cpp}`: a ref-counted class holding registrations `{mount path, verb set (std::set<std::string>), ref_of<IHTTPHandler>}` and an optional fallback handler. API: `AddHandler(const std::string& path, const std::vector<std::string>& verbs, ref_of<IHTTPHandler>::type handler)`, `SetFallbackHandler(...)`, and a lookup returning the matched handler plus, on a verb miss, the union of verbs for the `Allow` header (P3: exact match first, else longest prefix mount; a mount matches when the request path equals it or begins with it at a `/` boundary). No mutex: registration completes before the first accept (P2).

## Put the registry on HTTPProtocol

Edit `src/components/protocols/http/protocol.{h,cpp}`: add a `ref_of<HTTPHandlerRegistry>::type m_handlers` member built in the ctor, non-virtual `AddHandler` and `SetFallbackHandler` forwarding to it, and change `GetNewRequestFilter()` to pass `m_handlers` into the `HTTPFilter` ctor. The signature of `GetNewRequestFilter()` itself does not change, so `pipeline::Protocol` and `SessionPipeline` are untouched.

## Take the registry in HTTPFilter

Edit `src/components/protocols/http/server/httpservicefilter.{h,cpp}`: the ctor (`httpservicefilter.h:25`) gains a trailing `ref_of<HTTPHandlerRegistry>::type handlers = ref_of<HTTPHandlerRegistry>::type()` parameter stored in a member. The default null keeps every existing construction site (tests, other protocols) compiling and preserves today's hardcoded behaviour until the dispatch node lands.

## Make the buffer budget configurable

Edit `src/components/protocols/http/protocol.{h,cpp}`: add `void SetRequestBufferSize(size_t)` storing a `m_requestBufferSize` member (default 16384) that `GetRequestBufferSize()` returns instead of the literal, so the chunk budget for streamed bodies (P8/D77) is configurable on the protocol before the pipeline is set. `GetNewRequestFilter()` already passes `GetRequestBufferSize()` into the filter ctor (`protocol.cpp:29`), so no other plumbing changes.

## Shadow docs for new and changed headers

Create `docs/src/components/protocols/http/server/handler/handler.md` and `handlerregistry.md`; create `docs/src/components/protocols/http/protocol.md` and `docs/src/components/protocols/http/server/httpservicefilter.md` — neither exists yet despite the `// doc:` lines, so they are written fresh recording the changed contracts (registration API, budget setter, ctor parameter). Only the docs whose contract changed.
