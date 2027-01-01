# ReturnRegister and CheckedReturn contract

The registration of a function's return value with the caller's call context,
and the checked wrapper around it.

## What it is

`ReturnRegister` registers a value with the parent frame's call context — the
caller's observation point — and raises the return-assignment and return events
there. `CheckedReturn<T, Check>` wraps it with a stored value, an
initialisation flag and a check protocol.

## The contract

- Registration targets the parent call context: a function's return is observed
  by the frame that called it. A top-level frame has no parent, and the pointer
  is dereferenced without a null check, so return registration assumes the
  function was called.
- `CheckedReturn`'s default constructor registers the stored value and runs
  `Check::Init`; the value constructor stores the value, runs `Check::Check`
  and raises the assignment event. Assignment stores the new value, runs
  `Check::Test` and raises the assignment event. Conversion to `T` raises the
  return event and yields the value.
- The initialisation flag: converting an uninitialised `CheckedReturn` raises
  the return event over an unset value. The warning that should accompany that
  case is a left-open TODO — nothing is reported today.
- A failed check is likewise not acted on: `ReturnCheckBase::Check` leaves the
  reaction a TODO. The check surface exists; enforcement does not yet.

## The check protocol

Return checks are instance-based, unlike parameter checks: the static entry
points `Check`, `Init` and `Test` take a `ReturnCheckBase` instance whose
virtual hooks a derived check overrides. `NoReturnCheck` — the default — passes
every value. See `checks/returncheck.md`.

## Assumptions of callers

- A parent frame exists: the function is called, not running at the top of the
  stack.
- `T` is default-constructible and assignable.