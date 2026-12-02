---
Type: Plan
Title: "Build the qor_pipeserver component"
Parent: "../plan.md"
Level: 1
Cursor: 0
Items:
  - Title: Wire the io/pipes folder into the component CMake tree
    Status: Atomic
    Content:
  - Title: Create the server CMakeLists and module TU
    Status: Atomic
    Content:
  - Title: PipeServer create state with Enroll
    Status: Atomic
    Content:
  - Title: PipeServer accept loop and Stop
    Status: Atomic
    Content:
  - Title: PipeSession and PipeSessionPipeline without idle timeout
    Status: Atomic
    Content:
  - Title: purpose.md and docs for qor_pipeserver
    Status: Atomic
    Content:
  - Title: Build qor_pipeserver
    Status: Atomic
    Content:
---

## Goal

A new `qor_pipeserver` component: `PipeServer : Workflow` serving the existing pipeline protocols over Windows named pipes, with per-connection `PipeSession`/`PipeSessionPipeline` mirroring the socket server.

## Context

Parent goal: a `qor_pipeserver` component serving pipeline protocols over Windows named pipes on a repaired `io::Pipe` family with IOCP plumbing. Locked decisions (see root `## Decisions`): `PipeServer` ctor takes the full pipe name (user decision 2 Dec 2026) and builds the `\\.\pipe\`-prefixed `Index`; async-first; the instance is Enrolled in the create state before the seam `Connect` (the overlapped completion only resumes the await if the handle is already associated — `iocompletionport.cpp:39-49`); no idle timeout — connected pipes never really time out (user decision 2 Dec 2026); no TLS (local IPC, security deferred); Windows only. Siblings: Repair the winqor Pipe platform class; Add async connect to the IOCP layer; Complete the framework Pipe contract; Rebuild PipeConnector as a SocketConnector mirror; Test the pipe stack; Ship a pipe example app.

Facts (verified 2 Dec 2026): template `src/components/io/network/server/` — CMakeLists (15 lines, verbatim in research): `QOR_NETSERVER` compile definition, links `qor_module qor_host qor_thread qor_sync qor_injection qor_log qor_loghandler qor_logaggregator qor_error qor_sockets qor_socketconnector qor_workflow qor_role qor_application`; module TU `qor_netserver.cpp:10-14` `ThisModule()`. `netserver.cpp`: `bind->Enter` L43-74 resolves `ThePlatform()->GetSubsystem<Sockets>()` (L47), `AppBuilder().TheApplication()->GetRole()` → `GetFeature<thread::ThreadPool>()` (L50) + `GetFeature<async::Service>()->GetSession()` (L51); `accept->Enter` L95-148: `Accept(m_ioSession, addr, m_acceptCancel.token())` (L100), cancellation check L101-105, `m_threadPool->PostTask([socket, protocol]{ ServeClient(...); });` (L140-145) then returns — the Workflow re-enters the current state's `Enter` until `SetComplete`; `Stop()` L153-156 = `m_acceptCancel.request_cancellation()`; `ServeClient` L159-185 sets error/log handlers then `new_ref<NetworkSession>(socket, protocol)->Run()`. `netsession.h` (129, header-only): states `connected/running/disconnect`; `connected->Enter` L40 resolves session from Role, L43 `SetRecvTimeout(idleReadTimeoutSeconds, 0)` (socket-only — no pipe equivalent; dropped per Decisions), L44 builds `SessionPipeline`; `running->Enter` L48-85 `PumpSome`, `++m_requestsHandled`, `HasPendingOutput` drain, L80 keep-alive/`maxRequestsPerConnection = 100` (L111); `disconnect->Enter` L87-94. `sessionpipeline.h` (104, header-only): Push mode L29, wiring L32-41 (`SetPlug`, `SetSource/SetSink`, cross `SetSink/SetSource`), connector ctor L26 `(socket, ioSession)`, `Connect()` L44; overrides `KeepAlive` L54-57, `HasPendingOutput` L61-64, `PumpSome` L69-89. Module recipe: systemPatterns #6 (copy CMakeLists, `QOR_<MODULE>` definition, `qor_pp_module_interface`, `Library` singleton, `purpose.md`). Folder chain: `src/components/io/CMakeLists.txt` → `io/network/CMakeLists.txt:3` `add_subdirectory(server)`.

## Decisions

- Location: `src/components/io/pipes/server/` (new `io/pipes/` folder + `purpose.md`, `add_subdirectory(pipes)` in `src/components/io/CMakeLists.txt`).
- Ctor: `PipeServer(const string_t& pipeName, ref_of<pipeline::Protocol>::type protocol)` — the class builds the `\\.\pipe\`-prefixed `Index` from the name (user decision); `win::Pipe` uses the prefixed name as-is.
- Instance creation: `io::Pipe::Open(index, OpenFor::ReadWrite, WithFlags::NonBlock)` through the registry factory (buffers/instances at ctor defaults 65536/65536/`PIPE_UNLIMITED_INSTANCES` — the 3-param entry cannot pass them, the defaults carry it).
- Enroll in create: the create state calls `m_ioSession->Enroll(*m_pipe)` immediately after each instance is created and before the seam `Connect` on it — an unenrolled handle's overlapped completion never reaches the event processor.
- Accept loop replaces `Listen`: after each connected instance, immediately create the next instance (one instance per connection); `accept->Enter` returns after posting and the Workflow re-enters it, exactly like `netserver.cpp:95-148`; `Stop()` cancels the pending seam `Connect` via `CancellationSource` (the token-carrying seam makes this real, unlike the socket server's "no quit path").
- No idle timeout in `PipeSession`: drop `idleReadTimeoutSeconds`/`SetRecvTimeout` from the mirror — connected pipes never really time out (user decision 2 Dec 2026); note the thread-per-connection exposure in the docs.
- No TLS decorator; security is the pipe SDAC — deferred; note in `purpose.md`.

## Wire the io/pipes folder into the component CMake tree

Edit `src/components/io/CMakeLists.txt`: add `add_subdirectory(pipes)`; create `src/components/io/pipes/CMakeLists.txt` (mirrors `io/network/CMakeLists.txt`, `add_subdirectory(server)`) and `src/components/io/pipes/purpose.md`.

## Create the server CMakeLists and module TU

Create `src/components/io/pipes/server/CMakeLists.txt` (copy the netserver recipe with `QOR_PIPESERVER`, links `qor_module qor_host qor_thread qor_sync qor_injection qor_log qor_loghandler qor_logaggregator qor_error qor_filesystem qor_pipeconnector qor_workflow qor_role qor_application`) and `qor_pipeserver.cpp` module TU (`ThisModule()`).

## PipeServer create state with Enroll

Create `src/components/io/pipes/server/pipeserver.{h,cpp}`: `class qor_pp_module_interface(QOR_PIPESERVER) PipeServer : public Workflow` with states `create`/`accept`; `create->Enter` mirrors `netserver.cpp:43-74` Role/session/ThreadPool resolution (no `Sockets` subsystem), builds the `\\.\pipe\`-prefixed `Index` from the ctor name, creates the instance via `io::Pipe::Open(index, OpenFor::ReadWrite, WithFlags::NonBlock)`, and `Enroll`s it on `m_ioSession` per the Decisions; add the `// doc:` lines.

