# registrationtype.h contract

`RegistrationType` is a minimum/maximum call-count window attached to every registered call.

## The windows

- `Any` — at least one call, no upper bound. Built by `OnCall`; `OnCalls(obj, func, min)`
  builds a min-to-unbounded window.
- `Once` — exactly one call. Built by `ExpectCall`.
- `Never` — zero calls: any actual call exceeds the window, which is how "must not be called"
  is enforced. Built by `NeverCall`.
- `ExpectCalls(obj, func, n)` builds an exact `n`-call window.

## How the window is used

- At registration the window routes the call: exact windows (minimum equal to maximum) become
  expectations, min-not-max windows become optionals, and `Never` becomes a never-call (see
  repository/mockrepository.md).
- At call time the repository decides which registrations may still answer a dispatch; a call
  whose count exceeds its maximum is reported as an exceeded expectation (tcall.md), and the
  minimum feeds `isSatisfied` for verification and report text (call.md).
- Equality compares both bounds.