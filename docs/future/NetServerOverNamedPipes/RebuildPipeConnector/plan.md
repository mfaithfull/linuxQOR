---
Type: Plan
Title: "Rebuild PipeConnector as a SocketConnector mirror"
Parent: "../plan.md"
Level: 1
Cursor: 0
Items:
  - Title: Rewrite pipeconnector.h against socketconnector.h
    Status: Atomic
    Content:
  - Title: Rewrite pipeconnector.cpp session-mode connect and disconnect
    Status: Atomic
    Content:
  - Title: Rework PipeSource with ReadBytesAsync and EOF
    Status: Atomic
    Content:
  - Title: Rework PipeSink write path
    Status: Atomic
    Content:
  - Title: Fix the qor_pipeconnector CMake link list
    Status: Atomic
    Content:
  - Title: Build qor_pipeconnector
    Status: Atomic
    Content:
  - Title: purpose.md and docs for qor_pipeconnector
    Status: Atomic
    Content:
---

## Goal

`qor_pipeconnector` becomes a live connector: session-mode ctor, server-side connect through the async seam, client open via `ConnectToName` through the framework factory, and Source/Sink that ride the io context exactly like `SocketConnector`/`SocketSource`/`SocketSink`.

## Context

Parent goal: a `qor_pipeserver` component serving pipeline protocols over Windows named pipes on a repaired `io::Pipe` family with IOCP plumbing. Locked decisions (see root `## Decisions`): async-first (session-mode connector, `sync_wait` on pool threads); client + server halves both in scope (user decision 2 Dec 2026); seam virtual is `Connect(Descriptor*, CancellationToken&&)`; single factory shape `(const string_t&, int openFor, int withFlags)` with the `Flags::Client` bit selecting the client open; the `Index` carries the full `\\.\pipe\<name>` path. Siblings: Repair the winqor Pipe platform class; Add async connect to the IOCP layer; Complete the framework Pipe contract; Build the qor_pipeserver component; Test the pipe stack; Ship a pipe example app.

Facts (verified 2 Dec 2026): `src/components/io/pipeline/connectors/pipeconnector/` — `pipeconnector.h` (48): `class qor_pp_module_interface_gcc(QOR_PIPECONNECTOR) PipeConnector : public pipeline::Plug` (L16, `_gcc` macro = nothing on MSVC, LNK2019 risk per systemPatterns); `Configure(const std::string&)` declared L28 never defined; `Pipe()` decorated `qor_pp_module_interface(QOR_FILECONNECTOR)` L29 (wrong module); `ConnectToName` L31; protected `m_name/m_sink/m_source/m_Session` L35-38 (no `m_connected` member); private `m_pipe` L42 never assigned; stale `socket.h`/`sockets.h` includes L8-9. `pipeconnector.cpp` (65): ctor L13-20 makes Sink/Source + `SetPlug(this)`; `ConnectToName` L49-52 discards arg, returns false; `Disconnect` L54-58 commented body. `pipesource.cpp:15-32` `m_Connector->Pipe()->Read(space, bytesToRead, -1)`, `result == 0 → OnEndOfData()`; `pipesink.cpp:15-27` `Write((byte*)data, bytesToWrite)`, else `OnWriteError(0,0)`. `qor_pipeconnector.cpp:10-14` `ThisModule()` only, no `TypeRegEntry`. Template `socketconnector.h`: `Plug` + `ISocket` (L18); session-mode ctor L23 `(connectedSocket, session)`; `GetSession()` L36; `Receive` L241-251 / `Send` L263-273 branch `if(m_Session.IsNotNull()) sync_wait(m_Socket->X(*m_Session, …))`; `socketsource.cpp:49-68` `ReadBytesAsync` = `co_await m_Connector->AsyncReceive(*m_Connector->GetSession(), …)`. `qor_socketconnector` links `qor_module qor_thread qor_signals qor_pipeline qor_platform qor_sockets qor_asyncioservice qor_error`. The connector links `qor_filesystem` (framework), not `winqor_filesystem`, so the client open must go through `io::Pipe::Open`/`new_ref<io::Pipe>` — the framework overload from the CompleteFrameworkPipe plan.

## Decisions

