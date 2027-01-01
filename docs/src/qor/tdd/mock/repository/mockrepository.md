# repository/mockrepository.h contract

`MockRepository` is the owner and dispatcher of a test's mocks and registered calls: it
creates mocks, holds the registrations, routes every dispatched call to the right
registration, verifies expectations, and tears everything down.

## Creation and ownership

- `Mock<base>()` constructs a mock for `base` (see mock.md) and returns it reinterpreted as
  `base*`; the repository owns the mock and destroys it on teardown. Mocks must be created
  before expectations are registered against them.
- Registrations are held by `unique_ptr` in three lists: expectations (exact-count windows),
  optionals (min-not-max windows, e.g. `OnCall`/`OnCalls`), and never-calls. `reset()` clears
  the lists without destroying mocks.

## Registration macros

- `OnCall`/`OnCalls`/`ExpectCall`/`ExpectCalls`/`NeverCall` register a call and return the
  `TCall` for fluent configuration (`With`, `Return`, ...). The function name, file and line
  are captured for reports. `...Overload` variants take an already-cast member pointer for
  ambiguous overloads; `...Func` variants (where static-function support exists, see
  detail/replace.md) register free functions; `...Destructor` registers the destructor.
- Exact-count registrations chain when auto-expect is on: a new expectation implicitly
  requires the previously registered expectation to be satisfied first (mocks.md). Chaining
  links expectations to expectations; optionals never chain.
- The registration id that binds a vtable slot to its registration comes from `__COUNTER__`
  on Windows and from `__LINE__` elsewhere; on non-Windows platforms two registrations on
  the same line share an id.

## Dispatch and verification

- A dispatched call is matched against the three lists in the order expectations, never-calls,
  optionals — each searched newest-first — taking the first registration that applies (same
  mock and function, ordering prerequisites satisfied) and matches the arguments.
- Expectation registrations answer only while unsatisfied: once their exact count is reached
  they stop matching, so further calls fall through. Optional registrations answer any number
  of matching calls and are not count-verified at teardown. Never-calls match like any other
  registration; their zero-count window makes any actual call an exceeded expectation, which
  is how "must not be called" is enforced.
- Every registration for a value-returning function must have a result or an action
  configured; a call reaching the return step with neither triggers the reporter's
  NoResultSetUp event (tcall.md).
- No match: the reporter's NoExpectationMatches event fires (the default reporter throws);
  for non-void calls the repository then terminates if a reporter did not throw.
- Teardown: the destructor verifies all expectations (reporting CallMissing), destroys every
  mock through `base_mock::destroy()`, undoes static-function patches, and fires
  `TestFinished`. Verification failure during teardown is reported, cleanup runs, and the
  exception is rethrown. The destructor is `noexcept(false)` by design: expectation failures
  must be able to throw.

## Assumptions

- One active repository at a time: construction installs this repository and its reporter
  into the global instance holder; a second repository replaces it, and destroying the newer
  one clears the holder even if an older repository is still alive.
- The reporter is supplied at construction (default: detail::GetDefaultReporter()).
- The stream operator dumps the three lists with each registration's report line, and is what
  the exceptions embed for their messages.