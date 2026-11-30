---
Type: WikiPage
PageType: module
Title: "qor_http"
Target: qor_http
Status: current
LastVerified: 2026-11-30
Claims: 30
Summary: "The largest leaf: 54 TUs are listed by the configured CMake target. HTTPSink feeds its parser, HTTPRequest holds a real URI (qor_uri), the request grammar parses bodies, the server filter loops over pipelined requests and carries keep-alive policy, the protocol owns an HTTPHandlerRegistry that the filter dispatches path+verb registrations through (null registry keeps the hardcoded demo), response bodies can ride a streamed HTTPBodySource across pumps, and the old http_old duplicate is gone from the tree while the index still remembers it."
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
  - { kind: in-tree, path: src/components/protocols/http/CMakeLists.txt, anchor: commit:eb1d9fe833ddd44ca1362cfe5b17254077903f2f, verified: 2026-11-30 }
  - { kind: in-tree, path: src/components/protocols/http/scheme.h, symbol: HttpScheme, verified: 2026-11-28 }
  - { kind: in-tree, path: src/components/protocols/http/server/handler/handlerregistry.cpp, symbol: HTTPHandlerRegistry::Lookup, verified: 2026-11-30 }
  - { kind: in-tree, path: src/components/protocols/http/response/bodysource.h, symbol: HTTPBodySource, verified: 2026-11-30 }
  - { kind: in-tree, path: src/components/protocols/http/server/responsegenerator/state.h, symbol: ResponseGenBodySource, verified: 2026-11-30 }
Sources:
  - hook-43d00ab961-qor_http
  - hook-247a9694e7-qor_http
  - hook-65e93f9749-qor_http
  - hook-ab3bd52670-qor_http
  - hook-e1822f0917-qor_http
  - hook-df3ca52789-qor_http
  - hook-eb1d9fe833-qor_http
Judges:
  - cmake --build cmakebuild --target qor_http --parallel 8
---

# qor_http

Configured at `protocols/CMakeLists.txt:4`; the judge command is
`cmake --build cmakebuild --target qor_http --parallel 8`. The largest folder of the six
leaves: 167 files, 13,758 physical lines, 54 `.cpp` and 110 `.h`.
`repo_map.md:113`, `deps.dot:134`, `purposes.md:93` and `FEATURES.md:96` index
it - and `FEATURES.md:96` is the only leaf row that says "Incomplete".

- **Duplicate gone, index stale:** `set(target qor_http)` now appears only in
  `http/CMakeLists.txt:1`; `http_old` is absent from the tree and
  `protocols/CMakeLists.txt:1-4` adds only `echo`, `uri`, `yaml` and `http`.
  The index still remembers the old shape: `purposes.md:93` calls `http_old`
  redundant ref code, and `repo_map.md:27` and `:114` still name it as the
  duplicate target.
- Of the `.cpp` files the build compiles all of them (`CMakeLists.txt:4-57`), now
   including `server/handler/handlerregistry.cpp` and `response/bodysource.cpp`;
   the request grammar includes `server/requestparser/request_bodytoken.cpp` (`:35`), and
   `protocol.cpp` and `server/httpservicefilter.cpp` sit on the source list (`:5-6`).
- One object name per TU: the source list holds `client/responseparser/bodytoken.cpp`
   (`CMakeLists.txt:55`) beside `server/requestparser/request_bodytoken.cpp` (`:35`) - the
   `request_` prefix is what keeps the request and response body parsers from compiling to
   one object name (`CMakeLists.txt`, `commit:ab3bd52670`).
- The grammar TUs are all on the source list: the request side runs from
   `server/requestparser/requestparser.cpp` (`CMakeLists.txt:15`) through
   `userinfotoken.cpp` (`:50`), and the response side runs from
   `client/responseparser/versiontoken.cpp` (`:51`) through
   `responsetoken.cpp` (`:56`).
