# PipeSessionPipeline

Push-mode `pipeline::Pipeline` wiring a `PipeConnector` (session mode) with
`PipeSource`/`PipeSink` and the protocol's `InlineFilter`, mirroring
`SessionPipeline` for named pipes.

## Contract

- Ctor `(pipe, ioSession, protocol)` builds the connector in session mode, sets
  the source/sink with the filter as the cross buffer, cross-links source and
  sink, and calls `Connect()` (a no-op on an already connected instance).
- `KeepAlive`/`HasPendingOutput` delegate to the filter; `PumpSome` first drains
  a streaming response (a body larger than the filter buffer spans several
  pumps, D77) before falling back to the base pump.
- Destructor disconnects the connector.

## Assumptions

- The connector owns the pipe's connection state; the pipeline only drives the
  filter and the source/sink.
