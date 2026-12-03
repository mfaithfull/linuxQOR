---
Type: WikiPage
PageType: module
Title: "qor_pipeconnector"
Target: qor_pipeconnector
Status: current
LastVerified: 2026-12-03
Claims: 13
Summary: "Named-pipe pipeline Plug: opens a pipe by name (client) or drives the async connect seam (server), pumps through PipeSource/PipeSink, and is now linked by qor_pipeserver and the pipe examples - the return-false stub it was is gone."
Anchors:
  - { kind: in-tree, path: src/components/io/pipeline/connectors/pipeconnector, symbol: qor_pipeconnector, verified: 2026-11-18 }
  - { kind: in-tree, path: src/components/io/pipeline/connectors/pipeconnector/CMakeLists.txt, symbol: qor_pipeconnector, verified: 2026-11-18 }
  - { kind: in-tree, path: src/components/io/pipeline/connectors/pipeconnector/CMakeLists.txt, anchor: commit:681ed64aa397aad7a460c8a046079d66fc3bbb47, verified: 2026-12-03 }
  - { kind: in-tree, path: src/components/io/pipeline/connectors/pipeconnector/pipeconnector.h, symbol: PipeConnector, verified: 2026-11-18 }
  - { kind: in-tree, path: src/components/io/pipeline/connectors/pipeconnector/pipesource.h, symbol: PipeSource, verified: 2026-11-18 }
  - { kind: in-tree, path: src/components/io/pipeline/connectors/pipeconnector/pipesink.h, symbol: PipeSink, verified: 2026-11-18 }
  - { kind: in-tree, path: src/components/io/pipeline/connectors/CMakeLists.txt, symbol: add_subdirectory, verified: 2026-11-18 }
Sources:
  - hook-681ed64aa3-qor_pipeconnector
Judges:
  - cmake --build cmakebuild --target qor_pipeconnector --parallel 8
---

# qor_pipeconnector

"Interfaces between Windows named pipes and the QOR Framework Pipeline classes ... The Connector is a
plain pipeline Plug (no socket-style interface): it carries an `io::Pipe` handle and an async
`Context::Session`, connecting server-side through the async connect seam and client-side by opening
the named pipe through the framework `io::Pipe` factory." (`src/components/io/pipeline/connectors/pipeconnector/purpose.md`).
The folder is no longer the inert stub it was: `Connect()` reaches a real pipe, and the dll is linked
by `qor_pipeserver`, three examples and a test.

- `Connect()` is live: `m_connected` follows the handle, not a hard-coded `false`
  (`src/components/io/pipeline/connectors/pipeconnector/pipeconnector.cpp#Connect`).
- The role is chosen by handle presence. With no handle, `ConnectToName(name)` builds a
  `filesystem::PipeIndex(filesystem::Path("\\\\.\\pipe"), name)` and opens it with
  `io::Pipe::Open(index, OpenFor::ReadWrite, io::Pipe::cClientOpen | (session ? WithFlags::NonBlock : 0))`,
  setting `m_isClient` (client). With a handle and a session, `Connect()` drives
  `sync_wait(m_Session->Connect(m_pipe, CancellationToken())) == 0` (server)
  (`src/components/io/pipeline/connectors/pipeconnector/pipeconnector.cpp#ConnectToName`).
- A second constructor `PipeConnector(ref_of<io::Pipe>, ref_of<async::Context::Session>)` adopts an
  already-connected handle and session and sets `m_connected = true`
  (`src/components/io/pipeline/connectors/pipeconnector/pipeconnector.cpp`).
- `Read`/`Write` delegate to `m_pipe` when it is non-null and return 0 otherwise; `AsyncRead`/`AsyncWrite`
  `co_await` the pipe's async verbs and `co_return 0` on a null handle
  (`src/components/io/pipeline/connectors/pipeconnector/pipeconnector.cpp`).
- `Disconnect()` acts: for a server (`!m_isClient`) it calls `m_pipe->Disconnect()`, then
  `m_pipe.Dispose()` and clears `m_connected` (`src/components/io/pipeline/connectors/pipeconnector/pipeconnector.cpp#Disconnect`).
- The pump paths branch on session presence. `PipeSource::ReadBytes` rides the async seam
  (`sync_wait(ReadBytesAsync(...))`) when a session is attached - a handle enrolled on an IOCP never
  returns from a synchronous `ReadFile`, its completion goes to the port - and does a blocking
  `m_Connector->Read(..., -1)` otherwise; `ReadBytesAsync` is new
  (`src/components/io/pipeline/connectors/pipeconnector/pipesource.cpp#ReadBytes`).
- `PipeSink::WriteBytes` wraps the session write in `try`/`catch (std::system_error)`/`catch
  (std::exception)` that call `OnWriteError(0,0)`, and falls back to a synchronous `Write` with no
  session (`src/components/io/pipeline/connectors/pipeconnector/pipesink.cpp#WriteBytes`).
- The socket coupling is gone: `pipeconnector.h` no longer includes `io/network/socket.h` or
  `sockets.h`, and the link line dropped `qor_sockets` for `qor_host qor_thread qor_task
  qor_asyncioservice qor_error` (`src/components/io/pipeline/connectors/pipeconnector/pipeconnector.h`,
  `src/components/io/pipeline/connectors/pipeconnector/CMakeLists.txt:14-15`).
- The export fossil is gone: the `Pipe()` method that carried
  `qor_pp_module_interface(QOR_FILECONNECTOR)` was removed, and every remaining member is marked
  `QOR_PIPECONNECTOR` (`src/components/io/pipeline/connectors/pipeconnector/pipeconnector.h`).
- The target is now linked: `qor_pipeserver` (`src/components/io/pipes/server/CMakeLists.txt:15`), the
  `httpctrl`, `httpserver` and `pipeserver` examples, and `test/components/io/pipes` all name it -
  reversing the old "no example, no test, no library links the dll" state.
- The shape is still the family template: `PipeConnector : pipeline::Plug` in `qor::io::components`,
  `PipeSource : pipeline::iosource<PipeConnector>`, `PipeSink : pipeline::iosink<PipeConnector>`, with
  the constructor wiring both elements through `SetPlug(this)`
  (`src/components/io/pipeline/connectors/pipeconnector/pipeconnector.h`,
  `src/components/io/pipeline/connectors/pipeconnector/pipeconnector.cpp`).

## Failure modes

- The session-vs-no-session split is the live hazard: with a session the handle is IOCP-enrolled, so
  the synchronous `Read`/`Write` path would block forever and the code routes through
  `sync_wait(Async...)`; with no session it uses the blocking pipe call. A connector handed a handle
  but no session (or the reverse) takes the wrong branch
  (`src/components/io/pipeline/connectors/pipeconnector/pipesource.cpp#ReadBytes`,
  `src/components/io/pipeline/connectors/pipeconnector/pipesink.cpp#WriteBytes`).
- The fossil closer survives the rewrite: `pipesource.h:28` still closes `}}}//qor::io:components` -
  one colon short, copied with the filesource skeleton.

## See also

[[qor_pipeserver]] [[qor_fileconnector]] [[qor_pipeline]] [[qor_asyncioservice]] [[qor_filesystem]]
[[qor_module]] [[qor_error]]

Not yet paged: `qor_socketconnector`, `qor_stdfstreamconnector` (this
group - the two remaining siblings named by the parent's
`add_subdirectory` lines).
