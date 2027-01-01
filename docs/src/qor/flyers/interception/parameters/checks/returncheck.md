# ReturnCheckBase and NoReturnCheck contract

The check protocol for return values.

## What it is

`ReturnCheckBase<TValue>` is the base every return check derives from. It
defines the static entry points `CheckedReturn` calls — `Check` and `Init` —
and the virtual hooks they dispatch to: `Test`, the verdict on a value, and
`DefaultInit`, the chance to seed the stored value. `NoReturnCheck<TValue>` is
the default: its `Test` passes every value.

## The contract

- The static entry points take a `ReturnCheckBase*` instance and dispatch
  virtually, so a derived check overrides hooks without changing the call
  sites.
- `Test` returning false is the signal that a value failed its check.
  `ReturnCheckBase::Check` leaves the reaction a TODO: a failed return check is
  not currently reported. The protocol exists; enforcement is left open.
- `DefaultInit` runs on the default-construction path of `CheckedReturn`.
- The base `Test` returns false and the base `DefaultInit` does nothing: a
  derived check must override `Test` to pass values, which is the minimum
  `NoReturnCheck` shows.

## Assumptions of callers

- Checks are used through `CheckedReturn`'s static calls; the instance pointer
  is never null, because `CheckedReturn` constructs a local check instance.