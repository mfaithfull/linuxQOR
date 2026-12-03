# PipeSink

Pipeline sink that writes bytes to the `qor::io::Pipe` held by its `PipeConnector`.

## Contract

- `WriteBytes` returns the number of bytes accepted by the pipe and `0` for any
  failure; it never returns an error code as a byte count.
- When the connector has a session it writes through the async seam
  (`sync_wait(Pipe::AsyncWrite(*session, ...))`); otherwise it uses the
  synchronous `Pipe::Write`. A write on a disconnected connector reports
  `OnWriteError(0,0)`.

## Assumptions

- The connector owns the pipe's connection state; the sink only asks whether it
  is connected before writing.
