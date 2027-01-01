# CheckedParam contract

A parameter value that registers itself with the call and optionally checks
itself.

## What it is

`CheckedParam<T, Check>` derives from `ParamRegister` and stores a `T` value.
Construction registers the stored value's address with the current frame's call
context, then runs `Check::Check` on the value. The default check is `NoCheck`:
registration with no verdict.

## The surface

- Implicit conversion to `T`, address-of and member-access operators recover the
  stored value, so a checked parameter can stand in for the plain parameter at
  the call site.
- The check runs once, at construction, on the value as passed. The stored
  value is not re-checked on later mutation: checking is an entry event, not an
  invariant.

## The check protocol

`Check::Check(value)` is a static, single-argument entry point; `NoCheck`
provides the do-nothing template that accepts any type. A custom check supplies
its own static `Check`. The protocol differs from the return-check protocol,
which is instance-based — see `checks/returncheck.md`.

## Assumptions of callers

- `T` is copy-constructible: the constructor argument is copied into the stored
  value, whose address is what gets registered.
- The type is used as an argument expression, so the registration lands in the
  calling frame's call context.