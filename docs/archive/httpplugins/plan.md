---
Type: Plan
Title: "HTTP handler plugins: path/verb registration and a static content handler"
Parent:
Level: 0
Cursor: 6
Items:
  - Title: Handler interface and registry
    Status: Refined
    Content: ./HandlerInterfaceRegistry/plan.md
  - Title: Filter dispatch
    Status: Refined
    Content: ./FilterDispatch/plan.md
  - Title: HttpHandlers component
    Status: Refined
    Content: ./HttpHandlersComponent/plan.md
  - Title: Static content handler
    Status: Refined
    Content: ./StaticContentHandler/plan.md
  - Title: Wire the httpserver example
    Status: Refined
    Content: ./WireHttpserverExample/plan.md
  - Title: Tests and build gate
    Status: Refined
    Content: ./TestsAndBuildGate/plan.md
---

## Goal

Make `examples/advanced/httpserver` extensible: register path+verb handlers on the `HTTPProtocol` after it is created and before the servers use it, dispatch them inside `HTTPFilter` in place of the hardcoded if/else, and ship an exemplar plugin — a static-content handler mapping URL paths to files — in a new component under `src/components/httphandlers`.

## Context

The facts the plan is cut against:

- `HTTPFilter::HandleRequest` (`src/components/protocols/http/server/httpservicefilter.cpp:119`) carries the hardcoded dispatch: the `/` → `/index.html` rewrite (`:141-144`), the `//TODO: Replace with per path handler dispatch` comment (`:148`), the `/redirect` special case and Hello-World fallback (`:149-178`), and the 405 branch. Keep-alive negotiation (`:127-139`) stays where it is; the generation block (`:180-189`) is rewritten into the resumable loop (P7/P8).
- `HTTPProtocol::GetNewRequestFilter()` (`src/components/protocols/http/protocol.cpp:27-30`) builds a fresh `HTTPFilter` per connection — `SessionPipeline` calls it at `src/components/io/network/server/sessionpipeline.h:26`. The `pipeline::Protocol` base (`src/framework/data/pipeline/protocol.h:15-19`) documents protocols as stateless factories shared between threads. So the handler table cannot live in the filter; it must live on the protocol object and be handed to each filter as a shared ref.
- The registration window the request names is `examples/advanced/httpserver/main.cpp:43-44`: the two `new_ref<HTTPProtocol>` objects are built there and only later handed to the `NetworkServer`s, so registration is plain construction-time setup on the protocol, before any accept.
- `HTTPRequest` already exposes everything a dispatcher needs: `GetMethod()` (`request/request.h:43`), `GetPath()` (`:89`), `GetQuery()`, headers. `HTTPResponse` is a plain fill-in model: `SetStatus` (`response/response.h:40`), `AddHeader` (`:101`), `SetBody` (`:177`).
- One real constraint, now resolved by decision: `HandleRequest` generates the response into a single sink-buffer window (`httpservicefilter.cpp:180-189`, buffer 16384 from `protocol.cpp:39-47`), but the response generator is already resumable across `Run()` calls (`responsegenerator.cpp:42-57`). P7/P8 make bodies stream through that window in budget-sized chunks across pumps, so file size is no longer bounded by the buffer.
- Test harness exists: `test/components/protocols/http/test_httpfilter.cpp` drives a filter through `RunFilter` (`:29-51`); its cases assume the hardcoded Hello-World/405 behaviour, so a null/empty registry must keep that behaviour to keep them green.
- Component pattern to copy: `src/components/protocols/echo/CMakeLists.txt` (SHARED lib, module define, `ThisModule` in `qor_http.cpp`-style file); `src/components/CMakeLists.txt` adds the subdirectories; the example links the libs at `examples/advanced/httpserver/CMakeLists.txt:14-17`.
- Repo rules in force: D1 (unit of work = one CMake library), D69 (one substantial class per file), the `// doc:` shadow-doc rule from `AGENTS.md` for every touched `src/` header.

## Decisions

P1–P6 confirmed by the user 30 Nov 2026 and promoted to `docs/agent/DECISIONS.md` D70–D75; P7–P8 added the same session and promoted to D76–D77:

