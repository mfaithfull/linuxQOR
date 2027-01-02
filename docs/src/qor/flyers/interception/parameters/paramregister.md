# ParamRegister contract

The mixin that lands a value in the current frame's call context.

## What it is

`ParamRegister` is a struct whose templated constructor takes a declared index
and a pointer to a value, and registers it: it takes a `FunctionContextLock` on
the thread's current function context and calls `Register` on that frame's
`CallContext` with the index and the pointee. Registration captures the address,
not a copy — the value stays where the caller put it. The constructor has one
purpose: registration. Deferring a check is `CheckedParam`'s business.

## The contract

- The registration goes to the `CallContext` of the frame that is current when
  the constructor runs. For an argument expression evaluated in the caller's
  frame, that is the caller's call context — the observation point for the call
  the arguments belong to.
- The declared index travels with the value, so a parameter is found by the index
  it was declared at, not by the order arguments happened to be evaluated in.
- The `FunctionContextLock` keeps the machinery from reporting itself as a call
  event while it operates: the frame's lock suppresses notifications for the
  duration of the registration.
- Validity belongs to `CallContext`: a negative index or one already registered
  in that context raises `std::logic_error` at registration. There is no
  capacity, no drop, and no silent failure to inherit.

## Assumptions of callers

- A function context exists on the thread. `CallContextPtr()` is dereferenced
  without a null check, so use outside an instrumented function is a caller
  error.
- The pointee outlives the registration's reads.