---
Type: WikiPage
PageType: module
Title: "qor_httpclient"
Target: qor_httpclient
Status: current
LastVerified: 2026-11-29
Claims: 16
Summary: "The synchronous REST facade over NetworkClient + HTTPSource/HTTPSink, shaped after the .NET HttpClient: now configured (clients/CMakeLists.txt adds http), built SHARED from three TUs, with a parsed base URL, a client-side Error vocabulary, and a loopback integration test - the old ProtoHTTPClient/HTTPSocketClient ghost is gone from the tree."
Anchors:
  - { kind: in-tree, path: src/components/io/network/clients/http, symbol: qor_httpclient, verified: 2026-11-29 }
  - { kind: in-tree, path: src/components/io/network/clients/http/CMakeLists.txt, symbol: qor_httpclient, verified: 2026-11-29 }
  - { kind: in-tree, path: src/components/io/network/clients/CMakeLists.txt, symbol: add_subdirectory, verified: 2026-11-29 }
  - { kind: in-tree, path: src/components/io/network/clients/http/CMakeLists.txt, anchor: commit:0e75ca3be4581b043661ee4d42eb3d11cdd06f87, verified: 2026-11-28 }
  - { kind: in-tree, path: src/components/io/network/clients/http/httpclient.h, symbol: HTTPClient, verified: 2026-11-29 }
  - { kind: in-tree, path: src/components/io/network/clients/http/httpbaseurl.h, symbol: HTTPBaseUrl, verified: 2026-11-29 }
  - { kind: in-tree, path: src/components/io/network/clients/http/httpclientresult.h, symbol: Error, verified: 2026-11-29 }
  - { kind: in-tree, path: examples/experimental/testclient/CMakeLists.txt, symbol: qor_httpclient, verified: 2026-11-29 }
Sources:
  - hook-0e75ca3be4-qor_httpclient
Judges:
  - cmake --build cmakebuild --target qor_httpclient --parallel 8
---

# qor_httpclient

A synchronous REST facade over `NetworkClient` + `HTTPSource`/`HTTPSink`,
shaped after the .NET `HttpClient`. It is now configured:
`clients/CMakeLists.txt:2` adds `http`, so the build generates the target and
the judge `cmake --build cmakebuild --target qor_httpclient --parallel 8` names
a real artifact. The folder is 6 source files, 735 lines (3 `.cpp` 469, 3 `.h`
266) plus its `CMakeLists.txt`. `repo_map.md:101`, `deps.dot:122` and
`purposes.md:82` index it; `FEATURES.md` has no row.

- Configured and shared: `set(target qor_httpclient)` (`CMakeLists.txt:1`) and
  `add_library(${target} SHARED qor_httpclient.cpp httpclient.cpp httpbaseurl.cpp)`
  (`:3`) - three TUs, a dll like its siblings; `QOR_HTTPCLIENT` is the compile
  definition (`:8`) and the class marker on `HTTPClient`/`HTTPBaseUrl`.
- The link line is twelve libraries (`CMakeLists.txt:13`):
  `qor_http qor_netclient qor_module qor_host qor_current qor_sync qor_injection
  qor_pipeline qor_sockets qor_socketconnector qor_error qor_log`.
- Index drift: `repo_map.md:101` and `deps.dot:122` both list six libraries
  (`qor_http qor_module qor_host qor_thread qor_sync qor_injection`) - they
  still name `qor_thread` (the link line uses `qor_current`) and omit the six
  the facade actually pulls in (`qor_netclient qor_pipeline qor_sockets
  qor_socketconnector qor_error qor_log`).
- The public surface is one class: `HTTPClient` (`httpclient.h:21`) built from a
  base URL (`:25`), with `SetConnectTimeout`/`SetReadTimeout` (`:31-32`),
  `Send`/`Receive` (`:34-36`), and a verb surface `Get`/`Post`/`Put`/`Patch`/
  `Delete`/`Head`/`Options` whose convenience overloads are inline in the header
  (`:38-137`); the private core is `BuildRequest`/`TryConnect`/`DoVerb`
  (`:153-157`).
