---
Type: Plan
Title: "Net server over named pipes"
Parent: ""
Level: 0
Cursor: 0
Items:
  - Title: Repair the winqor Pipe platform class
    Status: Refined
    Content: ./RepairWinqorPipePlatform/plan.md
  - Title: Add async connect to the IOCP layer
    Status: Refined
    Content: ./AddAsyncConnectToIOCP/plan.md
  - Title: Complete the framework Pipe contract
    Status: Refined
    Content: ./CompleteFrameworkPipe/plan.md
  - Title: Rebuild PipeConnector as a SocketConnector mirror
    Status: Refined
    Content: ./RebuildPipeConnector/plan.md
  - Title: Build the qor_pipeserver component
    Status: Refined
    Content: ./BuildQorPipeserver/plan.md
  - Title: Test the pipe stack
    Status: Refined
    Content: ./TestThePipeStack/plan.md
  - Title: Ship a pipe example app
    Status: Refined
    Content: ./ShipAPipeExampleApp/plan.md
---

## Goal

A `qor_pipeserver` component that serves the existing pipeline protocols over Windows named pipes, built on a repaired `io::Pipe` family, with the same async (IOCP) plumbing the socket stack uses, tested and demonstrated like `qor_netserver`.

## Resume

Cursor 0: nothing executed. Root is terminal (all items `Refined`); execution descends into the children in document order, starting with **Repair the winqor Pipe platform class**.

## Context

Root plan; no parent. Premise (user, 2 Dec 2026): the socket stack (`qor_sockets` → `qor_socketconnector` → `qor_netserver`/`qor_netclient`) is working and tested; pipe support exists but is immature, untested, and has no example. Windows only — no WSL budget, so all Linux/AF_UNIX work is `Deferred`.

The socket template (verified 2 Dec 2026):

