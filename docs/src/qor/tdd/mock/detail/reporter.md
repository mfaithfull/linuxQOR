# detail/reporter.h contract

`Reporter` is the mock library's anomaly channel: every condition the repository cannot
silently continue past is reported here, and what the report becomes — a thrown exception, a
log line, an abort — is the reporter's decision.

## The events

- A registered expectation that was never called (`CallMissing`).
- An expectation whose count exceeded its window (`ExpectationExceeded`).
- A call to a zombie mock (`FunctionCallToZombie`).
- An invalid base offset or function index (`InvalidBaseOffset`, `InvalidFuncIndex`).
- No registered expectation matching a dispatched call (`NoExpectationMatches`).
- A dispatched call with no result set up (`NoResultSetUp`).
- A call to an unmocked function (`UnknownFunction`).
- The test boundary events (`TestStarted`, `TestFinished`).

## Guarantees

- The default reporter (detail/defaultreporter.md) turns the recoverable events into
  exceptions and the two invalid-index events into termination.
- A test installs a custom reporter through the `MockRepository` constructor; the repository
  also exposes the current reporter through the instance holder so stubs and deep code paths
  can report without threading state.
- Reporters are used across test boundaries: the repository calls `TestStarted` on
  construction and `TestFinished` on destruction, and a reporter must keep any per-test state
  accordingly.