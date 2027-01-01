# Factory contract

`Factory` is the run-time owner and driver of registered test cases. It is a Meyers
singleton reached through `Instance()`, so test cases registered from any translation
unit — typically through static initialisation — all land in one ordered collection.

## Registration and selection

- `Register(TestCase)` assigns the case its index (registration order, starting at zero)
  and appends it to the run list. The index is the handle by which a case can be selected
  numerically on the command line.
- `main(argc, argv)` skips the executable name, announces the framework and its version
  string, runs the tests through a `BasicReporting` reporter, and returns the reporter's
  fail count as the process exit code. The exit code is therefore the number of failed
  test cases: zero means green.
- With no arguments every registered case runs. Each argument otherwise selects cases: a
  numeric argument runs the case with that index; a non-numeric argument runs cases whose
  registered name contains the argument as a substring. Since suite cases are registered
  under qualified names (`Suite::Case`), a substring argument selects both individual
  cases and whole suites.

## Execution contract

- A test case passes if and only if its function returns normally. The factory marks the
  case passed after the call returns; anything else is a failure.
- A thrown `qor::test::failure` is logged with its message. Any other exception is logged
  as "unknown exception" and also counts as a failure — the runner never lets a test's
  exception terminate the run.
- The reporter lifecycle is strictly ordered: `TestRunStarting`, then for each selected
  case `TestCaseStarting`, the function, `TestCaseEnded`, and finally `TestRunEnded`.
  `TestCaseEnded` sees the case with its passed flag already resolved.
- The version string names the framework's provenance ("based on YAFFUT 1.1"); it is
  printed once per run.

## Guarantees and assumptions

- The factory assumes cases are fully registered before the run begins; registration and
  execution are separate phases and are never interleaved.
- The factory owns the case list by value; `TestCase` is a plain data carrier, so
  registration copies name, location and function pointer out of the registering scope.