- **P1 (D70) — interface and registry live in `qor_http`.** `IHTTPHandler` and `HTTPHandlerRegistry` are published from `src/components/protocols/http/server/handler/`. Plugins in `qor_httphandlers` link `qor_http`; the dependency never runs the other way.
- **P2 (D71) — registry ownership and injection.** `HTTPProtocol` owns a `ref_of<HTTPHandlerRegistry>` and exposes `AddHandler(path, verbs, handler)` / `SetFallbackHandler(handler)`. `GetNewRequestFilter()` keeps its signature and passes the shared registry ref into each per-connection `HTTPFilter`. Registration must complete before the first `NetworkServer` accept; the registry is read-only on the hot path, so no locking.
- **P3 (D72) — dispatch semantics.** Exact path match wins; otherwise the longest registered prefix mount wins. Each registration carries a verb set. Path matched but verb not registered → 405 with an `Allow` header built from the mount's verbs. No path matched → fallback handler if set, else 404. A protocol with no registrations (null registry in the filter) keeps today's hardcoded behaviour, so existing tests stay green.
- **P4 (D73) — handler contract.** `Handle(ref_of<HTTPRequest>::type, ref_of<HTTPResponse>::type)` fills status/headers/body on the response the filter already created. Keep-alive, version echo, logging and response generation stay in the filter; handlers never touch the pipeline or the socket. Large bodies ride on the response body-source (P7), not on copied bytes.
- **P5 (D74) — static handler shape.** Mounted at a URL prefix over a configured root directory; `%xx`-decoded path; rejects `..`, backslash and absolute-path traversal; directory → `index.html`; MIME by extension table, `application/octet-stream` default; 404 on miss; GET only in the first pass (other verbs get 405+Allow from the registry); the file is served through the response body-source (P7) at any size.
- **P6 (D75) — example proves the seam twice.** The example registers the component's `StaticContentHandler` at `/` over a new `webroot/` directory, plus a small example-local redirect handler implementing `IHTTPHandler` that replaces the hardcoded `/redirect` branch; the redirect handler takes the `HttpScheme` in its ctor (the filter's scheme is private). Smoke-run is manual curl on both endpoints.
- **P7 (D76) — chunked response bodies.** `HTTPResponse` gains a body-source concept (file path + declared size for `Content-Length`); the generator emits headers then streams the body in budget-sized chunks across re-runs of the already-resumable generator; the filter persists the generator and its context across pumps.
- **P8 (D77) — multi-pump output.** The filter reports pending output (`HasPendingOutput()`), `SessionPipeline` forwards it, and `NetworkSession::running` pumps while output is pending; `SocketSource::ReadBytes` zero stays `EndOfStream` (client-read EOS unchanged). The chunk budget is the filter's buffer size, configurable on `HTTPProtocol` before the pipeline is set.

Deferred (out of this effort): HEAD and conditional GET (`ETag`/`Last-Modified`), Range requests, compression, dynamic plugin loading (module-registry discovery), per-vhost configuration.

## Handler interface and registry

Child plan `./HandlerInterfaceRegistry/plan.md`. Adds `server/handler/handler.h` (the abstract `IHTTPHandler`), `server/handler/handlerregistry.{h,cpp}` (registrations, lookup with the P3 semantics, fallback), the registration API on `HTTPProtocol`, the configurable buffer budget on `HTTPProtocol` (P8), and the registry-taking `HTTPFilter` constructor. Ends with the shadow docs for every touched header — `protocol.md` and `httpservicefilter.md` do not exist yet and are created, not updated.

## Filter dispatch

Child plan `./FilterDispatch/plan.md`. Replaces `httpservicefilter.cpp:141-178` with a registry lookup + call, keeping the keep-alive block intact, and extends `test_httpfilter.cpp` with registered-handler, 405+Allow, 404 and fallback cases while the null-registry cases stay. Also lands the streaming seam (P7/P8): the response body-source concept, the generator state that streams it in chunks, the filter's resumable generation across pumps, and the session pump-while-pending driver.

## HttpHandlers component

Child plan `./HttpHandlersComponent/plan.md`. Creates `src/components/httphandlers/` as a new SHARED module `qor_httphandlers` (module file + CMakeLists mirroring `qor_echo`), wires `add_subdirectory` into `src/components/CMakeLists.txt`, and proves the empty component configures and builds.

## Static content handler

Child plan `./StaticContentHandler/plan.md`. Implements `staticcontent.{h,cpp}` in the new component per P5, including the MIME table and the body-source hand-off, and a `QORTestHTTPHandlers` suite over a temp-directory fixture covering 200+Content-Type, 404, traversal rejection, index resolution and prefix stripping.

## Wire the httpserver example

Child plan `./WireHttpserverExample/plan.md`. Registers the static handler and an example-local redirect handler (scheme in its ctor) on both protocols in `main.cpp` between creation and server construction, adds `webroot/` with a `QOR_EXAMPLE_WEBROOT_DIR` define, links `qor_httphandlers`, and smoke-runs the server with manual curl on both endpoints.

## Tests and build gate

Child plan `./TestsAndBuildGate/plan.md`. Full build of the touched targets, both HTTP test suites green, and the doc/memory-bank updates (`docs/wiki/modules/qor_http.md`, `memory-bank/systemPatterns.md`).

## Handoff

Root terminal (planted 30 Nov 2026, refined 30 Nov 2026). Execute with `/implement` in document order — the items are a dependency chain: `./HandlerInterfaceRegistry/plan.md` first (everything compiles against it), then `./FilterDispatch/plan.md`, `./HttpHandlersComponent/plan.md`, `./StaticContentHandler/plan.md`, `./WireHttpserverExample/plan.md`, with `./TestsAndBuildGate/plan.md` as the acceptance gate. P1–P8 are confirmed and promoted to D70–D77; the execution gate is open.
