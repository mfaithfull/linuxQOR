---
Type: WikiPage
PageType: module
Title: "qor_http"
Target: qor_http
Status: current
LastVerified: 2026-11-29
Claims: 28
Summary: "The largest leaf: 52 TUs are listed by the configured CMake target. HTTPSink feeds its parser, HTTPRequest holds a real URI (qor_uri), the request grammar parses bodies, the server filter loops over pipelined requests and carries keep-alive policy, the protocol instance carries an HttpScheme so the built-in server's /redirect answers scheme-correct, and the old http_old duplicate is gone from the tree while the index still remembers it."
Anchors:
  - { kind: in-tree, path: src/components/protocols/http, symbol: qor_http, verified: 2026-11-27 }
  - { kind: in-tree, path: src/components/protocols/http/CMakeLists.txt, symbol: qor_http, verified: 2026-11-28 }
  - { kind: in-tree, path: src/components/protocols/http/CMakeLists.txt, anchor: commit:43d00ab961bacfe2e52c544473096516ed4b570c, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/protocols/http/CMakeLists.txt, anchor: commit:247a9694e79a025bff31ff97116b6ca507562f4c, verified: 2026-11-27 }
  - { kind: in-tree, path: src/components/protocols/CMakeLists.txt, symbol: http, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/protocols/http/protocol.cpp, symbol: HTTPProtocol::GetReasonPhrase, verified: 2026-11-27 }
  - { kind: in-tree, path: src/components/protocols/http/server/httpservicefilter.cpp, symbol: HTTPFilter::WriteAcknowledge, verified: 2026-11-29 }
  - { kind: in-tree, path: src/components/protocols/http/server/httpservicefilter.h, symbol: KeepAlive, verified: 2026-11-29 }
  - { kind: in-tree, path: src/components/protocols/http/CMakeLists.txt, anchor: commit:df3ca52789c8e682967ecb15478da04415109924, verified: 2026-11-28 }
  - { kind: in-tree, path: src/components/protocols/http/response/response.h, symbol: SetKeepAlive, verified: 2026-11-28 }
  - { kind: in-tree, path: src/components/protocols/http/server/requestparser/bodytoken.h, symbol: requestbody, verified: 2026-11-28 }
  - { kind: in-tree, path: src/components/protocols/http/server/requestparser/nodes/bodynode.h, symbol: RequestBodyNode, verified: 2026-11-28 }
  - { kind: in-tree, path: src/components/protocols/http/server/responsegenerator/state.h, symbol: ResponseGenHeader, verified: 2026-11-28 }
  - { kind: in-tree, path: src/components/protocols/http/CMakeLists.txt, anchor: commit:65e93f974915d54547becd3c9eb539a71f9a9b64, verified: 2026-11-28 }
  - { kind: in-tree, path: src/components/protocols/http/CMakeLists.txt, anchor: commit:ab3bd52670ff96a12d0bf7b0ec27ddc15db6467e, verified: 2026-11-28 }
  - { kind: in-tree, path: src/components/protocols/http/client/responsesink/sink.cpp, symbol: HTTPSink::HTTPSink, verified: 2026-11-27 }
  - { kind: in-tree, path: src/components/protocols/http/client/responsesink/sink.h, symbol: HTTPSink, verified: 2026-11-27 }
  - { kind: in-tree, path: src/framework/data/pipeline/flow.h, symbol: FlowState, verified: 2026-11-20 }
  - { kind: in-tree, path: src/framework/data/pipeline/sink.h, symbol: Sink, verified: 2026-11-20 }
  - { kind: in-tree, path: src/framework/data/pipeline/buffercontext.h, symbol: BufferContext, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/protocols/http/client/responseparser/responsetoken.cpp, symbol: response::Prepare, verified: 2026-11-27 }
  - { kind: in-tree, path: src/components/protocols/http/CMakeLists.txt, anchor: commit:e1822f09171874b9215f62ff06ef933be6958fe9, verified: 2026-11-28 }
  - { kind: in-tree, path: src/components/protocols/http/scheme.h, symbol: HttpScheme, verified: 2026-11-28 }
Sources:
  - hook-43d00ab961-qor_http
  - hook-247a9694e7-qor_http
  - hook-65e93f9749-qor_http
  - hook-ab3bd52670-qor_http
  - hook-e1822f0917-qor_http
  - hook-df3ca52789-qor_http
Judges:
  - cmake --build cmakebuild --target qor_http --parallel 8
---

# qor_http

Configured at `protocols/CMakeLists.txt:4`; the judge command is
`cmake --build cmakebuild --target qor_http --parallel 8`. The largest folder of the six
leaves: 162 files, 11,413 physical lines, 52 `.cpp` and 107 `.h`.
`repo_map.md:113`, `deps.dot:134`, `purposes.md:93` and `FEATURES.md:96` index
it - and `FEATURES.md:96` is the only leaf row that says "Incomplete".

