---
Type: Plan
Title: "Base address and per-request URI resolution"
Parent: ../plan.md
Level: 1
Cursor: 7
Items:
  - Title: Write the HTTPBaseUrl value class header
    Status: Atomic
    Content:
  - Title: Write the HTTPBaseUrl parser implementation
    Status: Atomic
    Content:
  - Title: Replace the host/port ctor with the base-URL ctor
    Status: Atomic
    Content:
  - Title: Merge each call's path/query into the base URI
    Status: Atomic
    Content:
  - Title: Update curlike to the base-URL ctor
    Status: Atomic
    Content:
  - Title: Create the QORTestHTTPClient test target with base-URL cases
    Status: Atomic
    Content:
  - Title: Build and run gate for the test target
    Status: Atomic
    Content:
---

## Goal

`HTTPClient("http://host:port[/prefix]")` parses once; every call's path/query merges into that base so the request carries an origin-form target and the generator derives a correct `Host` for free — the .NET `BaseAddress` behaviour.

## Context

Inherited from the parent plan: .NET-`HttpClient`-shaped REST facade over the qor_http client parts. Locked decisions D62-D69. Sibling items: Promote the prototype (lands first — this plan edits the module it creates); Verb coverage; Keep-alive/sink re-arm; Result/error model; Timeouts; Integration test.

Evidence: `HTTPRequest::SetURI(const URI&)`/`GetURI` (`request.h:48,54`); `HostFieldValue` derives `Host` from the URI authority (`client/requestgenerator/state.h:75-92`); qor_uri `URI(const URI& base, const URI& reference)` does RFC 3986 reference resolution (`uri.h:26`); `URIBuilder` builds component-wise but has **no string parser** (`uribuilder.h:22-29`) — the base-URL string split must be hand-written in the module. D68: scheme is parsed, `https` rejected with `UnsupportedScheme` (the error value lands in ResultErrorModel; until then reject by returning an invalid base and failing calls).

## Decisions

Inherited: D62, D63 (base-URL ctor), D68 (scheme seam), D69 (HTTPBaseUrl is its own class/file).

Local: the base-URL split is hand-written in the module (`scheme "://" host [":" port] ["/" path-prefix]`, default port 80 for http); the merged per-call target uses `URI(base, reference)` with the reference built by `URIBuilder` from the call's path+query. The host/port ctor is removed, not kept as an alias. Deviation: the merge lives in `HTTPBaseUrl::Resolve(pathWithQuery)` (prefix join + query split + `URI(base.ToURI(), reference.Build())`) so it is unit-testable without the facade; the facade calls `Resolve` then `SetTargetForm(RequestTargetForm::OriginForm)` because `SetURI` selects AbsoluteForm for absolute URIs.

## Write the HTTPBaseUrl value class header

New `src/components/io/network/clients/http/httpbaseurl.h`: class `HTTPBaseUrl` — static `Parse(const std::string&)`, `IsValid()`, `GetScheme()`, `GetHost()`, `GetPort()`, `GetPathPrefix()`, `IsHttps()`, `ToURI()` (builds the qor `URI` via `URIBuilder`). Doc line after license header.

Done 28 Nov 2026: header written; also declares `Resolve(pathWithQuery)` (see Local decisions).

## Write the HTTPBaseUrl parser implementation

New `httpbaseurl.cpp`: split `scheme "://" authority [path-prefix]`; authority = host [":" port]; reject empty host, non-numeric port, missing scheme; default port 80 for `http`; `https` parses (IsHttps true) but the facade refuses it per D68.

Done 28 Nov 2026: parser rejects empty/non-numeric/over-65535 port and unknown scheme; `Resolve` added here too; `httpbaseurl.cpp` added to the module `CMakeLists.txt` sources.

## Replace the host/port ctor with the base-URL ctor

Edit `httpclient.h`: `explicit HTTPClient(const std::string& baseUrl)` replaces `(host, port)`; store the `HTTPBaseUrl`; `Configure`/`Connect` feed host/port from it.

Done 28 Nov 2026: ctor parses the base; wiring + `Configure(host, port)` happen only when `IsValid() && !IsHttps()`; invalid/https base makes `Send` return false (calls fail per D68 until ResultErrorModel lands).

## Merge each call's path/query into the base URI

Edit `httpclient.cpp`: request building becomes `req->SetURI(URI(base.ToURI(), reference))` where the reference carries `pathPrefix + call path` and the call query; result: origin-form `GetRequestTarget` and a non-empty `HostFieldValue` without caller effort.

Done 28 Nov 2026: `Get` does `req->SetURI(m_base.Resolve(path))` then `req->SetTargetForm(RequestTargetForm::OriginForm)` — `SetURI` alone would pick AbsoluteForm for the merged absolute URI.

## Update curlike to the base-URL ctor

Edit `examples/experimental/curlike` call sites to `HTTPClient("http://localhost:8080")`.

Done 28 Nov 2026: `workflow.cpp` now constructs `m_client("http://localhost:5080")` (the port the example's server uses); curlike builds.

## Create the QORTestHTTPClient test target with base-URL cases

New `test/components/io/network/clients/http/{CMakeLists.txt,test_main.cpp,test_httpclient.cpp}` per `add_module.md` §5-7 (link `qor_httpclient qor_http qor_uri` + platform blocks); register `add_subdirectory(components/io/network/clients/http)` in `test/CMakeLists.txt`. First cases: parse with/without port, with/without path prefix, empty-host and bad-port rejected, `https` flagged, merge of `"/things"` and `"?q=1"` yields the expected target and authority.

Done 28 Nov 2026: deviation — no separate `test_main.cpp`; `main()` lives in `test_httpclient.cpp` matching the `test/components/protocols/http` pattern. 11 cases incl. a generator-driven check that the merged URI yields `GET /api/things?q=1` with `Host: example.com:8080`. The target's POST_BUILD also copies the OpenSSL DLLs (qor_sockets dependency), mirroring `test/CMakeLists.txt`.

## Build and run gate for the test target

`cmake --build cmakebuild --target QORTestHTTPClient` then run the exe. Stop condition: `[OK](n/n) exit=0`.

Done 28 Nov 2026: `[OK](11/11) exit=0`; `qor_httpclient.dll` and `curlike.exe` also rebuilt clean.