- `PipeConnector` stays a plain `pipeline::Plug` (no `ISocket` equivalent for pipes); its public surface is `Connect/Disconnect/GetSink/GetSource/Pipe/ConnectToName/GetSession` + session-mode ctor.
- `Configure` is deleted (not defined): `ConnectToName` + the session-mode ctor cover both roles; matches the user decision that client open is in scope.
- Server-side `Connect()` = `sync_wait(session->Connect(m_pipe.Get(), CancellationToken()))` (the seam from the IOCP sibling plan); client-side `Connect()` = `ConnectToName(m_name)` then `session->Enroll(*m_pipe)` when a session is attached.
- `ConnectToName` builds the `\\.\pipe\`-prefixed `Index` and calls `io::Pipe::Open(index, OpenFor::ReadWrite, io::Pipe::cClientOpen | (m_Session.IsNotNull() ? WithFlags::NonBlock : 0))` — the framework `cClientOpen` constant (CompleteFrameworkPipe plan) selects the client branch and `WithFlags::NonBlock` requests overlapped, both portable bits with no platform includes; the platform ctor's `WaitNamedPipeW` 3×500 ms retry runs inside the factory call; NonBlock only with a session, because sync `ReadFile`/`WriteFile` with `lpOverlapped = nullptr` is invalid on an overlapped handle.

## Rewrite pipeconnector.h against socketconnector.h

Edit `src/components/io/pipeline/connectors/pipeconnector/pipeconnector.h`: class marker to `qor_pp_module_interface(QOR_PIPECONNECTOR)`; add session-mode ctor `PipeConnector(ref_of<io::Pipe>::type connectedPipe, ref_of<async::Context::Session>::type session)`; delete `Configure`; fix `Pipe()` to the `QOR_PIPECONNECTOR` macro; keep `ConnectToName(const std::string&)` exported; expose `GetSession()` like `socketconnector.h:36`; add `bool m_connected{false};` beside the protected members; drop the stale `socket.h`/`sockets.h` includes; add the `// doc:` line.

## Rewrite pipeconnector.cpp session-mode connect and disconnect

Edit `pipeconnector.cpp`: session-mode ctor assigns `m_pipe`/`m_Session`/`m_connected = true` (mirror `socketconnector.cpp:31-39`); `Connect()` per the Decisions (server seam connect / client `ConnectToName` + `Enroll`); `ConnectToName` builds the prefixed `Index` and opens through `io::Pipe::Open` with the `Flags::Client` shape per the Decisions, assigning `m_pipe`; `Disconnect()` flushes then `m_pipe.Dispose()`; dtor unchanged shape; add the `// doc:` line.

## Rework PipeSource with ReadBytesAsync and EOF

Edit `pipesource.{h,cpp}`: keep `ReadBytes` calling `m_Connector->Pipe()->Read(space, bytesToRead, -1)` with `result == 0 → OnEndOfData()`; add `ReadBytesAsync` mirroring `socketsource.cpp:49-68` — `co_await m_Connector->Pipe()->AsyncRead(*m_Connector->GetSession(), space, bytesToRead, 0)` (`win::Pipe::AsyncRead` already forwards to the seam) — and the same EOF branch; add the `// doc:` lines.

## Rework PipeSink write path

Edit `pipesink.{h,cpp}`: `WriteBytes` branches on `m_Connector->GetSession()` — `sync_wait(m_Connector->Pipe()->AsyncWrite(*session, data, bytesToWrite, 0))` vs plain `Write` — mirroring the `socketconnector.cpp:263-273` branch shape; keep `OnWriteError(0,0)` on failure; add the `// doc:` lines.

## Fix the qor_pipeconnector CMake link list

Edit `src/components/io/pipeline/connectors/pipeconnector/CMakeLists.txt` L14-15: link list to `qor_module qor_host qor_thread qor_signals qor_pipeline qor_filesystem qor_asyncioservice qor_error` (drop `qor_sockets`, mirror `qor_socketconnector`'s list).

## Build qor_pipeconnector

Configure + build `qor_pipeconnector` clean as the gate (export macros must resolve across the DLL boundary — the `qor_pp_module_interface` fix from the header item is what makes this link).

## purpose.md and docs for qor_pipeconnector

Add `purpose.md` (none exists; `src/components/purpose.md:23` request is now satisfied for Windows named pipes) and the mirror docs for the connector sources under `docs/src/components/io/pipeline/connectors/pipeconnector/` (the `// doc:` lines ride the source-edit items above).