- The two directions are now split: `GetNewRequestFilter` returns
  `new_ref<HTTPFilter>(m_scheme, GetRequestBufferSize(), m_handlers)` (`protocol.cpp:27-32`) -
  the protocol's shared `HTTPHandlerRegistry` rides on every per-connection
  filter - while `GetNewResponseFilter` returns a plain pass-through
  `pipeline::InlineFilter<byte>(GetResponseBufferSize())` (`:34-39`) - the
  server transforms nothing on the outgoing direction.
- The protocol instance carries a scheme: `HTTPProtocol(HttpScheme scheme)` stores
  `m_scheme` (`protocol.cpp:13`) and `GetScheme()` returns it (`:17-20`); `HttpScheme` is a
  two-value enum `Http`/`Https` (`scheme.h:13-17`) whose comment is explicit that it "carries no
  framing meaning" (`:10-12`) - it only lets the filter build scheme-correct `Location` headers
  and label request logs for the endpoint it is attached to.
- Buffer sizes: `HTTPFilter(HttpScheme scheme = HttpScheme::Http, size_t
  itemCount = 16384, ...)` (`server/httpservicefilter.h:28`); the request buffer is
  configurable through `HTTPProtocol::SetRequestBufferSize` (`protocol.cpp:53-56`,
  default 16384) and doubles as the chunk budget for streamed bodies, while
  `GetResponseBufferSize` still returns 16384 (`:46-49`) - http-local additions to
  the base Protocol, like echo's `GetMaxEchoSize`.
