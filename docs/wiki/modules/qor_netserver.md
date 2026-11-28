---
Type: WikiPage
PageType: module
Title: "qor_netserver"
Target: qor_netserver
Status: current
LastVerified: 2026-11-28
Claims: 17
Summary: "The group's only configured lib with a build judge: a three-state bind/listen/accept Workflow posts each accepted client to a ThreadPool running a three-state session pipeline with idle timeout, keep-alive policy, and a request limit - optionally wrapping every accepted socket in a SecureSocket and handshaking before the session sees it - behind a link line of 14 libraries the graph shows as 2, and behind two NDEBUG guards that hold since c9efd9c434, making their bookkeeping Debug-only."
Sources:
  - hook-c9efd9c434-qor_netserver
  - hook-f189974cf6-qor_netserver
  - hook-65e93f9749-qor_netserver
  - hook-faeb7dc6e7-qor_netserver
  - hook-e1822f0917-qor_netserver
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
Judges:
  - cmake --build cmakebuild --target qor_netserver --parallel 8
---

# qor_netserver

The configured sibling of the clients ghosts: the judge command is
`cmake --build cmakebuild --target qor_netserver --parallel 8`, and the folder
is 6 files, 454 physical lines.
`FEATURES.md:67` carries it "Stable - Network Server Module, Plug in a
protocol to use it." and `docs/agent/purposes.md:84` makes the group's longest
claim: "production-ready: Thread Pool + Async IO + Workflows,
protocol-agnostic, per-connection logging; serves Echo Protocol on a port".

- The server itself is a workflow: `NetworkServer : public Workflow`
  (`netserver.h:23`) with exactly three states - `bind`, `listen`, `accept`
  (`:41-43`) - created in the constructor (`netserver.cpp:35-37`) with
  `SetInitialState(bind)` (`:147`); each state's `Enter` lambda does one
  socket step and moves on (`:43-145`).
- The subsystems are fetched at bind time, not held at construction: the
   platform `Sockets` subsystem (`netserver.cpp:47`), then the
   `thread::ThreadPool` and `async::Service` session from the Application
   role's features (`:49-51`); the listening socket is created with the
   protocol's own address family, framing and type (`:54-57`) - that is what
  "plug in a protocol" means concretely.
- Every accepted client is handed to the pool: `accept` calls
  `Accept` once (`netserver.cpp:101`), then `m_threadPool->PostTask` wraps
   `ServeClient(ClientSocket, protocol)` (`:136-141`) - the
  purposes row's "Thread Pool" is real.
- TLS is an optional constructor argument, not a separate server: the
  `TlsConfig` overload (`netserver.h:29-32`) stores an `optional<TlsConfig>`
  (`:55`), and when it is set `accept` wraps each accepted socket in a
  `SecureSocket(ClientSocket, *m_tlsConfig, Role::Server)` and runs
  `Handshake()` before the session sees it (`netserver.cpp:110-131`) - the
  comment says the session pipeline drives the socket synchronously, so the
  handshake must use the sync socket-BIO path (`:110-113`); a failed
  handshake shuts the client `ShutdownReadWrite` and skips the session
  (`:120-125`), and success logs the negotiated ALPN (`:128`).
- Per-connection logging is real too: `ServeClient` builds a fresh
  `DefaultErrorHandler` + `DefaultLogHandler(Debug)` per session and
  forwards its signal to the `LogAggregatorService` receiver over a
   `QueuedConnection` (`netserver.cpp:162-172`); the aggregator lookup is
   null-checked (`:168`).
- "Serves Echo Protocol" is the configured example: `examples/intermediate/
  server/main.cpp:37` runs `NetworkServer(12345, EchoProtocol)` - but the
  example's link line (`CMakeLists.txt:13-16`) no longer names `qor_echo`,
  it names `qor_http qor_parser qor_uri` instead; both configured consumers
  exist (`examples/CMakeLists.txt:2-3`, and `examples/advanced/httpserver/
  CMakeLists.txt:20` links `qor_http qor_parser`).
- The index gap is the repo's widest in this group: the link line names 14
  libraries (`CMakeLists.txt:13-15` adds `qor_thread qor_sync qor_injection
  qor_log qor_loghandler qor_logaggregator qor_error qor_sockets
  qor_socketconnector qor_workflow qor_role qor_application`) while
  `deps.dot:124` and `repo_map.md:103` list only `qor_module qor_host` -
  12 edges invisible to the graph.
