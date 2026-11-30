---
Type: Plan
Title: "Result and error model"
Parent: ../plan.md
Level: 1
Cursor: 6
Items:
  - Title: Define the Error enum and Result type
    Status: Atomic
    Content:
  - Title: Change the facade methods to return Result
    Status: Atomic
    Content:
  - Title: Map socket and parse failures to Error values
    Status: Atomic
    Content:
  - Title: Update curlike to the Result API
    Status: Atomic
    Content:
  - Title: Test the error paths
    Status: Atomic
    Content:
  - Title: Build and run gate for the Result model
    Status: Atomic
    Content:
---

## Goal

Callers can distinguish DNS/connect/timeout/parse failures from HTTP statuses: every facade call returns a qor-native `Result { Error error; ref_of<HTTPResponse> response; }` instead of a response faked with `"Failed to Send"`.

## Context

Inherited from the parent plan: .NET-`HttpClient`-shaped REST facade over the qor_http client parts. Locked decisions D62-D69, especially D63 (methods return `Result`). Sibling items: Promote the prototype; Base address; Verb coverage; Keep-alive/sink re-arm (all land first — the receive loop and connection policy are where failures are observed); Timeouts; Integration test.

Evidence: failures are faked today as a response carrying `"Failed to Send"` (`curlike/httpclient.cpp:65-67`, `httpclient.h:104-107`); the dead port's `Error` enum is the vocabulary starting point — `client.h:51-53` only forward-declares it (the definition lived in the already-deleted `protocols/http/result.h`); the values the port actually uses, captured before the D66 deletion, are `Success, Unknown, Connection, ExceedRedirectCount, SSLConnection, Write, Canceled, Compression, Read, SSLPeerCouldBeClosed_, UnsupportedMultipartBoundaryChars, ProxyConnection, SSLLoadingCerts, SSLServerVerification, SSLServerHostnameVerification`; qor's error flyers exist (`src/qor/flyers/error/error.h`, already included by `response.h:16`).

## Decisions

Inherited: D63, D69 (the `Result`/`Error` vocabulary shares one header with the facade's own types — `httpclientresult.h` is its own file since it is a substantial value type used independently).

Local: `Error` is a plain `enum class`, not an exception path; a successful HTTP exchange always carries a response and `Error::None`, including 4xx/5xx statuses (those are HTTP results, not client errors).

## Define the Error enum and Result type

New `src/components/io/network/clients/http/httpclientresult.h`: `enum class Error { None, UnsupportedScheme, InvalidBaseUrl, ConnectionRefused, ConnectionClosed, TimedOut, SendFailed, ReceiveFailed, ParseFailed };` and `struct Result { Error error; ref_of<HTTPResponse>::type response; bool IsOk() const { return error == Error::None; } };`. Doc line after license header.

## Change the facade methods to return Result

Edit `httpclient.h`: every verb and `Send`/`Receive` returns `Result`; drop the `HTTPResponse failure; failure.SetValue(...)` fakes.

## Map socket and parse failures to Error values

Edit `httpclient.cpp`: `Connect()` false → `ConnectionRefused`; a 0-unit/failing pump before `IsComplete()` → `ConnectionClosed` (or `ReceiveFailed`); a completed pump whose sink parse failed → `ParseFailed`; an `https` base → `UnsupportedScheme`; an invalid base URL → `InvalidBaseUrl` (D68).

## Update curlike to the Result API

Edit `examples/experimental/curlike` call sites to check `result.IsOk()` and read `result.response`.

## Test the error paths

Extend `test_httpclient.cpp`: connect to a closed port → `ConnectionRefused`; `https` base → `UnsupportedScheme`; a server that sends a partial response then closes → `ConnectionClosed` (via the loopback listener fixture).

## Build and run gate for the Result model

`cmake --build cmakebuild --target qor_httpclient curlike QORTestHTTPClient`; run the test. Stop condition: `[OK](n/n) exit=0`.

## Done

All six items executed. `httpclientresult.h` defines `Error`/`Result`; `httpclient.{h,cpp}` verbs, `Send` and `Receive` return `Result` (faked failure responses removed). Mapping: invalid base → `InvalidBaseUrl` (checked in `DoVerb` before `Resolve`, which would otherwise build a malformed URI); https base → `UnsupportedScheme`; connect failure → `ConnectionRefused` (winqor escalates WSAECONNREFUSED into a thrown `qor::ErrorBase`, caught by `HTTPClient::TryConnect`); pump failure before sink completion → `ConnectionClosed`; sink parse failure → `ParseFailed` (`HTTPSink::IsInError()` = parser exception or completion without a `ResponseNode`, e.g. truncated `Content-Length`). curlike ignores the return value, so no change was needed. Four error-path tests added (closed port, https base, invalid base, partial response then close via the fixture's `CloseAfterSend`). Gate: `QORTestHTTPClient [OK](23/23)`, `QORTestHTTPResponseSink [OK](5/5)`, all seven `QORTestHTTP*` suites green (83 cases).
