---
Type: WikiPage
PageType: module
Title: "qor_netserver"
Target: qor_netserver
Status: current
LastVerified: 2026-11-30
Claims: 19
Summary: "The group's only configured lib with a build judge: a three-state bind/listen/accept Workflow posts each accepted client to a ThreadPool running a three-state session pipeline with idle timeout, keep-alive policy, request limit, and pending-output drain - optionally wrapping every accepted socket in a SecureSocket and handshaking before the session sees it - behind a link line of 14 libraries the graph shows as 2, and behind two NDEBUG guards that hold since c9efd9c434, making their bookkeeping Debug-only."
Sources:
  - hook-c9efd9c434-qor_netserver
  - hook-f189974cf6-qor_netserver
  - hook-65e93f9749-qor_netserver
  - hook-faeb7dc6e7-qor_netserver
  - hook-e1822f0917-qor_netserver
  - hook-35e2dfe157-qor_netserver
  - hook-eb1d9fe833-qor_netserver
Anchors:
  - { kind: in-tree, path: src/components/io/network/server, symbol: qor_netserver, verified: 2026-11-18 }
  - { kind: in-tree, path: src/components/io/network/server/CMakeLists.txt, symbol: qor_netserver, verified: 2026-11-28 }
  - { kind: in-tree, path: src/components/io/network/server/CMakeLists.txt, anchor: commit:c9efd9c434fafe19034ed0741d1670865adc0791, verified: 2026-11-19 }
  - { kind: in-tree, path: src/components/io/network/server/CMakeLists.txt, anchor: commit:f189974cf6ccb4a829466cff7c1f9791ffa99591, verified: 2026-11-27 }
  - { kind: in-tree, path: src/components/io/network/server/netserver.h, symbol: NetworkServer, verified: 2026-11-18 }
  - { kind: in-tree, path: src/components/io/network/server/netsession.h, symbol: NetworkSession, verified: 2026-11-28 }
  - { kind: in-tree, path: src/components/io/network/server/sessionpipeline.h, symbol: SessionPipeline, verified: 2026-11-28 }
  - { kind: in-tree, path: src/components/io/network/server/sessionpipeline.h, symbol: KeepAlive, verified: 2026-11-28 }
  - { kind: in-tree, path: examples/intermediate/server/CMakeLists.txt, symbol: qor_netserver, verified: 2026-11-18 }
  - { kind: in-tree, path: src/components/io/network/server/CMakeLists.txt, anchor: commit:65e93f974915d54547becd3c9eb539a71f9a9b64, verified: 2026-11-28 }
  - { kind: in-tree, path: src/components/io/network/server/CMakeLists.txt, anchor: commit:faeb7dc6e72de0d098505cdc838d7783f040e8e8, verified: 2026-11-28 }
  - { kind: in-tree, path: src/components/io/network/server/CMakeLists.txt, anchor: commit:e1822f09171874b9215f62ff06ef933be6958fe9, verified: 2026-11-28 }
  - { kind: in-tree, path: src/components/io/network/server/CMakeLists.txt, anchor: commit:35e2dfe157ca7cd53ca42789b334254d4b5bdaeb, verified: 2026-11-29 }
  - { kind: in-tree, path: src/components/io/network/server/CMakeLists.txt, anchor: commit:eb1d9fe833ddd44ca1362cfe5b17254077903f2f, verified: 2026-11-30 }
  - { kind: in-tree, path: src/components/io/network/server/sessionpipeline.h, symbol: SessionPipeline::HasPendingOutput, verified: 2026-11-30 }
Judges:
  - cmake --build cmakebuild --target qor_netserver --parallel 8
---

# qor_netserver

The configured sibling of the clients ghosts: the judge command is
`cmake --build cmakebuild --target qor_netserver --parallel 8`, and the folder
is 6 files, 514 physical lines.
`FEATURES.md:67` carries it "Stable - Network Server Module, Plug in a
protocol to use it." and `docs/agent/purposes.md:84` makes the group's longest
claim: "production-ready: Thread Pool + Async IO + Workflows,
protocol-agnostic, per-connection logging; serves Echo Protocol on a port".

