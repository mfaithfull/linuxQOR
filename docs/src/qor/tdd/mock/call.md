# call.h contract

`Call` is one registered expectation or result setup: the recorded intent that a specific
virtual function on a specific mock be called a number of times, carrying the registration
site (function name, file, line) for reporting.

## Identity and state

- A call is bound to one mock and one virtual-function index (base offset, slot) pair.
  `applies` matches a runtime dispatch against that identity and additionally requires that
  any ordering prerequisites registered with `After` are themselves satisfied.
- `isSatisfied` holds when the call has been invoked at least the registration's minimum
  number of times and all ordering prerequisites are satisfied. The dispatch loops in the
  repository decide which registrations may still answer a call; see
  repository/mockrepository.md for the routing rules.
- The registration's `RegistrationType` window (see registrationtype.md) drives both routing
  at registration time and counting at call time.

## Reporting

- `printArgs` is the only pure virtual: every call must know how to render its argument
  constraints for reports. `TCall` is the typed subclass that carries argument matching,
  actions and results.
- The stream operator builds the human-readable report line from the record's fields plus
  `printArgs`: what was registered, on which mock, and whether it was satisfied or used.
  Known defect: the mock address is printed with a doubled `0x` prefix, because the literal
  prefix and the pointer's own streaming output both contribute one. Do not rely on the
  address formatting.

## Ownership

- A `Call` owns no memory; the repository holds calls by `unique_ptr` and clears them on
  reset and teardown.