- **Duplicate gone, index stale:** `set(target qor_http)` now appears only in
  `http/CMakeLists.txt:1`; `http_old` is absent from the tree and
  `protocols/CMakeLists.txt:1-4` adds only `echo`, `uri`, `yaml` and `http`.
  The index still remembers the old shape: `purposes.md:93` calls `http_old`
  redundant ref code, and `repo_map.md:27` and `:114` still name it as the
  duplicate target.
- Of 52 `.cpp` files the build compiles all 52 (`CMakeLists.txt:4-55`): the
   request grammar includes `server/requestparser/request_bodytoken.cpp` (`:33`), and
   `protocol.cpp` and `server/httpservicefilter.cpp` sit on the source list (`:5-6`).
- One object name per TU: the source list holds `client/responseparser/bodytoken.cpp`
   (`CMakeLists.txt:53`) beside `server/requestparser/request_bodytoken.cpp` (`:33`) - the
   `request_` prefix is what keeps the request and response body parsers from compiling to
   one object name (`CMakeLists.txt`, `commit:ab3bd52670`).
- The grammar TUs are all on the source list: the request side runs from
   `server/requestparser/requestparser.cpp` (`CMakeLists.txt:13`) through
   `userinfotoken.cpp` (`:48`), and the response side runs from
   `client/responseparser/versiontoken.cpp` (`:49`) through
   `responsetoken.cpp` (`:54`).
- The two directions are now split: `GetNewRequestFilter` returns
  `new_ref<HTTPFilter>(m_scheme, GetRequestBufferSize())` (`protocol.cpp:27-30`) while
  `GetNewResponseFilter` returns a plain pass-through
  `pipeline::InlineFilter<byte>(GetResponseBufferSize())` (`:32-37`) - the
  server transforms nothing on the outgoing direction.
- The protocol instance carries a scheme: `HTTPProtocol(HttpScheme scheme)` stores
  `m_scheme` (`protocol.cpp:13`) and `GetScheme()` returns it (`:17-20`); `HttpScheme` is a
  two-value enum `Http`/`Https` (`scheme.h:13-17`) whose comment is explicit that it "carries no
  framing meaning" (`:10-12`) - it only lets the filter build scheme-correct `Location` headers
  and label request logs for the endpoint it is attached to.
- Buffer sizes are hard numbers: `HTTPFilter(HttpScheme scheme = HttpScheme::Http, size_t
  itemCount = 16384)` (`server/httpservicefilter.h:25`) and both protocol factories return 16384
  (`protocol.cpp:39-47`); `GetRequestBufferSize`/`GetResponseBufferSize`
  exist nowhere in `src/framework/data/pipeline` - http-local additions to
  the base Protocol, like echo's `GetMaxEchoSize`.
- The built-in server is a demo hard-coded in the filter: `GET` gets
   200 + `text/plain` + "Hello, World!", every other method 405 +
   "Method Not Allowed" (`server/httpservicefilter.cpp:168-171`, `:175-177`), under
   `//TODO: Replace with per path handler dispatch` (`:148`); the one
   extra path is `GET /redirect`, which answers 301 with a scheme-correct
   `Location` built from the `Host` header (`:151-165`).
- Dead path rewrite: `if(Request->GetPath() == "/") Request->SetPath
   ("/index.html")` (`server/httpservicefilter.cpp:141-144`) - nothing on the response path
   reads the path afterwards.
- `GetReasonPhrase` delegates to `HTTPReasonPhrase` (`protocol.cpp:49-52`);
   the 59-case switch lives in `reasonphrase.h:12-76` and the shipped typos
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
- `Headers` is a case-insensitive `unordered_multimap` (`headers/headers.h:14`) -
  the only case-folded container in these six targets.
- `HTTPResponse` defaults to version 1.1, status 0 and keep-alive true
   (`response.h:24`, `:220`); `SetStatus` returns `bool`, rejecting
   out-of-range values with a `warning` flyer and keeping the old code
   (`:40-49`); the object holds TWO payload strings - `SetValue` (`:30`) and
   `SetBody` (`:177`) - and a persistence flag read by the generator through
   `KeepAlive()` (`:200-208`).
- Client end pieces are real pipeline parts: `HTTPSource :
  pipeline::Source` (`source.h:18`) and `HTTPSink : pipeline::Sink`
  (`sink.h:20`); both bodies are generated by Workflows -
   `HTTPRequestGenerator` (`requestgenerator.h:17`) and
   `responsegenerator::HTTPResponseGenerator : Workflow` (`responsegenerator.h:17`,
   namespace `responsegenerator` inside namespace `http`).
- `HTTPSink` now feeds its parser: the ctor wires `m_codeBuffer(65536)`,
  `m_context` and `m_parser` and sets the initial step to `response`
  (`sink.cpp:13-15`); `WriteBytes` widens the byte stream to `uint32_t`
  code points and parses (`:62-103`); `Write` drives `FinalParse` and
  `ExtractResponse` once the buffer reports EOS (`:48-59`);
  `ExtractResponse` pops a `ResponseNode` into `m_response` (`:105-119`).
  The commented-out `SetData` line and its C4100 warnings are gone.