- The filter dispatches registered handlers: with a registry, `HandleRequest`
  calls `m_handlers->Lookup(path, method, handler, verbs)` and answers Handler
  (call `Handle`), VerbMiss (405 + `Allow` listing the mount's verbs) or no-match
   (fallback handler, else 404) (`server/httpservicefilter.cpp:193-234`); the
  registry matches exact paths first, then the longest prefix mount at a `/`
  boundary (`server/handler/handlerregistry.cpp`). A null registry - any
  construction that registers nothing - keeps the original hardcoded demo:
  `/` rewritten to `/index.html`, GET answers "Hello, World!", `/redirect`
  answers a scheme-correct 301, other methods 405 (`:153-192`).
- Response bodies can live outside the response object: `HTTPBodySource`
  (path + declared size, `response/bodysource.h:21-46`) set through
  `HTTPResponse::SetBodySource` (`response.h:197`) makes the generator emit
  `Content-Length` from the declared size and stream the file through the sink
  window in budget-sized chunks (`server/responsegenerator/state.h`,
  `ResponseGenBodySource`); the filter keeps the unfinished generator in
   `m_generator` and the session pumps until `HasPendingOutput()` drains
   (`server/httpservicefilter.cpp:241-291`, `src/components/io/network/server/netsession.h:61-72`).
- `GetReasonPhrase` delegates to `HTTPReasonPhrase` (`protocol.cpp:68-71`);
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
   (`CMakeLists.txt:11`).
- `Headers` is a case-insensitive `unordered_multimap` (`headers/headers.h:14`) -
  the only case-folded container in these six targets.
- `HTTPResponse` defaults to version 1.1, status 0 and keep-alive true
   (`response.h:26`, `:246`); `SetStatus` returns `bool`, rejecting
   out-of-range values with a `warning` flyer and keeping the old code
   (`:42-51`); the object holds TWO payload strings - `SetValue` (`:32`) and
   `SetBody` (`:179`) - and a persistence flag read by the generator through
   `KeepAlive()` (`:225-233`).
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
    parsing (`sink.cpp:72-79`, `server/httpservicefilter.cpp:96-127`, comment `:94-95`).
- The filter drains a whole buffer of requests: `WriteAcknowledge` feeds the
   source buffer into a `uint32_t` code buffer (`server/httpservicefilter.cpp:40-42`, `:96-127`),
   loops while `Parse()` or `DrainParse()` completes a request (`:50-68`),
   handles each `RequestNode` (`:70-74`), resets and re-arms the parser
   (`:76-78`), stops when the code context is empty (`:80-83`), and reports
   `itemCount = m_sinkBuffer.UnreadCount()` (`:89`) so the pipeline pushes the
   response size, not the request size it read.
- The filter carries the connection policy: `HTTPFilter::KeepAlive()` returns
   `m_keepAlive` (`server/httpservicefilter.h:35-38`, `:57`); `HandleRequest` decides it from the
   request version and `Connection` header (`server/httpservicefilter.cpp:137-146`), puts it on
   the response (`:149`), and the response generator emits `Connection`
   accordingly (`server/responsegenerator/state.h:315-324`).
- The request grammar parses bodies: `requestbody` frames a body by
   `Content-Length` or chunked `Transfer-Encoding`
   (`server/requestparser/bodytoken.h:15-45`, `server/requestparser/request_bodytoken.cpp#requestbody`),
   publishes a `RequestBodyNode`
   (`server/requestparser/nodes/bodynode.h:16-35`), and `request` pushes the
   body state (`server/requestparser/requesttoken.cpp:26`) and sets the parsed
   body on the request (`:180`).
- Index drift: the link line names seven libraries (`CMakeLists.txt:68-69`,
   ending `qor_parser qor_uri`) while `repo_map.md:113` and `deps.dot:134`
  both show five - `qor_parser` and `qor_uri` missing; `repo_map.md:27` and
  `:114` still call `qor_http` a duplicate target name; `add_module.md:42`
  documents a six-lib core.
- Consumers, counted: `examples/advanced/httpserver/CMakeLists.txt:15-18`
  links `qor_netserver qor_http qor_httphandlers qor_parser qor_generator qor_uri` and
  `main.cpp` registers handlers on each protocol between construction and
  server hand-off - the component's `StaticContentHandler` at `/` over
  `webroot/` and an example-local `RedirectHandler` - then runs two
  `NetworkServer`s, 5080 with plain `HTTPProtocol()`, 5443 with
  `HTTPProtocol(HttpScheme::Https)` and a `TlsConfig`, driven together by
  `DualServerWorkflow`; `examples/intermediate/server/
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
   (`test/.../http/CMakeLists.txt:5-10`) - link `qor_http qor_uri qor_filesystem` (`:16`);
  the old QORTest filter source line remains commented (`test/CMakeLists.txt:68`).
  `QORTestHTTPFilter` carries the registry cases (exact dispatch, 405+Allow,
  longest-prefix mount, fallback, 404, streamed body source) beside the
  null-registry ones; `test/CMakeLists.txt:145` adds
  `test/components/httphandlers/` with `QORTestStaticContent` linking
  `qor_httphandlers`.
- Bootstrap: 15 lines, `ThisModule` returns a static Module "Querysoft
  Open Runtime: HTTP Protocol Module" (`qor_http.cpp:11-14`).

## Failure modes

- A parse failure answers nothing: if the request grammar never completes,
   `WriteAcknowledge` breaks before `HandleRequest` and `itemCount` lands on
   `m_sinkBuffer.UnreadCount()` - zero (`server/httpservicefilter.cpp:59-68`, `:89`) - so the
   connection gets no response at all; the old `//TODO: return a Bad
   Request Response` comment is gone along with the path it annotated.
- The null-registry filter answers every connection from one template: with no
   handlers registered, a successful GET always produces the same "Hello,
   World!" body (`server/httpservicefilter.cpp:181-184`) - the hardcoded demo
   path, including the `/redirect` branch (`:164-178`), is only the fallback
   for protocols that register nothing; registered protocols answer through
   their handlers instead.
- The dead path rewrite (`server/httpservicefilter.cpp:157-160`) rewrites `/` to
  `/index.html` only on the null-registry path; the registry path dispatches
  on the request path as-is.

## See also

[[qor_echo]] [[qor_jip]] [[qor_parser]] [[qor_pipeline]] [[qor_uri]]
[[qor_httpclient]] [[qor_httphandlers]] [[qor_netserver]] [[qor_module]]