- The ctor wires the standard client (`httpclient.cpp:18-36`): parse the base,
  reject an invalid or `https` base (D68 - TLS deferred, the client stays
  unwired), then set `HTTPProtocol`, buffer capacities from the protocol, the
  source/sink buffers, and `m_client.Configure(host, port)`.
- One connection is held across calls (D64): `Send` connects only when not
  already connected (`:82-90`), and on a failed send disconnects, reconnects and
  retries once before reporting `SendFailed` (`:105-131`).
- Completion is the sink's framing, never socket EOS (D64): `Receive` re-arms the
  sink (`:138`) and pumps until `m_sink.IsComplete()` (`:152-175`); a read
  timeout bounds each blocking `recv` and puts a wall-clock deadline on the
  exchange, classifying a failed pump as `TimedOut` or `ConnectionClosed`
  (`:142-186`); a grammar rejection is `ParseFailed` and drops the connection
  (`:187-195`); a server `close` drops it (`:198-202`).
- A refused connect is reported, not thrown: the winqor socket layer escalates
  `WSAECONNREFUSED` into a continuable flyer, and `TryConnect` catches
  `qor::ErrorBase` and returns false (`:53-66`).
- The base URL is its own value type: `HTTPBaseUrl` (`httpbaseurl.h:16`) parses
  `scheme "://" host [":" port] ["/" path-prefix]` once per client
  (`httpbaseurl.cpp:17-86`) - lower-cases the scheme, defaults http=80/https=443,
  rejects a non-numeric or >65535 port and an empty authority - and `Resolve`
  merges a call's `path[?query]` against the prefix (`:129-168`).
- The failure vocabulary is client-side, distinct from HTTP status
  (`httpclientresult.h:16-27`): `None UnsupportedScheme InvalidBaseUrl
  ConnectionRefused ConnectionClosed TimedOut SendFailed ReceiveFailed
  ParseFailed`; a successful exchange always carries a response and `Error::None`
  even for 4xx/5xx, and `Result::IsOk` is `error == None` (`:29-38`).
- The namespace is `qor::io::network::clients` (`httpclient.h:18`) - the same
  `io::network` shape as `qor_netclient`'s `qor::io::network::components`, not
  the old `qor::components::network` ghost.
- Bootstrap: 15 lines, `ThisModule` returns a static Module "Querysoft Open
  Runtime: HTTP Client Module" (`qor_httpclient.cpp:11-14`).
- Tested, and configured: `test/CMakeLists.txt:145` adds the dir and
  `QORTestHTTPClient` builds four TUs - `test_httpclient.cpp`,
  `test_loopbacklistener.cpp`, `test_testserver.cpp`,
  `test_httpclient_integration.cpp` (`test/.../http/CMakeLists.txt:5`) - linking
  `qor_httpclient` first in `qor_libraries` (`:7`).
- Consumers: `examples/experimental/curlike/CMakeLists.txt:16` links
  `qor_http qor_httpclient qor_netclient` and its workflow holds an
  `HTTPClient m_client` (`workflow.h:46`); `examples/experimental/testclient/
  CMakeLists.txt:17,24` also links it, but `examples/experimental/CMakeLists.txt:10-13`
  adds only `flow`, `osspecific`, `resourced` and `curlike`, so `testclient` is
  not configured.

## Failure modes

- An `https` base is silently inert: the ctor returns unwired when the base is
  invalid or `IsHttps()` (`httpclient.cpp:20-24`), and every verb then answers
  `UnsupportedScheme`/`InvalidBaseUrl` from `DoVerb` (`:222-231`) - a client
  built from an `https` URL compiles and connects to nothing.
- A stale keep-alive socket costs one reconnect: `Send` retries exactly once
  after a disconnect (`:107-128`), so a server that closed the idle connection
  between calls still succeeds, but a second failure reports `SendFailed` with no
  further retry.

## See also

[[qor_http]] [[qor_netclient]] [[qor_socketconnector]] [[qor_pipeline]]
[[qor_sockets]] [[qor_module]] [[qor_host]] [[qor_sync]]
