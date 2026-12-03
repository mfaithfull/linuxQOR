---
Type: Plan
Title: "Repair the winqor Pipe platform class"
Parent: "../plan.md"
Level: 1
Cursor: 7
Items:
  - Title: Extend the win::Pipe header contract
    Status: Atomic
    Content:
  - Title: Fix the server-create path in pipe.cpp
    Status: Atomic
    Content:
  - Title: Implement the client-open path
    Status: Atomic
    Content:
  - Title: Implement Connect and EOF-mapped Read/Write
    Status: Atomic
    Content:
  - Title: Register win::Pipe in winqor_filesystem.cpp
    Status: Atomic
    Content:
  - Title: Build winqor_filesystem and qor_filesystem
    Status: Atomic
    Content:
  - Title: Mirror docs and folder files for the pipe sources
    Status: Atomic
    Content:
---

## Goal

`qor::io::win::Pipe` becomes a real named-pipe wrapper: correct server create, client open (one registered ctor shape, role chosen by a `Flags::Client` bit), overlapped-ready connect/disconnect, EOF-mapped I/O, and registry-visible so `io::Pipe::Open`/`new_ref<Pipe>` resolve.

## Context

Parent goal: a `qor_pipeserver` component serving pipeline protocols over Windows named pipes on a repaired `io::Pipe` family with IOCP plumbing. Locked decisions (see root `## Decisions`): named pipes not AF_UNIX; async-first through the seam; extend the seam with `Connect(Descriptor*, CancellationToken&&)`; Windows only; buffer sizes/maxInstances as ctor params defaulting to 65536/65536/`PIPE_UNLIMITED_INSTANCES`; single factory shape `(const string_t&, int openFor, int withFlags)` with `Flags::Client` as the role discriminator; the full `\\.\pipe\<name>` path arrives in the name (win::Pipe uses it as-is). Siblings: Add async connect to the IOCP layer; Complete the framework Pipe contract; Rebuild PipeConnector as a SocketConnector mirror; Build the qor_pipeserver component; Test the pipe stack; Ship a pipe example app.

Facts (verified 2 Dec 2026): `src/platform/os/windows/io/filesystem/pipe.h` (100 lines) / `pipe.cpp` (159 lines). Ctor `Pipe(const string_t& name, int openFor, int withFlags)` at pipe.cpp:49-53 builds `pipeName` but passes `name.data()` to `Kernel32::CreateNamedPipe` with 4/4-byte buffers, 50 ms timeout, `PIPE_UNLIMITED_INSTANCES`; `GetAccess` (L39-42) ignores `openFor`; `GetPipeMode` (L44-47) ignores `withFlags` and returns `ClientMode::AcceptRemoteClients | Flags::WriteThrough` (an open-mode bit passed as `dwPipeMode`); `m_name` (pipe.h:93) never assigned, so `Wait` (pipe.cpp:154-157, `WaitNamedPipe(m_name.data(), …)`) is broken; no `Connect()` anywhere; `Read`/`Write` (L74-92) are synchronous `ReadFile`/`WriteFile` with `lpOverlapped = nullptr`; `m_readHandle`/`m_writeHandle` dead. Already present and working: `Disconnect()` = `DisconnectNamedPipe` (pipe.cpp:94-97) and `AsyncRead`/`AsyncWrite` forwarding to `ioContext.Read/Write(this, …)` (pipe.cpp:64-72) — the async I/O path needs no new code, only an enrolled handle; `ImplementsPipe()` linker probe already defined (pipe.cpp:20). api_layer complete: `Kernel32::CreateNamedPipe` (kpipe.cpp:44, AW→W), `ConnectNamedPipe` (L35), `DisconnectNamedPipe` (L53), `WaitNamedPipe` (L161, AW), `CreateFileW` (kfile.cpp:54-62), `CancelIoEx` (kfile.cpp:26-33, declared kernel32.h:299). Registration file `winqor_filesystem.cpp:43-51` has only `TypeRegEntry<win::FileSystem, IFileSystem>` and `TypeRegEntryWithParams<win::File, File, const Index&, int&, int&>`; `pipe.cpp` already compiled (CMakeLists L4); links at L14-15 include `winqor_api_kernel`. The type registry keys one factory per base GUID (`typeregentry.h:57`), so server and client must share one registered param shape. Portable `OpenFor`/`WithFlags` enums live in `ifilesystem.h:20-47`; win pipe-specific flag bits ride the same `withFlags` int above the portable range. `string_t = std::basic_string<char_t>`, `wchar_t` on Windows Unicode (`configuration.h:48,68`). Framework `io::Pipe` declares `qor_pp_declare_factory_of(io::Pipe, ExternalFactory)` + `PipeGUID` (pipe.h:42-44).

## Decisions

