# Reporting contract

`Reporting` is the pure-virtual sink interface the test factory drives. It decouples test
execution from output: the factory guarantees the lifecycle and the pass/fail semantics,
and any implementation decides what to print, accumulate or forward.

## The lifecycle an implementation must serve

- `TestRunStarting` opens the run; `TestRunEnded` closes it. Exactly one run is open at a
  time.
- For each case: `TestCaseStarting(info)` before the case function runs, `TestCaseEnded(info)`
  after it resolves. `TestCaseEnded` receives the case with its passed flag already set,
  so implementations branch on `info.m_Passed` rather than tracking anything themselves.
- `LogFailure(s)` is called when a case fails, with the failure message (or "unknown
  exception"); implementations collect these for end-of-run reporting.
- `FailCount()` returns the number of failures; the factory's `main` uses it as the
  process exit code, so an implementation's counting is what makes the exit code meaningful.

## Guarantees and assumptions

- The interface assumes callers follow the lifecycle above; it enforces nothing itself.
- Case information arrives by const reference and carries only the data of `TestCase`;
  implementations must not mutate it.
- The interface is intentionally small so alternative reporters — console, structured,
  routed through the QOR reporting interfaces — can be substituted without touching the
  factory.