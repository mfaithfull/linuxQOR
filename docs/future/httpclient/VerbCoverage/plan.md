---
Type: Plan
Title: "Verb coverage and generic Send"
Parent: ../plan.md
Level: 1
Cursor: 6
Items:
  - Title: Declare the verb API and generic Send in httpclient.h
    Status: Atomic
    Content: "Done: public cores Post/Put/Patch/Delete(path, headers, body, contentType) and Head/Options(path, headers); inline (path), (path, headers), (path, params, headers) overloads via HTTPRequest::AppendQueryParams; Send already public; private BuildRequest(method, path, headers) + DoVerb."
  - Title: Implement the body-carrying verbs
    Status: Atomic
    Content: "Done: DoVerb sets body when non-empty, AddHeader(Content-Type) when non-empty, Send->Receive; Get refactored onto DoVerb."
  - Title: Implement the bodyless verbs
    Status: Atomic
    Content: "Done: Head/Options/Delete delegate to DoVerb; Delete keeps the body overload."
  - Title: Write the loopback canned-response listener fixture
    Status: Atomic
    Content: "Done: qortest::LoopbackListener in test_loopbacklistener.{h,cpp}; platform Sockets subsystem (AddSubsystem runs Setup), binds 127.0.0.1:18080..18099 (winqor GetSockName out-param bug blocks ephemeral), ServeLoop thread captures request (headers + Content-Length body), sends canned response, WaitForRequest/CapturedRequest. Test references qor::ImplementsSockets() to force the winqor_sockets DLL import; CMake copies the OpenSSL DLLs the sockets DLL needs."
  - Title: Add verb framing tests using the fixture
    Status: Atomic
    Content: "Done: HTTPClientVerbSuite 7 cases (get origin-form+Host+body, post body/Content-Type/auto Content-Length, put body, delete body, head no Content-Length, options, params overload POST /search?q=1)."
  - Title: Build and run gate for the verb tests
    Status: Atomic
    Content: "Done: [OK](18/18) exit=0; all 7 QORTestHTTP* suites still green. Gate found a real bug: HTTPSink never drained the parser, so zero-body responses (Content-Length: 0, 204) never completed and Receive() returned a null ref. Fixed in responsesink/sink.cpp (Parse then DrainParse, mirroring httpservicefilter) and documented; facade Receive() now pumps until the sink is complete."
---

## Goal

The D67 minimal surface — `Post`/`Put`/`Patch`/`Delete`/`Head`/`Options` as thin wrappers over a generic `Send(ref_of<HTTPRequest>)` — so every REST verb in the target shape is callable.

## Context

Inherited from the parent plan: .NET-`HttpClient`-shaped REST facade over the qor_http client parts. Locked decisions D62-D69. Sibling items: Promote the prototype; Base address (both land before this — verbs build on the base-URL request path); Keep-alive/sink re-arm; Result/error model; Timeouts; Integration test.

Evidence: the generator already frames bodies — auto `Content-Length` (`client/requestgenerator/state.h:296-300`), chunked with trailers (`:288-295`, `RequestGenBody:441-493`); `HTTPRequest::SetMethod`/`SetBody` (`request.h:38,124`); query helpers `AppendQueryParams`/`ParamsToQueryStr` (`request.h:235-236`); the dead port's `client.h` verb set (deleted per D66) is the shape checklist. Until ResultErrorModel lands, verbs return the current `HTTPResponse`/bool shape.

## Decisions

Inherited: D63, D67 (the exact overload set), D69 (all verbs stay members of `HTTPClient` — one class).

Local: verb wrappers only build the `HTTPRequest` (method, merged URI, headers, body, content-type) and delegate to `Send`/`Receive`; no per-verb socket logic.

## Declare the verb API and generic Send in httpclient.h

Per D67: `Post`/`Put`/`Patch`: `(path)`, `(path, headers)`, `(path, headers, body, contentType)`, `(path, params, headers)`; `Delete`: same four; `Head`/`Options`: `(path)`, `(path, headers)`; plus `bool Send(ref_of<HTTPRequest>)` public and a private `BuildRequest(method, path, headers)` helper.

## Implement the body-carrying verbs

In `httpclient.cpp`: `Post`/`Put`/`Patch` set method, merged URI, headers, `SetBody`, and `Content-Type` header when contentType is non-empty; `params` overloads route through `AppendQueryParams`.

## Implement the bodyless verbs

`Head`/`Options` (no body) and `Delete` (body overload allowed) in `httpclient.cpp`, same delegation.

## Write the loopback canned-response listener fixture

New `test/components/io/network/clients/http/test_loopbacklistener.{h,cpp}`: one class — bind loopback ephemeral port, accept one connection, read the request (headers complete + body per `Content-Length`), expose the captured bytes, then write a canned response string; reusable for several sequential connections. This fixture also serves the KeepAliveClient and error-path tests.

## Add verb framing tests using the fixture

Extend `test_httpclient.cpp`: for each verb, point the facade at the fixture, assert the captured wire bytes carry the right method line, origin-form target, `Host`, `Content-Length`/body for body-carrying calls, and that a canned `200` comes back parsed.

## Build and run gate for the verb tests

`cmake --build cmakebuild --target QORTestHTTPClient` then run. Stop condition: `[OK](n/n) exit=0`.