## PipeServer accept loop and Stop

In `pipeserver.{h,cpp}`: `accept->Enter` = `sync_wait(m_ioSession->Connect(m_pipe.Get(), m_acceptCancel.token()))` (seam from the IOCP sibling plan); on cancellation `SetComplete(EXIT_SUCCESS)`; on success `PostTask` a `ServeClient`-shaped lambda (error/log handlers + `new_ref<PipeSession>(m_pipe, protocol)->Run()`, mirror `netserver.cpp:159-185`) to the pool, run the create path for the next instance (Enroll included), and return so the Workflow re-enters `accept`; `Stop()` = `m_acceptCancel.request_cancellation()`; member `CancellationSource m_acceptCancel;`.

## PipeSession and PipeSessionPipeline without idle timeout

Create `pipesession.h` and `pipesessionpipeline.h` (header-only) copying `netsession.h`/`sessionpipeline.h` with `PipeConnector`/`PipeSource`/`PipeSink` in place of the socket types; drop `idleReadTimeoutSeconds` and the `SetRecvTimeout` call (no pipe equivalent — Decisions); keep `maxRequestsPerConnection = 100`, Push mode, and the same `PumpSome`/`HasPendingOutput` overrides; add the `// doc:` lines.

## purpose.md and docs for qor_pipeserver

Add `src/components/io/pipes/server/purpose.md` (states the no-TLS rationale: local IPC, SDAC security deferred; and the no-idle-timeout policy) and the mirror docs under `docs/src/components/io/pipes/server/` for all component sources (the `// doc:` lines ride the source items above).

## Build qor_pipeserver

Configure + build `qor_pipeserver` clean as the gate.