- The two guards read `#ifndef NDEBUG` (`netserver.cpp:153,164`, `commit:c9efd9c434`), so they
   hold in Debug - the judged configuration included - and release builds carry neither the
   per-session thread rename to "Client {fd}" (`:155`) nor
   `defaultLogHandler.WriteToStandardOutput()` (`:165`); the comment over `ServeClient` reads
   "protocol references transfered" (`:150`, `commit:faeb7dc6e7`).
- The per-client session is header-only: `NetworkSession : public Workflow`
   with `connected`/`running`/`disconnect` states (`netsession.h:24,29-31`),
   all wiring in the constructor's lambdas - `connected` grabs its own async
   session, sets the socket receive timeout to `idleReadTimeoutSeconds`, and
   creates a `SessionPipeline` (`:40-44`); `running` pumps one exchange with
   `PumpSome`, disconnects on zero progress or failure, otherwise counts the
   handled request and disconnects when `!m_pipeline->KeepAlive()` or
   `m_requestsHandled >= maxRequestsPerConnection` (`:48-69`); `disconnect`
   shuts the socket `ShutdownReadWrite` and completes (`:71-78`). The policy
   constants are 100 requests and 30 idle seconds (`:95-96`), and the class is
    instantiated and run in the pool task (`netserver.cpp:176`), its result
    marked maybe_unused.
- Every session exits as success: `disconnect->Enter` calls
  `SetComplete(EXIT_SUCCESS)` unconditionally (`netsession.h:64`) - a
  connection that failed mid-pump completes the session workflow with 0.
- `SessionPipeline` (`sessionpipeline.h:18`) is a push-mode pipeline
   (`:29`) whose one protocol filter object serves as both write buffer
   (source side, `:33`) and read buffer (sink side, `:37`), source and sink
   cross-wired (`:40-41`), over a member `SocketConnector` whose `Connect()`
   carries the honest comment "In practice this is noop as we are passed an
   already connected socket" (`:43-44`); `KeepAlive()` forwards the protocol
   filter's persistence decision to the session (`:52-57`).
- The pool-thread identity dance is debug bookkeeping: `ServeClient` renames
  the worker to the client fd, and `NetworkSession`'s destructor renames it
  back to "pool" before it is returned (`netsession.h:75`) - thread naming
  standing in for session tracking.
- The compiler already flags the address plumbing: the judge's run prints
   four warnings, C4244 assigning `eAddressFamily` to `sa_family` (unsigned
   short) at `netserver.cpp:61`, C4244 narrowing `m_port` (unsigned) through
   `SetPort` (unsigned short) at `:62`, and two C4996 `strerror`
   deprecations (`:66,84`).
- `accept` has no re-arm and no quit path in one pass: after posting the
  task the handler returns without `SetState` or `SetComplete`
   (`netserver.cpp:95-145`), and the code's own TODOs say why it is unfinished
   - "Accept needs to be interruptable" (`:100`), "Quit if Accept was
   cancelled" (`:144`) - with the listen backlog hardcoded to 2 (`:80`).
- All six files carry the 2-line SPDX BSL-1.0 header ("2008 - Present"), and four of them
   carry the `// doc:` marker line that points the source at its page - `netserver.cpp`,
   `netserver.h`, `netsession.h`, `sessionpipeline.h` (`:3` in each) - unlike the clients folders next door;
   the 15-line bootstrap names "Querysoft
   Open Runtime: Network Server Module" (`qor_netserver.cpp:12`).
- Folder: 6 files, 454 physical lines - declared TUs 194 (bootstrap 15 +
   `netserver.cpp` 179), header-only classes 245 (`netserver.h` 60,
   `netsession.h` 113, `sessionpipeline.h` 72), the latter two included by
   `netserver.cpp` and named by no other TU.

## Failure modes

- Port and family are narrowed at the one place that matters: the enum-to-
   `sa_family` and unsigned-to-unsigned-short conversions the judge prints
   (`netserver.cpp:61-62`) mean a port above 65535 binds silently wrong, and
   neither `Bind` nor `Listen` failure can be seen by a caller - the
   workflow just `SetComplete(EXIT_FAILURE)`s (`:67,86`).

## See also

[[qor_netclient]] [[qor_httpclient]] [[qor_socketclient]] [[qor_module]]
[[qor_host]] [[qor_workflow]] [[qor_role]] [[qor_application]]
[[qor_thread]] [[qor_sync]] [[qor_sockets]] [[qor_asyncioservice]]
[[qor_pipeline]] [[qor_log]] [[qor_error]]

Not yet paged: `qor_loghandler` and `qor_logaggregator` (group 6),
`qor_socketconnector` (this group's leaf 5 - the `SessionPipeline` member).