- The server itself is a workflow: `NetworkServer : public Workflow`
  (`netserver.h:24`) with exactly three states - `bind`, `listen`, `accept`
  (`:43-45`) - created in the constructor (`netserver.cpp:35-37`) with
  `SetInitialState(bind)` (`:150`); each state's `Enter` lambda does one
  socket step and moves on (`:43-148`).
- The subsystems are fetched at bind time, not held at construction: the
   platform `Sockets` subsystem (`netserver.cpp:47`), then the
   `thread::ThreadPool` and `async::Service` session from the Application
   role's features (`:49-51`); the listening socket is created with the
   protocol's own address family, framing and type (`:54-57`) - that is what
  "plug in a protocol" means concretely.
- Every accepted client is handed to the pool: `accept` calls
  `Accept` once (`netserver.cpp:100`), then `m_threadPool->PostTask` wraps
   `ServeClient(ClientSocket, protocol)` (`:140-145`) - the
  purposes row's "Thread Pool" is real.
- TLS is an optional constructor argument, not a separate server: the
  `TlsConfig` overload (`netserver.h:30-33`) stores an `optional<TlsConfig>`
  (`:57`), and when it is set `accept` wraps each accepted socket in a
  `SecureSocket(ClientSocket, *m_tlsConfig, Role::Server)` and runs
  `Handshake()` before the session sees it (`netserver.cpp:114-135`) - the
  comment says the session pipeline drives the socket synchronously, so the
  handshake must use the sync socket-BIO path (`:114-117`); a failed
  handshake shuts the client `ShutdownReadWrite` and skips the session
  (`:124-129`), and success logs the negotiated ALPN (`:132`).
- Per-connection logging is real too: `ServeClient` builds a fresh
  `DefaultErrorHandler` + `DefaultLogHandler(Debug)` per session and
  forwards its signal to the `LogAggregatorService` receiver over a
   `QueuedConnection` (`netserver.cpp:170-181`); the aggregator lookup is
   null-checked (`:176`).
- "Serves Echo Protocol" is the configured example: `examples/intermediate/
  server/main.cpp:37` runs `new_ref<NetworkServer>(12345, new_ref<EchoProtocol>())` - but the
  example's link line (`CMakeLists.txt:13-16`) no longer names `qor_echo`,
  it names `qor_netserver qor_http qor_parser qor_uri` instead; both configured consumers
  exist (`examples/CMakeLists.txt:2-3`, and `examples/advanced/httpserver/
  CMakeLists.txt:18` links `qor_netserver qor_http qor_httphandlers qor_parser qor_generator qor_uri`).
- The index gap is the repo's widest in this group: the link line names 14
  libraries (`CMakeLists.txt:13-15` adds `qor_thread qor_sync qor_injection
  qor_log qor_loghandler qor_logaggregator qor_error qor_sockets
  qor_socketconnector qor_workflow qor_role qor_application`) while
  `deps.dot:124` and `repo_map.md:103` list only `qor_module qor_host` -
  12 edges invisible to the graph.
- The two guards read `#ifndef NDEBUG` (`netserver.cpp:161,172`, `commit:c9efd9c434`), so they
   hold in Debug - the judged configuration included - and release builds carry neither the
   per-session thread rename to "Client {fd}" (`:163`) nor
   `defaultLogHandler.WriteToStandardOutput()` (`:173`); the comment over `ServeClient` reads
   "protocol references transfered" (`:158`, `commit:faeb7dc6e7`).
- The per-client session is header-only: `NetworkSession : public Workflow`
   with `connected`/`running`/`disconnect` states (`netsession.h:24,29-31`),
   all wiring in the constructor's lambdas - `connected` grabs its own async
   session, sets the socket receive timeout to `idleReadTimeoutSeconds`, and
   creates a `SessionPipeline` (`:40-45`); `running` pumps one exchange with
   `PumpSome`, disconnects on zero progress or failure, otherwise counts the
   handled request, drains a streaming response while `HasPendingOutput()`
   reports more (`:64-72`), and disconnects on drain failure or when
   `!m_pipeline->KeepAlive()` or `m_requestsHandled >= maxRequestsPerConnection`
   (`:73-83`); `disconnect` shuts the socket `ShutdownReadWrite` and completes
   (`:87-94`). The policy constants are 100 requests and 30 idle seconds
   (`:111-112`), and the class is instantiated and run in the pool task
   (`netserver.cpp:184`), its result marked maybe_unused.
