---
Type: WikiPage
PageType: module
Title: "qor_http"
Target: qor_http
Status: current
LastVerified: 2026-11-27
Claims: 25
Summary: "The largest leaf and now a green judge: the 20 Nov link wall (LNK1120, 96 unresolved) fell when commit:247a9694e7 uncommented the grammar TUs and commit:f189974cf6 put protocol.cpp and filter.cpp back on the line - 51 TUs compile and link to a 4.2 MB dll. HTTPSink feeds its parser, HTTPRequest holds a real URI (qor_uri), the reason-phrase typos are fixed; what remains demo-shaped is the one-template filter that answers every request with Hello, World! - and the duplicate http_old declaration resolved by D5: built once, declared twice."
Anchors:
  - { kind: in-tree, path: src/components/protocols/http, symbol: qor_http, verified: 2026-11-27 }
  - { kind: in-tree, path: src/components/protocols/http/CMakeLists.txt, symbol: qor_http, verified: 2026-11-27 }
  - { kind: in-tree, path: src/components/protocols/http/CMakeLists.txt, anchor: commit:43d00ab961bacfe2e52c544473096516ed4b570c, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/protocols/http/CMakeLists.txt, anchor: commit:247a9694e79a025bff31ff97116b6ca507562f4c, verified: 2026-11-27 }
  - { kind: in-tree, path: src/components/protocols/CMakeLists.txt, symbol: http, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/protocols/http/protocol.cpp, symbol: HTTPProtocol::GetReasonPhrase, verified: 2026-11-27 }
  - { kind: in-tree, path: src/components/protocols/http/filter.cpp, symbol: HTTPFilter::WriteAcknowledge, verified: 2026-11-27 }
  - { kind: in-tree, path: src/components/protocols/http/client/responsesink/sink.cpp, symbol: HTTPSink::HTTPSink, verified: 2026-11-27 }
  - { kind: in-tree, path: src/components/protocols/http/client/responsesink/sink.h, symbol: HTTPSink, verified: 2026-11-27 }
  - { kind: in-tree, path: src/framework/data/pipeline/flow.h, symbol: FlowState, verified: 2026-11-20 }
  - { kind: in-tree, path: src/framework/data/pipeline/sink.h, symbol: Sink, verified: 2026-11-20 }
  - { kind: in-tree, path: src/framework/data/pipeline/buffercontext.h, symbol: BufferContext, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/protocols/http/client/responseparser/responsetoken.cpp, symbol: response::Prepare, verified: 2026-11-27 }
Sources:
  - hook-43d00ab961-qor_http
  - hook-247a9694e7-qor_http
Judges:
  - cmake --build cmakebuild --target qor_http --parallel 8
---

# qor_http

Configured at `protocols/CMakeLists.txt:4`, judge-GREEN on 27 Nov 2026:
`cmake --build cmakebuild --target qor_http --parallel 8` exits 0 - all 51 TUs
compile and link into `cmakebuild/src/components/protocols/http/Debug/qor_http.dll`
(4,221,440 bytes, stamped 27 Nov 2026 21:06). The largest folder of the six
leaves: 159 files, 12,501 physical lines, 51 `.cpp` and 105 `.h`.
`repo_map.md:113`, `deps.dot:134`, `purposes.md:93` and `FEATURES.md:96` index
it - and `FEATURES.md:96` is the only leaf row that says "Incomplete".

- **Declared twice, built once (D5):** `set(target qor_http)` appears
  in BOTH `http/CMakeLists.txt:1` and `http_old/CMakeLists.txt:1`;
  `wiki-census targets` prints `declared_twice = [qor_http]`. Only
  `protocols/CMakeLists.txt:1-4` decides - it adds `http`, never
  `http_old`, and no CMakeLists anywhere references `http_old`. This
  page is the one place a reader looks for why two folders name one
  target: `purposes.md:93` records `http_old` as redundant ref code,
  not built, excluded from the repo map and ctags.
