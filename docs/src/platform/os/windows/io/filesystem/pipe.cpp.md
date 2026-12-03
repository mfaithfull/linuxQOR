# pipe.cpp (win::Pipe)

Implementation TU for `qor::io::win::Pipe`. All Windows API calls go through
the `winqor_api_kernel` wrappers; this TU never calls kernel32 directly.

## Contract

- Failure to open a client pipe after the `WaitNamedPipeW` retry budget is
  exhausted raises through the `continuable` error idiom; the handle is left
  invalid.
- Server-create access is derived from `openFor`: `ReadOnly` yields an inbound
  pipe (the server reads), `WriteOnly` an outbound pipe (the server writes),
  anything else a duplex pipe. The `Flags::Overlapped`,
  `Flags::WriteThrough` and `Flags::Firstinstance` bits of `withFlags` add the
  matching open-mode flags.
- The pipe-mode word passed to `CreateNamedPipeW` carries only the win
  pipe-mode bits (`Type`/`ReadMode`/`WaitMode`/`ClientMode`) taken from
  `withFlags`; zeroed defaults mean byte/byte/wait/accept-remote.
- `Connect()` treats `ERROR_PIPE_CONNECTED` as success: a client that
  connected before the call is a connected pipe, not a failure.
- `Read`/`Write` return 0 (not an error) when the failure is a closed peer:
  `ERROR_BROKEN_PIPE` or `ERROR_NO_DATA`. `Read` additionally treats
  `ERROR_PIPE_NOT_CONNECTED` (the server end called `DisconnectNamedPipe`) as
  end-of-stream; `Write` does not, since a disconnected peer during a write is a
  genuine failure.
