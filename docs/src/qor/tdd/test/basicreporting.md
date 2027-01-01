# BasicReporting contract

`BasicReporting` is the console implementation of the `Reporting` interface and the
reporter the factory's `main` uses by default. It is what a test executable prints when
run with no custom reporter.

## Output behaviour

- On case start it prints the case's location and name.
- On case end: a passed case only increments the pass counter silently; a failed case
  increments the fail counter and prints the location and name again, the marker `[FAIL]`
  and the case's registration index — the index is what lets a developer re-run exactly
  that case by numeric argument.
- At end of run it prints the summary: `[TOTAL](n/n)`, `[OK](p/n)`, `[FAIL](f/n)` only
  when there were failures, and `[DURATION]` with the elapsed seconds. The `[OK](n/n)`
  marker is the signal the project's test convention keys on for a green run.
- Any collected failure messages are then printed under an `[ALL FAILURES]` heading, in
  the order they were logged.

## Counting and timing

- Pass and fail counts are incremented exactly once per case, at `TestCaseEnded`, so the
  summary totals always equal the number of cases that ran.
- `FailCount()` returns the fail count narrowed to `int`, which the factory returns as the
  process exit code.
- Duration is measured with the standard `clock` function, i.e. processor time consumed by
  the process, not wall-clock time.

## Guarantees and assumptions

- The reporter assumes it serves exactly one run, one factory driving it through the full
  lifecycle, and holds no state between runs beyond what a fresh instance accumulates.
- It writes to `std::cout` and assumes a console consumer; nothing here routes through the
  QOR reporting interfaces, which the folder status records as the intended future
  direction.