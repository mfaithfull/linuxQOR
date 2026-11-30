---
Type: Plan
Title: "Frame the request body"
Parent: "../plan.md"
Level: 1
Cursor: 5
Items:
  - Title: Add the server request body token
    Status: Atomic
    Content:
  - Title: Wire the body into the request grammar
    Status: Atomic
    Content:
  - Title: Loop the filter over buffered requests
    Status: Atomic
    Content:
  - Title: Add filter framing tests
    Status: Atomic
    Content:
  - Title: Run the HTTP test suite
    Status: Atomic
    Content:
---

## Goal

Consume the request body (Content-Length and chunked) before the parser re-arms, so the stream always sits at the next request line and one connection can carry many requests.

## Context

- Parent goal: make `examples/advanced/httpserver` a near-copy of `examples/intermediate/server` (HTTPProtocol instead of EchoProtocol) and make the HTTP server speak HTTP/1.1 correctly over persistent connections, where one session, pipeline and filter are reused across every request on a connection.
- Parent decisions inherited: H2 (keep the one-socket/one-session/one-pipeline/one-filter skeleton); H3 (body framing lives in `HTTPFilter` before the parser re-arm; a request is complete only once headers and body are consumed).
- Sibling items: `Mirror the echo example`, `Apply connection policy`, `Drive sessions asynchronously`.
- The request grammar is `request-line *( field-line ) CRLF` (`src/components/protocols/http/server/requestparser/requesttoken.cpp:16-26`); it stops at the blank line and never consumes the body. `HTTPFilter::WriteAcknowledge` (`src/components/protocols/http/filter.cpp:32-58`) handles one request per call and re-arms the parser at `filter.cpp:48-49`.
- The client side already has a complete body parser to model on: `src/components/protocols/http/client/responseparser/bodytoken.{h,cpp}` — `Framing::{Forbidden,Length,Chunked,UntilEOS}`, `ScanHeaders()` popping nodes above the enclosing node then restoring them, and the chunk phase machine (`bodytoken.cpp:75-289`).
- `HTTPRequest` already has `SetBody`/`GetBody` (`src/components/protocols/http/request/request.h:124-132`).
- Token ids live in `httpRequestToken` (`src/components/protocols/http/server/requestparser/tokendefs.h:36-77`); there is no `body` entry yet.

## Decisions

- F1: Model the server token on the client `body` token but drop `UntilEOS`: a server request without `Content-Length` or `Transfer-Encoding` has no body (`Framing::Forbidden`), per RFC 9112 6.3.
- F2: The body token is a member of the `request` Sequence, entered after the header-terminating CRLF; it scans the already-parsed field nodes for framing exactly as the client `body::ScanHeaders` does, keyed on `httpRequestToken::request`.
- F3: `WriteAcknowledge` loops: feed, parse, and handle each complete request until the parser reports no more complete requests in the buffered data; the parser is re-armed per request, and `FinalParse` is not used to mean end-of-connection on a live stream.

## Add the server request body token

Create `src/components/protocols/http/server/requestparser/bodytoken.h`/`.cpp` and `nodes/bodynode.h` (a `BodyNode` carrying `std::string m_body`, keyed on a new `httpRequestToken::body` entry added to `tokendefs.h` and its name map). Port the framing decision and chunk machine from `client/responseparser/bodytoken.cpp`, with F1's framing set. Add the `// doc: docs/src/components/protocols/http/server/requestparser/bodytoken.md` line to each new file per the repo doc-link convention.

## Wire the body into the request grammar

Extend the `request` Sequence constructor (`requesttoken.cpp:16-26`) to append the new `body` state after the header CRLF. In `request::Emit` (`requesttoken.cpp:36-172`), pop the `BodyNode` when present and call `httpRequest->SetBody(...)`. A request with no framing fields completes with an empty body without consuming stream bytes.

## Loop the filter over buffered requests

Rework `HTTPFilter::WriteAcknowledge` (`filter.cpp:32-58`) per F3: after `FeedParser`, loop `FinalParse`/`IsComplete`/`PopNode`/`HandleRequest`/re-arm while a complete request remains buffered, so one TCP segment carrying request N's body plus request N+1's headers is served without another `Receive`. Report `itemCount = m_sinkBuffer.UnreadCount()` once after the loop.

## Add filter framing tests

Extend `test/components/protocols/http/test_httpfilter.cpp` with cases: POST with `Content-Length` body (body arrives, stream sits at next request line), chunked request body, and two pipelined requests in one `Filter` call producing two responses. Add `test_httpfilter.cpp` to `test/components/protocols/http/CMakeLists.txt` as a `QORTestHTTPFilter` target — it exists on disk but is not built today.

## Run the HTTP test suite

Build and run `QORTestHTTPFilter`, `QORTestHTTPRequestParse`, `QORTestHTTPRequestGen`, `QORTestHTTPResponseGen`, `QORTestHTTPResponseParse`, `QORTestHTTPResponseSink`. Stop condition: all pass, including the new framing cases.
