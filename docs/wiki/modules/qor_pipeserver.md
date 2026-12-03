---
Type: WikiPage
PageType: module
Title: "qor_pipeserver"
Target: qor_pipeserver
Status: current
LastVerified: 2026-12-03
Claims: 11
Summary: "Named-pipe mirror of qor_netserver: a two-state Workflow server that creates+enrolls a pipe instance, connects it on the async seam, and runs a per-connection PipeSession pipeline; Run drains active sessions before returning so shutdown cannot abandon in-flight IOCP I/O."
Anchors:
  - { kind: in-tree, path: src/components/io/pipes/server, symbol: qor_pipeserver, verified: 2026-12-03 }
  - { kind: in-tree, path: src/components/io/pipes/server/CMakeLists.txt, symbol: qor_pipeserver, verified: 2026-12-03 }
  - { kind: in-tree, path: src/components/io/pipes/server/CMakeLists.txt, anchor: commit:681ed64aa397aad7a460c8a046079d66fc3bbb47, verified: 2026-12-03 }
  - { kind: in-tree, path: src/components/io/pipes/server/pipeserver.h, symbol: PipeServer, verified: 2026-12-03 }
  - { kind: in-tree, path: src/components/io/pipes/server/pipeserver.cpp, symbol: Run, verified: 2026-12-03 }
  - { kind: in-tree, path: src/components/io/pipes/server/pipesession.h, symbol: PipeSession, verified: 2026-12-03 }
  - { kind: in-tree, path: src/components/io/pipes/server/pipesessionpipeline.h, symbol: PipeSessionPipeline, verified: 2026-12-03 }
Sources:
  - hook-681ed64aa3-qor_pipeserver
Judges:
  - cmake --build cmakebuild --target qor_pipeserver --parallel 8
---

# qor_pipeserver

"Serves QOR Framework pipeline protocols over Windows named pipes, mirroring
qor_netserver on the io::Pipe family with the same async (IOCP) plumbing."
(`src/components/io/pipes/server/purpose.md`). Built SHARED from `qor_pipeserver.cpp` and
`pipeserver.cpp` at version 0.5.0; link line `qor_module qor_host qor_thread qor_sync qor_injection
qor_log qor_loghandler qor_logaggregator qor_error qor_filesystem qor_pipeconnector qor_workflow
qor_role qor_application` (`src/components/io/pipes/server/CMakeLists.txt:13-15`).

- `PipeServer` is a `Workflow` with two states, `create` and `accept` (`pipeserver.h#PipeServer`).
  `create->Enter` pulls `thread::ThreadPool` and an `async::Service` session from the Application Role
  and calls `CreateInstance()`; `accept->Enter` drives the async connect seam
  (`sync_wait(m_ioSession->Connect(m_pipe, m_acceptCancel.token()))`) and on success hands the
  connected instance to a pool task and immediately creates the next one - one instance per connection
  replaces `Listen` (`src/components/io/pipes/server/pipeserver.cpp`).
- `CreateInstance` opens a fresh named-pipe instance through the framework factory -
  `filesystem::PipeIndex(filesystem::Path("\\\\.\\pipe"), name)` then
  `io::Pipe::Open(index, OpenFor::ReadWrite, WithFlags::NonBlock)` - and `Enroll`s it on the session
  before any overlapped operation, because an unenrolled handle's completion never reaches the event
  processor (`src/components/io/pipes/server/pipeserver.cpp#CreateInstance`).
- `Stop()` and `SetComplete()` request cancellation on `m_acceptCancel` so a pending `Connect` is
  broken; `Run()` then blocks on `m_sessionsDone` until `m_activeSessions` reaches zero before
  returning (`src/components/io/pipes/server/pipeserver.cpp#Run`).
- Per connection `ServeClient` renames the pool thread "Pipe Client", installs a
  `DefaultErrorHandler`/`DefaultLogHandler` pair forwarded to `LogAggregatorService`, and runs a
  `PipeSession` workflow (`src/components/io/pipes/server/pipeserver.cpp#ServeClient`).
- `PipeSession` is a three-state `Workflow` - `connected`, `running`, `disconnect`
  (`pipesession.h#PipeSession`). `running` pumps `PipeSessionPipeline::PumpSome`, then drains
  `HasPendingOutput()` before deciding persistence, and disconnects when `KeepAlive()` is false or
  after `maxRequestsPerConnection` (100) requests.
- `PipeSessionPipeline` is a `Push`-mode `Pipeline`: `PipeSource`/`PipeSink` over a `PipeConnector`
  built in session mode (`m_pipe`, `m_ioSession`) with the protocol's `InlineFilter` as the shared
  read/write buffer (`pipesessionpipeline.h#PipeSessionPipeline`). Its `PumpSome` override flushes a
  streaming response (`ProducePendingOutput` + `m_pipeSink.Write`) before reading again from the client.
- There is no TLS decorator and no idle read timeout: named pipes are local IPC and connected pipes
  never really time out, so the socket server's `SetRecvTimeout` policy is dropped and access control
  is left to the pipe security descriptor (`src/components/io/pipes/server/purpose.md`).
- The model is thread-per-connection: each session pins a pool thread until the pipe closes
  (`src/components/io/pipes/server/purpose.md`).

## Failure modes

- The session drain is the whole shutdown story. The accept loop exits via a cancellation that throws
  out of the pending `Connect`, so the drain cannot live in a state `Leave` (the exception path skips
  it) - `Run()` does it instead (`src/components/io/pipes/server/pipeserver.cpp#Run`). A session still
  writing or awaiting a read on an async `Context` that `Role::Shutdown` is about to dispose would
  have its completion abandoned and hang in `ThreadPool::Wait`; the `m_activeSessions` count plus
  `m_sessionsDone` is what keeps the Contexts alive until every session task returns
  (`src/components/io/pipes/server/pipeserver.h`).
- The session connector's `Connect()` is not the no-op its comment claims. `PipeSessionPipeline` is
  handed an already-connected pipe, so `m_pipeSessionConnector.Connect()` sees a non-null handle and a
  session and drives the async connect seam again on the accepted instance
  (`src/components/io/pipes/server/pipesessionpipeline.h:44-46`,
  `src/components/io/pipeline/connectors/pipeconnector/pipeconnector.cpp#Connect`) - the comment says
  "a no-op", the code re-runs `sync_wait(session->Connect(...))`.

## See also

[[qor_pipeconnector]] [[qor_pipeline]] [[qor_asyncioservice]] [[qor_netserver]] [[qor_workflow]]
[[qor_role]] [[qor_application]] [[qor_filesystem]]
