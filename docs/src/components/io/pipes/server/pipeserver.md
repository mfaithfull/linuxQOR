# PipeServer

`Workflow` that serves pipeline protocols over Windows named pipes, mirroring
`NetworkServer` on the `io::Pipe` family.

## Contract

- Ctor `PipeServer(const string_t& pipeName, ref_of<pipeline::Protocol>::type protocol)`;
  the class builds the `\\.\pipe\<name>` `Index` from the name (the platform
  `win::Pipe` uses the prefixed name as-is).
- Two states: `create` resolves the `ThreadPool` and `async::Service` session
  from the application Role, creates a pipe instance via
  `io::Pipe::Open(index, OpenFor::ReadWrite, WithFlags::NonBlock)` and Enrolls it
  on the session; `accept` drives the async connect seam
  (`sync_wait(m_ioSession->Connect(m_pipe, token))`).
- One instance per connection replaces `Listen`: after a successful connect the
  connected instance is handed to a `ServeClient` task on the pool, a fresh
  instance is created and Enrolled, and the Workflow re-enters `accept`.
- `Stop()` requests cancellation on the pending seam connect via
  `CancellationSource`; a cancelled accept completes the workflow with
  `EXIT_SUCCESS`.
- `ServeClient` establishes a function context, installs default error/log
  handlers (forwarded to the `LogAggregatorService` when present) and runs a
  `PipeSession`.

## Assumptions

- The instance must be Enrolled before any overlapped operation, or its
  completion never reaches the event processor.
- No TLS and no idle timeout (see `purpose.md`); security is the pipe SDAC and
  is deferred.
