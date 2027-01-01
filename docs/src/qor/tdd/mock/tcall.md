# tcall.h contract

`TCall<Y, Args...>` is the typed call record: one virtual function's return type and argument
list, carrying the fluent configuration a test writes (`With`, `After`, `Do`, `Match`,
`Return`, `Throw`, `ThrowFunc`) and the runtime behaviour when the mocked function is called.

## Configuration

- `With(...)` fixes the expected arguments as a comparable tuple (comparabletuple.md).
  Wildcard elements (`_`, `In`, `Out`) match any actual value; in/out wrappers copy values at
  call time (parameters/assignsingle.md).
- `Match(functor)` adds a predicate over the actual arguments; the tuple equality and the
  predicate must both hold for a call to match.
- `Do(functor)` runs the functor for its side effects on every matching call. A configured
  `Return` value overrides the functor's own return value, but the functor still runs.
- `Return(value)` stores a copy of the value (or a reference wrapper for reference-returning
  functions; see returnvalue/). `Return` is not available for void functions.
- `Throw(exception)` / `ThrowFunc(functor)` make the handled call throw; the throw is
  consulted before any return value would be produced.
- `After(call)` orders this call after another registered call: this call only applies once
  the other is satisfied.

## Handling a call

- Handling increments the call count. If the count exceeds the registration's maximum, the
  reporter is notified and the process aborts: there is no sound value to produce for the
  mocked return type, so an exceeded expectation is fatal and cannot be turned into a return.
- In/out argument wrappers are assigned from the actual arguments before the action runs.
- The configured exception, if any, is thrown before the return value is consulted.
- With no exception and no return value configured, the reporter is notified that no result
  was set up; the default reporter throws. Void functions fold "no result needed" into the
  return-value handle, so they never reach that path.
- A call with no configured arguments matches anything; its report prints `()` when the
  mocked signature has no parameters and `(..)` otherwise.

## Assumptions

- Functors supplied to `Do` and `Match` must expose `result_type` (as `std::function` does);
  see invoke.md.
- The call trusts the repository to have checked `applies` before handing it a dispatch;
  `handle` does not re-check applicability.