- Every session exits as success: `disconnect->Enter` calls
  `SetComplete(EXIT_SUCCESS)` unconditionally (`netsession.h:92`) - a
  connection that failed mid-pump completes the session workflow with 0.
- `SessionPipeline` (`sessionpipeline.h:18`) is a push-mode pipeline
   (`:29`) whose one protocol filter object serves as both write buffer
   (source side, `:33`) and read buffer (sink side, `:37`), source and sink
   cross-wired (`:40-41`), over a member `SocketConnector` whose `Connect()`
   carries the honest comment "In practice this is noop as we are passed an
   already connected socket" (`:43-44`); `KeepAlive()` forwards the protocol
   filter's persistence decision to the session (`:52-57`); `HasPendingOutput()`
   reports whether the filter still has response bytes to produce or read
   (`:59-64`), and `PumpSome()` drains that output through the socket sink
   before falling back to the base pipeline pump (`:66-89`).
- The pool-thread identity dance is debug bookkeeping: `ServeClient` renames
  the worker to the client fd, and `NetworkSession`'s destructor renames it
   back to "pool" before it is returned (`netsession.h:103`) - thread naming
  standing in for session tracking.
- The address plumbing is cast, not flagged: the two C4244s the judge used
   to print - `eAddressFamily` assigned to `sa_family` (unsigned short) and
   `m_port` (unsigned) through `SetPort` - are gone, `commit:35e2dfe157`
   made both conversions explicit `static_cast<unsigned short>`
   (`netserver.cpp:61-62`); two C4996 `strerror` deprecations remain
   (`:66,84`).
- `accept` has no re-arm in one pass: after posting the task the handler
  returns without `SetState` or `SetComplete`
   (`netserver.cpp:95-148`), so one workflow pass serves one client - with
   the listen backlog hardcoded to 2 (`:80`).
- The accept loop is cancellable since `commit:35e2dfe157`: `NetworkServer`
   holds a `CancellationSource m_acceptCancel` (`netserver.h:59`), `Stop()`
   requests cancellation (`netserver.cpp:153-156`), and the `accept` handler
   passes `m_acceptCancel.token()` into `Accept` (`:100`) and completes the
   workflow `EXIT_SUCCESS` when cancellation was requested (`:101-105`) -
   the two TODOs that marked the gap ("Accept needs to be interruptable",
   "Quit if Accept was cancelled") are gone.
- All six files carry the 2-line SPDX BSL-1.0 header ("2008 - Present"), and four of them
   carry the `// doc:` marker line that points the source at its page - `netserver.cpp`,
   `netserver.h`, `netsession.h`, `sessionpipeline.h` (`:3` in each) - unlike the clients folders next door;
   the 15-line bootstrap names "Querysoft
   Open Runtime: Network Server Module" (`qor_netserver.cpp:12`).
- Folder: 6 files, 514 physical lines - declared TUs 202 (bootstrap 15 +
    `netserver.cpp` 187), header-only classes 297 (`netserver.h` 64,
    `netsession.h` 129, `sessionpipeline.h` 104), the latter two included by
    `netserver.cpp` and named by no other TU.

## Failure modes

- Port and family are narrowed at the one place that matters: the enum-to-
   `sa_family` and unsigned-to-unsigned-short conversions are now explicit
   `static_cast<unsigned short>` (`netserver.cpp:61-62`, `commit:35e2dfe157`)
   so the judge no longer prints C4244s, but a port above 65535 still binds
   silently wrong, and neither `Bind` nor `Listen` failure can be seen by a
   caller - the workflow just `SetComplete(EXIT_FAILURE)`s (`:67,86`).

## See also

[[qor_netclient]] [[qor_httpclient]] [[qor_httphandlers]] [[qor_socketclient]] [[qor_module]]
[[qor_host]] [[qor_workflow]] [[qor_role]] [[qor_application]]
[[qor_thread]] [[qor_sync]] [[qor_sockets]] [[qor_asyncioservice]]
[[qor_pipeline]] [[qor_log]] [[qor_error]]

Not yet paged: `qor_loghandler` and `qor_logaggregator` (group 6),
`qor_socketconnector` (this group's leaf 5 - the `SessionPipeline` member).