- Buffer sizes and maxInstances become ctor params on `win::Pipe` (defaults 65536/65536/`PIPE_UNLIMITED_INSTANCES`); user decision 2 Dec 2026. The 3-param factory entry cannot pass them; the defaults carry the factory path.
- Single registered shape `(const string_t&, int openFor, int withFlags)`; the ctor branches on a new `Flags::Client` bit in `withFlags`: absent = server `CreateNamedPipeW`, present = client `CreateFileW` + `WaitNamedPipeW` retry (user decision 2 Dec 2026). Pick a `Client` bit value that collides with none of `Type`/`ReadMode`/`WaitMode`/`ClientMode`/`Firstinstance`/`WriteThrough`/`Overlapped`.
- The name arrives fully prefixed (`\\.\pipe\<name>`); the ctor uses it as-is — the current `"\\\\.\\pipe\\" + name` prepend is deleted (user decision 2 Dec 2026).
- `WaitNamedPipeW` retry: 3 attempts at 500 ms, hardcoded; injection of these values is Deferred.
- EOF contract: `Read` returns 0 on `ERROR_BROKEN_PIPE`/`ERROR_NO_DATA` so pipeline `OnEndOfData` fires.
- openFor/withFlags mapping table (worked out 2 Dec 2026):
  - Server (`Flags::Client` absent) → `CreateNamedPipeW`: `OpenFor` `ReadWrite`/`Exec`/`Search` → `PIPE_ACCESS_DUPLEX`; `ReadOnly` → `PIPE_ACCESS_INBOUND` (server reads); `WriteOnly` → `PIPE_ACCESS_OUTBOUND` (server writes). `withFlags`: `WithFlags::NonBlock` or `Flags::Overlapped` → `FILE_FLAG_OVERLAPPED`; `Flags::WriteThrough` → `FILE_FLAG_WRITE_THROUGH`; `Flags::Firstinstance` → `FILE_FLAG_FIRST_PIPE_INSTANCE`; `Type`/`ReadMode`/`WaitMode`/`ClientMode` bits pass through to `dwPipeMode` (defaults Byte/Byte/Wait/AcceptRemoteClients). File-only `WithFlags` bits (Append/CreateNew/Truncate/Exclusive/Sync/…) are invalid for pipes: ignore.
  - Client (`Flags::Client` present) → `CreateFileW`: `OpenFor` `ReadOnly` → `GENERIC_READ`; `WriteOnly` → `GENERIC_WRITE`; `ReadWrite`/`Exec` → both. `dwShareMode` 0, `OPEN_EXISTING`, `WithFlags::NonBlock`/`Flags::Overlapped` → `FILE_FLAG_OVERLAPPED`. `dwPipeMode` bits ignored (instance property; client read-mode via `SetHandleState` Deferred).
- The portable `WithFlags::NonBlock` bit (ifilesystem.h:41) is the portable carrier for overlapped I/O; `win::Pipe::Flags::Overlapped` (0x40000000) is the win-specific alias. Components pass only portable bits (`OpenFor::*`, `WithFlags::*`, `io::Pipe::cClientOpen` from the framework plan).

## Extend the win::Pipe header contract

Edit `src/platform/os/windows/io/filesystem/pipe.h` only: add ctor params `unsigned long outBufferSize = 65536, unsigned long inBufferSize = 65536, unsigned long maxInstances = PIPE_UNLIMITED_INSTANCES` to the `(name, openFor, withFlags)` ctor; add the `Client` bit to the `Flags` enum with the same value as the framework `io::Pipe::cClientOpen` (0x00000010, CompleteFrameworkPipe plan); declare `bool Connect();` (becomes the override when the framework plan adds the base virtual); leave the existing `Disconnect()`/`AsyncRead`/`AsyncWrite` declarations untouched; drop the stale L12 comment; add the `// doc:` line; keep the enum blocks and `ImplementsPipe()` declaration.

## Fix the server-create path in pipe.cpp

Edit `src/platform/os/windows/io/filesystem/pipe.cpp`: in the `(name, openFor, withFlags)` ctor (server path, `Flags::Client` absent) pass `name.data()` as-is to `Kernel32::CreateNamedPipe` (no prefix built), assign `m_name = name`, pass the new buffer/instance params; rewrite `GetAccess`/`GetPipeMode` to the mapping table in the Decisions (open-mode vs pipe-mode split, honoring `withFlags`); add the `// doc:` line.

## Implement the client-open path

In `pipe.cpp`: add the client branch (selected by `Flags::Client` in `withFlags`) — `Kernel32::WaitNamedPipe(name…)` retry loop of 3 attempts at 500 ms for busy/full servers, then `Kernel32::CreateFileW(name, GENERIC_* per the mapping, 0, nullptr, OPEN_EXISTING, FILE_FLAG_OVERLAPPED when requested, nullptr)`; set `m_handle` and `m_name`; failure raises via the existing error idiom (`continuable`/`Win32ErrorHandler` per file convention).

## Implement Connect and EOF-mapped Read/Write

In `pipe.cpp`: add `Connect()` = `Kernel32::ConnectNamedPipe(m_handle, nullptr)` treating `TRUE` and `ERROR_PIPE_CONNECTED` as success (sync form only; the overlapped form lives in the IOCP sibling plan); in `Read`/`Write` map `ERROR_BROKEN_PIPE`/`ERROR_NO_DATA` to a 0 return instead of `continuable`.

## Register win::Pipe in winqor_filesystem.cpp

Edit `src/platform/os/windows/io/filesystem/winqor_filesystem.cpp`: add `static qor::TypeRegEntryWithParams< qor::io::win::Pipe, qor::io::Pipe, const qor::string_t&, int&, int& > regPipe;` beside the existing entries at L48-49, include `pipe.h`.

## Build winqor_filesystem and qor_filesystem

Configure + build `winqor_filesystem` and `qor_filesystem` clean as the gate.

## Mirror docs and folder files for the pipe sources

Create the mirror docs under `docs/src/platform/os/windows/io/filesystem/` for the pipe sources (`pipe.md`, `pipe.cpp.md`; the tree does not exist yet) and add `purpose.md`/`status.md` for the pipe sources per the rule-of-7 folder convention (the `// doc:` lines themselves ride the source-edit items above).
