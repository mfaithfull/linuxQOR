# PipeSession

Per-connection `Workflow` mirroring `NetworkSession` for a named pipe.

## Contract

- States `connected`/`running`/`disconnect`. `connected` resolves the async
  session from the Role and builds a `PipeSessionPipeline`; `running` pumps the
  pipeline (`PumpSome`), counts requests, drains pending output, and ends on
  failure, a non-keep-alive filter, or the `maxRequestsPerConnection` (100)
  recycle limit; `disconnect` calls `Pipe::Disconnect()` and completes.
- No idle read timeout: connected pipes never really time out, so the socket
  `SetRecvTimeout` policy is dropped (no pipe equivalent).

## Assumptions

- Thread-per-connection: the session runs on a pool thread that stays pinned
  until the pipe closes.