- Of 51 `.cpp` files the build compiles all 51 (`CMakeLists.txt:4-54`): the
  comment-out that `commit:43d00ab961` left behind was undone in two steps -
  `commit:247a9694e7` put the request side and the grammar TUs back, and
  `commit:f189974cf6` put `protocol.cpp` and `filter.cpp` back (`:5-6`).
- Judge evidence: exit 0 on 27 Nov 2026; the fatal LNK1120 and its 96 unresolved
  externals from the 20 Nov build are gone - the `Prepare`/`Emit`/`Fail` bodies
  of the URI-grammar token classes are compiled from `server/requestparser/`
  (`CMakeLists.txt:13-47`) and the response grammar from
  `client/responseparser/` (`:48-53`).
- The two directions are now split: `GetNewRequestFilter` returns
  `new_ref<HTTPFilter>(GetRequestBufferSize())` (`protocol.cpp:22-25`) while
  `GetNewResponseFilter` returns a plain pass-through
  `pipeline::InlineFilter<byte>(GetResponseBufferSize())` (`:27-32`) - the
  server transforms nothing on the outgoing direction.
- Buffer sizes are hard numbers: `HTTPFilter(size_t itemCount = 16384)`
  (`filter.h:24`) and both protocol factories return 16384
  (`protocol.cpp:34-42`); `GetRequestBufferSize`/`GetResponseBufferSize`
  exist nowhere in `src/framework/data/pipeline` - http-local additions to
  the base Protocol, like echo's `GetMaxEchoSize`.
- The built-in server is a demo hard-coded in the filter: `GET` gets
  200 + `text/plain` + "Hello, World!", every other method 405 +
  "Method Not Allowed" (`filter.cpp:105-116`), under
  `//TODO: Replace with per path handler dispatch` (`:104`).
- Dead path rewrite: `if(Request->GetPath() == "/") Request->SetPath
  ("/index.html")` (`filter.cpp:99-102`) - nothing on the response path
  reads the path afterwards.
- `GetReasonPhrase` delegates to `HTTPReasonPhrase` (`protocol.cpp:44-47`);
  the 59-case switch lives in `reasonphrase.h:16-75` and the shipped typos
  are fixed - "Non-Authoritative Information" (`:22`), "HTTP Version Not
  Supported" (`:70`); default returns an empty string (`:76`).
- `HTTPRequest` holds a real URI: `SetURI`/`GetURI` (`request.h:48-56`),
  `URI m_uri` (`:260`), a `RequestTargetForm` enum (`:23`), and
  `GetPath`/`GetQuery` delegate to it (`:91`, `:101`) - the
  `//TODO: URI object ?` is gone.
- The client machinery that used to sit in `HTTPRequest`'s private block -
  content receiver, upload/download progress, `m_maxRedirectCount`,
  `m_startTime` - is gone, and `request.cpp` is a live TU
  (`CMakeLists.txt:10`).
- `Headers` is a case-insensitive `unordered_multimap` (`headers.h:14`) -
  the only case-folded container in these six targets.
- `HTTPResponse` defaults to version 1.1 and status 0 (`response.h:24`);
  `SetStatus` returns `bool`, rejecting out-of-range values with a
  `warning` flyer and keeping the old code (`:40-49`); the object holds
  TWO payload strings - `SetValue` (`:30`) and `SetBody` (`:177`).
- Client end pieces are real pipeline parts: `HTTPSource :
  pipeline::Source` (`source.h:18`) and `HTTPSink : pipeline::Sink`
  (`sink.h:20`); both bodies are generated by Workflows -
  `HTTPRequestGenerator` (`requestgenerator.h:17`) and
  `response::HTTPResponseGenerator : Workflow` (`responsegenerator.h:15-17`,
  namespace `response` inside namespace `http`).
- `HTTPSink` now feeds its parser: the ctor wires `m_codeBuffer(65536)`,
  `m_context` and `m_parser` and sets the initial step to `response`
  (`sink.cpp:11-13`); `WriteBytes` widens the byte stream to `uint32_t`
  code points and parses (`:40-74`); `Write` drives `FinalParse` and
  `ExtractResponse` once the buffer reports EOS (`:26-38`);
  `ExtractResponse` pops a `ResponseNode` into `m_response` (`:76-88`).
  The commented-out `SetData` line and its C4100 warnings are gone.