- The byte hook is an override now: `WriteBytes(byte*, size_t)`
  (`sink.h:36`) matches the base's protected hook
  (`src/framework/data/pipeline/sink.h:50`), and `Write` overrides the
  FlowState virtual (`sink.h:27`) - the lagging `Write(byte*, size_t)`
  overload is gone.
- Parser contexts are typed `uint32_t`, not `byte`: the grammar matches
    code points, so both sink and filter widen the byte stream before
    parsing (`sink.cpp:72-79`, `server/httpservicefilter.cpp:86-117`, comment `:84-85`).
- The filter drains a whole buffer of requests: `WriteAcknowledge` feeds the
   source buffer into a `uint32_t` code buffer (`server/httpservicefilter.cpp:35-39`, `:86-117`),
   loops while `Parse()` or `DrainParse()` completes a request (`:47-58`),
   handles each `RequestNode` (`:60-64`), resets and re-arms the parser
   (`:66-68`), stops when the code context is empty (`:70-73`), and reports
   `itemCount = m_sinkBuffer.UnreadCount()` (`:79`) so the pipeline pushes the
   response size, not the request size it read.
- The filter carries the connection policy: `HTTPFilter::KeepAlive()` returns
   `m_keepAlive` (`server/httpservicefilter.h:32-35`, `:45`); `HandleRequest` decides it from the
   request version and `Connection` header (`server/httpservicefilter.cpp:127-136`), puts it on
   the response (`:139`), and the response generator emits `Connection`
   accordingly (`server/responsegenerator/state.h:311-321`).
- The request grammar parses bodies: `requestbody` frames a body by
   `Content-Length` or chunked `Transfer-Encoding`
   (`server/requestparser/bodytoken.h:15-45`, `server/requestparser/request_bodytoken.cpp#requestbody`),
   publishes a `RequestBodyNode`
   (`server/requestparser/nodes/bodynode.h:16-35`), and `request` pushes the
   body state (`server/requestparser/requesttoken.cpp:26`) and sets the parsed
   body on the request (`:180`).
- Index drift: the link line names seven libraries (`CMakeLists.txt:66-67`,
   ending `qor_parser qor_uri`) while `repo_map.md:113` and `deps.dot:134`
  both show five - `qor_parser` and `qor_uri` missing; `repo_map.md:27` and
  `:114` still call `qor_http` a duplicate target name; `add_module.md:42`
  documents a six-lib core.
- Consumers, counted: `examples/advanced/httpserver/CMakeLists.txt:14-17`
  links `qor_netserver qor_http qor_parser qor_generator qor_uri` and
  `main.cpp:43-44` runs two `NetworkServer`s - 5080 with plain
  `HTTPProtocol()`, 5443 with `HTTPProtocol(HttpScheme::Https)` and a
  `TlsConfig` (`:39-41`) - driven together by `DualServerWorkflow`
  (`:46-47`); `examples/intermediate/server/
  CMakeLists.txt:16` links `qor_http qor_parser qor_uri`;
  `examples/experimental/curlike/CMakeLists.txt:16` links
  `qor_http qor_httpclient qor_netclient`, and its workflow holds an
  `HTTPClient` member (`workflow.h:46`);
  `examples/experimental/requestread/CMakeLists.txt:15` links it;
  `qor_httpclient` links it (`clients/http/CMakeLists.txt:13`, edge at
  `deps.dot:122`); `test/operational/CMakeLists.txt:33` links it.
- The test situation, read to the boundary: `test/CMakeLists.txt:144`
  adds the http test dir and six executables - `QORTestHTTPRequestGen`,
  `QORTestHTTPRequestParse`, `QORTestHTTPResponseGen`,
  `QORTestHTTPResponseParse`, `QORTestHTTPResponseSink`, `QORTestHTTPFilter`
  (`test/.../http/CMakeLists.txt:5-10`) - link `qor_http qor_uri` (`:16`);
  the old QORTest filter source line remains commented (`test/CMakeLists.txt:68`).
- Bootstrap: 15 lines, `ThisModule` returns a static Module "Querysoft
  Open Runtime: HTTP Protocol Module" (`qor_http.cpp:11-14`).

## Failure modes

- A parse failure answers nothing: if the request grammar never completes,
   `WriteAcknowledge` breaks before `HandleRequest` and `itemCount` lands on
   `m_sinkBuffer.UnreadCount()` - zero (`server/httpservicefilter.cpp:47-58`, `:79`) - so the
   connection gets no response at all; the old `//TODO: return a Bad
   Request Response` comment is gone along with the path it annotated.
- The filter answers every connection from one template: a successful
   GET always produces the same "Hello, World!" body (`server/httpservicefilter.cpp:168-171`) -
   no path, host or body from the request reaches the response except the
   one hard-coded `/redirect` branch (`:151-165`), and the
   TODO at `:148` marks the missing per-path dispatch.
- The dead path rewrite (`server/httpservicefilter.cpp:141-144`) rewrites `/` to
  `/index.html` on a request object the demo response never consults.

## See also

[[qor_echo]] [[qor_jip]] [[qor_parser]] [[qor_pipeline]] [[qor_uri]]
[[qor_httpclient]] [[qor_netserver]] [[qor_module]]
