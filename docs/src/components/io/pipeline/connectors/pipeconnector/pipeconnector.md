# PipeConnector

Pipeline `Plug` that owns a `qor::io::Pipe` handle and an `async::Context::Session`,
bridging a Windows named pipe to the QOR Framework Pipeline classes.

## Contract

- Two construction shapes: a default connector that opens a client pipe on
  `Connect()` via `ConnectToName`, and a session-mode connector
  `(connectedPipe, session)` that adopts an already-created pipe instance and a
  session (server side).
- `Connect()` is role-based: with no pipe yet it opens the named pipe through
  `io::Pipe::Open` (client) and enrolls the handle on the session when one is
  attached; with a pipe and a session it drives the async connect seam
  (`session->Connect(pipe, CancellationToken())`) and treats a `0` status as
  connected.
- `ConnectToName(name)` builds the `\\.\pipe\<name>` `Index` and opens it with
  `OpenFor::ReadWrite` and `io::Pipe::cClientOpen`, adding `WithFlags::NonBlock`
  only when a session is attached (overlapped handles reject synchronous
  `ReadFile`/`WriteFile`). The platform factory's `WaitNamedPipeW` retry runs
  inside the open.
- `Disconnect()` releases the handle; for server-role connectors it first calls
  `Pipe::Disconnect()`, while client-role connectors skip `DisconnectNamedPipe`
  because the client end is closed by releasing the handle. The destructor
  disconnects when still connected.
- `GetSink()`/`GetSource()` return the owned `PipeSink`/`PipeSource`; `Pipe()`
  exposes the handle; `GetSession()` exposes the session.

## Assumptions

- Connection state (`m_connected`) is the `pipeline::Plug` member; the connector
  does not redeclare it.
- The connector links the framework `qor_filesystem`, so the client open goes
  through the framework `io::Pipe` factory, never a platform class directly.