- The byte hook is an override now: `WriteBytes(byte*, size_t)`
  (`sink.h:33`) matches the base's protected hook
  (`src/framework/data/pipeline/sink.h:50`), and `Write` overrides the
  FlowState virtual (`sink.h:27`) - the lagging `Write(byte*, size_t)`
  overload is gone.
- Parser contexts are typed `uint32_t`, not `byte`: the grammar matches
  code points, so both sink and filter widen the byte stream before
  parsing (`sink.cpp:50-56`, `filter.cpp:77-84`, comment `:60-61`).
- The filter re-arms itself: after a complete request `WriteAcknowledge`
  installs a fresh `request` state (`filter.cpp:48-49`) and reports
  `itemCount = m_sinkBuffer.UnreadCount()` (`:55`) so the pipeline pushes
  the response size, not the request size it read.
- Orphan: `server/httpservicefilter.h` is 0 bytes and referenced
  nowhere in the live tree; the class name `HttpServiceFilter` exists
  only in `http_old/httpservicefilter.h:32` - migration debris.
- Index drift: the link line names seven libraries (`CMakeLists.txt:65-66`,
  ending `qor_parser qor_uri`) while `repo_map.md:113` and `deps.dot:134`
  both show five - `qor_parser` and `qor_uri` missing; `add_module.md:42`
  documents a six-lib core.
- Consumers, counted: `examples/advanced/httpserver/CMakeLists.txt:20`
  links `qor_http qor_parser` and runs `NetworkServer(5080,
  HTTPProtocol)` (`httpserverapp.cpp:81`); `examples/intermediate/server/
  CMakeLists.txt:16` links `qor_http qor_parser qor_uri`;
  `examples/experimental/curlike/CMakeLists.txt:16` holds
  `HTTPSource m_source; HTTPSink m_sink;` members (`httpclient.h:183-184`);
  `examples/experimental/requestread/CMakeLists.txt:15` links it;
  `qor_httpclient` links it (`clients/http/CMakeLists.txt:13`, edge at
  `deps.dot:122`); `test/operational/CMakeLists.txt:33` links it.
- The test situation, read to the boundary: `test/CMakeLists.txt:133`
  adds the http test dir and five executables - `QORTestHTTPRequestGen`,
  `QORTestHTTPRequestParse`, `QORTestHTTPResponseGen`,
  `QORTestHTTPResponseParse`, `QORTestHTTPResponseSink`
  (`test/.../http/CMakeLists.txt:5-9`) - link `qor_http qor_uri` (`:15`);
  the one filter test is still commented out (`test/CMakeLists.txt:68`).
- Bootstrap: 15 lines, `ThisModule` returns a static Module "Querysoft
  Open Runtime: HTTP Protocol Module" (`qor_http.cpp:11-14`).

## Failure modes

- A parse failure answers nothing: if the request grammar never completes,
  `WriteAcknowledge` skips `HandleRequest` and `itemCount` lands on
  `m_sinkBuffer.UnreadCount()` - zero (`filter.cpp:40-55`) - so the
  connection gets no response at all; the old `//TODO: return a Bad
  Request Response` comment is gone along with the path it annotated.
- The filter answers every connection from one template: a successful
  GET always produces the same "Hello, World!" body (`filter.cpp:105-110`) -
  no path, host or body from the request reaches the response, and the
  TODO at `:104` marks the missing per-path dispatch.
- The dead path rewrite (`filter.cpp:99-102`) rewrites `/` to
  `/index.html` on a request object the demo response never consults.

## See also

[[qor_echo]] [[qor_jip]] [[qor_parser]] [[qor_pipeline]] [[qor_uri]]
[[qor_httpclient]] [[qor_netserver]] [[qor_module]]
