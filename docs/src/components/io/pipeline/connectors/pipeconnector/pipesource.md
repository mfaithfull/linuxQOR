# PipeSource

Pipeline source that reads bytes from the `qor::io::Pipe` held by its `PipeConnector`.

## Contract

- `ReadBytes` returns the byte count from `Pipe::Read` and calls `OnEndOfData()`
  when a read yields `0` (broken pipe / EOF); a read on a disconnected connector
  is continuable and yields `0`.
- `ReadBytesAsync` awaits `Pipe::AsyncRead` on the connector's session, mirroring
  the synchronous EOF branch (`0` -> `OnEndOfData()`) and reporting a negative
  result as a continuable async read error that yields `0`.

## Assumptions

- The connector owns the pipe's connection state; the source only asks whether it
  is connected before reading.