- `NetworkServer` (`src/components/io/network/server/netserver.{h,cpp}`) is a `Workflow` with `bind`/`listen`/`accept` states; it resolves `Sockets` subsystem, `ThreadPool` and `async::Service` session from the application Role, accepts with a `CancellationToken`, and per connection posts `ServeClient` → `NetworkSession` (`netsession.h`, a `connected`/`running`/`disconnect` Workflow) → `SessionPipeline` (`sessionpipeline.h`: Push mode, `SocketConnector` in session mode + `SocketSource`/`SocketSink` + the protocol's `InlineFilter`).
- `SocketConnector` (`src/components/io/pipeline/connectors/socketconnector/socketconnector.h`) is a `pipeline::Plug` + `ISocket` forwarder; with an `async::Context::Session` attached, its `Receive`/`Send` are `sync_wait(socket->Receive(*session, ...))` — even the "sync" pipeline path rides the io context.
- The async seam (`src/framework/io/async/interface.h:26-34`, `initiator.h:32-39`) is `io::Descriptor`-based for `Bind/Listen/Read/Write/Send/Recv/Shutdown/Enroll`, but `Accept` takes `io::network::Socket*` — socket-specific.
- Windows IOCP (`src/platform/os/windows/io/async/`): `IOCPInitiator::Read/Write` (iocpinitiator.h:50-64) await `ReadOperation`/`WriteOperation`, which call `ReadFile`/`WriteFile` on `Descriptor::m_handle` with `OVERLAPPED` (`operations/readoperationimpl.cpp:17-22`) — handle-generic. `IOCompletionPort::Enroll` (`sync/iocompletionport.cpp:39-49`) calls `CreateIoCompletionPort` on any handle. `Sockets::CreateSocket` (`src/platform/os/windows/io/network/sockets.cpp:70-80`) shows the enroll-at-creation pattern.

The pipe state (verified 2 Dec 2026):

- `qor::io::Pipe` (`src/framework/io/filesystem/pipe/pipe.{h,cpp}`, compiled into `qor_filesystem`): `Descriptor`-derived, factory + `PipeGUID` declared, but all four I/O ops are `serious("Empty base implementation")` stubs and **no platform registers a derived Pipe**, so `Pipe::Open`/`new_ref<Pipe>` cannot resolve. `ipipe.h` is the `ImplementsPipe()` linker-probe header (for `qor_pp_module_requires(Pipe)`, `configuration.h:35`) plus an empty namespace block.
- `qor::io::win::Pipe` (`src/platform/os/windows/io/filesystem/pipe.{h,cpp}`): calls `CreateNamedPipe` (server instance only) + 13 query/control APIs via `winqor_api_kernel` `kpipe.cpp`. Bugs: builds `"\\\\.\\pipe\\" + name` then passes raw `name.data()` to `CreateNamedPipe`; `m_name` never set; `GetPipeMode` ignores `withFlags` so `Flags::Overlapped` is never applied; **no `ConnectNamedPipe` call, no client-side `CreateFile` open, no listen/accept flow**; `Read`/`Write` are synchronous `ReadFile`/`WriteFile` with `lpOverlapped = nullptr`; not registered in `winqor_filesystem.cpp:48-49`.
- api_layer is **complete** for this work: all 16 kernel32 named-pipe wrappers exist (`src/platform/os/windows/api_layer/kernel/kpipe.cpp`), incl. `ConnectNamedPipe`, `CreateNamedPipeW`, `WaitNamedPipeW`; `CreateFileW` in `kfile.cpp:44-64`; `CancelIoEx` declared `kernel32.h:298-299`.
- `qor_pipeconnector` (`src/components/io/pipeline/connectors/pipeconnector/`): correct Plug/Source/Sink shape but inert — `ConnectToName` discards its argument and returns false; `Configure` declared but never defined (link error if called); `m_pipe` and `m_Session` never assigned; `Pipe()` carries a stale `QOR_FILECONNECTOR` export macro; linked by nothing. Corroborated by `docs/wiki/modules/qor_pipeconnector.md` (verified 2026-11-18).
- Tests/examples: **zero** pipe coverage anywhere. Socket-server test harnesses to mirror: `test/components/protocols/jip/test_jipintegration.cpp` (+ `main.cpp:29,67` Role wiring) and `test/components/io/network/clients/http/test_testserver.{h,cpp}`.
- `src/components/purpose.md:23` is a standing request: "Write me a qor_pipeconnector that does Windows Named Pipes and Unix Sockets."

## Decisions

Plan-local (user declined D-entries, 2 Dec 2026); locked for this plan:

- **Named pipes, not AF_UNIX.** The pipe server is built on Windows named pipes through the `io::Pipe` family. The AF_UNIX-through-`Socket` shortcut (platform `Socket` already maps `AF_Unix`, `src/platform/os/windows/io/network/socket.cpp:252-253`; only `SocketConnector::ConnectToAddress` AF_Unix is a TODO at `socketconnector.cpp:132-135`) is recorded as a `Deferred` alternative — it reuses the tested stack but is still sockets, contradicts the user's framing, and lacks the instance/security semantics named pipes give a local server.
- **Async-first.** The pipe stack must flow through `async::Interface`/`IOCPInitiator` exactly like the socket stack (session-mode connector, `sync_wait` on pool threads), not a parallel synchronous path.
- **Extend the framework async seam rather than bypass it.** Add a `Descriptor`-based connect virtual to `async::Interface`/`Initiator` (item 2) instead of letting `winqor_filesystem` link `winqor_asyncioservice` and use IOCP operations directly.
- **Windows only.** `linqor_filesystem`'s half-stub `lin::Pipe` and the AF_UNIX connector TODO are `Deferred`.
- **Seam shape (user, 2 Dec 2026):** `Connect(io::Descriptor*, CancellationToken&&)` through `Interface`/`Context`/`Context::Session`/`Initiator`/`IOCPInitiator`; socket `Accept` untouched; the token makes `PipeServer::Stop()` real.
- **PipeServer naming (user, 2 Dec 2026):** ctor takes the full pipe name (`PipeServer(const string_t& pipeName, protocol)`), mirroring `NetworkServer(port, protocol)`; the class builds the `\\\\.\\pipe\\`-prefixed `Index`; `win::Pipe` uses the name as-is (no prepending).
- **Connector client half in scope (user, 2 Dec 2026):** `ConnectToName` via `CreateFileW` + `WaitNamedPipeW` retry completes the `purpose.md:23` request for the Windows half.
- **Test placement (user, 2 Dec 2026):** one new Windows-only `QORTestPipes` app under `test/components/io/pipes/`; `if(WIN32)`-guarded `add_subdirectory` — the repo's first target-level platform guard.
- **Buffer policy (user, 2 Dec 2026):** in/out buffer sizes and maxInstances are `win::Pipe` ctor params defaulting to 65536/65536/`PIPE_UNLIMITED_INSTANCES`; the 3-param factory entry cannot pass them, the defaults carry the factory path.
- **Factory shape (user, 2 Dec 2026):** one registered shape — `TypeRegEntryWithParams<win::Pipe, io::Pipe, const string_t&, int&, int&>` (the type registry keys one factory per base GUID, `typeregentry.h:57`); framework `Pipe::Open(const Index&, int openFor, int withFlags)` replaces the uncallable 1-arg `Open(Index)`; the `Index` carries the full `\\\\.\\pipe\\<name>` path — if `Path`/`Index` mangles or rejects that root, add the validation carve-out in the Windows filesystem layer.
- **Role discriminator (user, 2 Dec 2026):** a `Client` bit in `withFlags` (framework constant `io::Pipe::cClientOpen`, mirrored by `win::Pipe::Flags::Client`): present = client open (`CreateFileW` + `WaitNamedPipeW` retry), absent = server create (`CreateNamedPipeW`). `WithFlags::NonBlock` is the portable carrier for `FILE_FLAG_OVERLAPPED`. openFor/withFlags mapping table lives in the Repair plan's Decisions.
- **Enroll in create (2 Dec 2026 review):** the server Enrolls each instance in the create state, before the seam `Connect` — an unenrolled handle's overlapped completion never reaches the event processor (`iocompletionport.cpp:39-49`).
- **No idle timeout (user, 2 Dec 2026):** connected pipes never really time out; `PipeSession` drops `idleReadTimeoutSeconds`/`SetRecvTimeout` (no pipe equivalent exists).
- **Client retry (user, 2 Dec 2026):** `WaitNamedPipeW` retry hardcoded at 3 attempts × 500 ms; value injection Deferred.
- **Example gate (user, 2 Dec 2026):** background server + client snippet + kill; a jip server-side shutdown command for clean termination is a later change.

## Repair the winqor Pipe platform class

Refined: `./RepairWinqorPipePlatform/plan.md`. Make `src/platform/os/windows/io/filesystem/pipe.{h,cpp}` a real named-pipe wrapper: one ctor shape with the `Client` bit selecting server `CreateNamedPipeW` vs client `CreateFileW` + `WaitNamedPipeW` retry (3 × 500 ms); name used as-is (fully prefixed by the caller); the openFor/withFlags mapping table; `m_name` set; EOF-map `ERROR_BROKEN_PIPE`/`ERROR_NO_DATA` to 0; `Connect()`; register a `TypeRegEntryWithParams<const string_t&, int&, int&>` in `winqor_filesystem.cpp`; ctor buffer/instance params; docs and folder conventions.

## Add async connect to the IOCP layer

Refined: `./AddAsyncConnectToIOCP/plan.md`. New awaitable `PipeConnectOperation` (`operations/pipeconnectop.h` + `pipeconnectimpl.cpp`, modeled on `acceptop.h`) treating `TRUE`/`ERROR_IO_PENDING`/`ERROR_PIPE_CONNECTED` as success, cancelled via `CancelIoEx`; `Connect(Descriptor*, CancellationToken&&)` threaded through `async::Interface`, `Context`/`Context::Session`, `Initiator` (fatal idiom), `IOCPInitiator`. No new read/write ops; `IOCompletionPort::Enroll` reused as-is.

## Complete the framework Pipe contract

Refined: `./CompleteFrameworkPipe/plan.md`. Add portable `Connect()`/`Disconnect()` virtuals with `serious()` bases and the `cClientOpen` constant to `src/framework/io/filesystem/pipe/pipe.{h,cpp}`; replace the 1-arg `Open(Index)` with `Open(Index, openFor, withFlags)` (converts `Index::ToString()` to `string_t`); settle `ipipe.h` as the `ImplementsPipe()` linker-probe header (delete the empty namespace block); `// doc:` lines + mirror docs under `docs/src/framework/io/filesystem/pipe/`.

## Rebuild PipeConnector as a SocketConnector mirror

Refined: `./RebuildPipeConnector/plan.md`. Rework `src/components/io/pipeline/connectors/pipeconnector/` against `socketconnector.h`: session-mode ctor; `Connect()` = server seam connect or client open + `Enroll`; `ConnectToName` opens through `io::Pipe::Open` with `cClientOpen` (+ `WithFlags::NonBlock` when a session is attached); `Read`/`Send` branch on `m_Session` with `sync_wait`; `PipeSource::ReadBytesAsync`; fix the `QOR_FILECONNECTOR` macro fossil; delete `Configure`; add `m_connected`; assign `m_pipe`/`m_Session`; CMake link list `qor_asyncioservice qor_thread qor_error` in place of `qor_sockets`.

## Build the qor_pipeserver component

Refined: `./BuildQorPipeserver/plan.md`. New component at `src/components/io/pipes/server/` (module recipe per `memory-bank/systemPatterns.md` #6): `PipeServer : Workflow` with `create`/`accept` states — "bind" = `io::Pipe::Open` of a `\\\\.\\pipe\\`-prefixed `Index` instance (name from ctor) + `Enroll` in the create state, "accept" = async seam `Connect` with a `CancellationToken`, then `PostTask` the session and immediately create the next instance (one instance per connection replaces `Listen`); per connection `ThreadPool->PostTask` → `PipeSession`/`PipeSessionPipeline` copying `netsession.h`/`sessionpipeline.h` without the idle timeout; no TLS decorator; security is the pipe SDAC — deferred, noted in `purpose.md`.

## Test the pipe stack

Refined: `./TestThePipeStack/plan.md`. New `test/components/io/pipes/` app `QORTestPipes`, `if(WIN32)`-guarded: unit (`win::Pipe` create/connect/read/write/EOF, `WaitNamedPipe` retry against a `maxInstances = 1` full server, `ERROR_PIPE_CONNECTED` race), connector loopback through an echo filter, and jip-over-pipe integration mirroring `test_jipintegration.cpp` case-for-case; `qor_pp_module_requires` includes `Pipe`; gate is the app green from its own Debug directory.

## Ship a pipe example app

Refined: `./ShipAPipeExampleApp/plan.md`. `examples/advanced/pipeserver` counterpart to `jsonrpcserver`: the jip/jsonrpc protocol filters are transport-agnostic `pipeline::Protocol`s, so the example swaps `SessionPipeline` wiring for `PipeSessionPipeline` and takes the pipe name from argv (default `qorexample/jsonrpc`). Gate: background server + client snippet + kill. Keep the socket example untouched.

## Deferred

- `linqor_filesystem` `lin::Pipe` fixes (AF_UNIX socket clone; `Connect()` returns -1; `sockaddr_in` misuse in `ReceiveFrom`/`SendTo`; unregistered).
- AF_UNIX-through-`Socket` route (`SocketConnector::ConnectToAddress` AF_Unix TODO).
- api_layer gaps: `WaitNamedPipe2`, `RevertToSelf` (advapi32), ntdll pipe natives.
- Security hardening: SDAC on `CreateNamedPipe`, `ImpersonateNamedPipeClient`/`RevertToSelf` session policy.
- `WaitNamedPipeW` retry count/interval injection (hardcoded 3 × 500 ms for now).
- jip server-side shutdown command so the pipeserver example can be ended cleanly instead of killed.
- Client-side read/message mode via `SetNamedPipeHandleState` (`Pipe::SetHandleState` exists, unused).

## Handoff

Root is terminal: every item is `Refined` and each child plan holds only `Atomic` items (45 steps total, each one edit/build/run on a named file; `// doc:` lines ride the source-edit items). Execute with `/implement` starting at `./RepairWinqorPipePlatform/plan.md` (document order), or `/to-tickets` to fan the seven children out as tracer-bullet tickets; the children are dependency-ordered (platform → seam → contract → connector → server → tests → example).
