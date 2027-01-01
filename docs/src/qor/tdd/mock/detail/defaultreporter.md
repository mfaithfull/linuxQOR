# detail/defaultreporter.h contract

The reporter the mock library uses when no other is supplied: a process-wide singleton
obtained through `detail::GetDefaultReporter()`, installed by `MockRepository`'s constructor
as the default (see repository/mockrepository.md).

## Behaviour

- Each anomaly becomes a `BaseException` carrying a report built from the repository's state
  (see exceptions/): missing expectations, exceeded expectations, no matching expectation, a
  call with no result set up, a call to a zombie mock, and an unmocked function.
- Invalid base offsets and invalid function indices are not recoverable: the reporter
  terminates the process rather than throwing.
- Latent exceptions: a report can arrive while another exception is already propagating (for
  example a missing expectation detected during unwinding). Throwing a second exception at
  that point would terminate, so the reporter stores the pending throw instead and raises it
  at `TestFinished` if nothing else is propagating. `TestStarted` clears any stored
  exception.

## Guarantees

- The singleton outlives any single test run: its per-test state (the stored exception) is
  reset through `TestStarted`/`TestFinished`, so consecutive repositories share one reporter
  safely.
- The raise policy is implemented by the `qor_pp_mock_raiseexception` macro
  (exceptions/baseexception.md), which expects a reporter scope providing a
  `latentException` member and a `repo` name — the shape this reporter is written in.