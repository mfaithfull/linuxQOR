# CheckedParam contract

A parameter value that registers itself with the call at a declared index and
defers its check until every argument exists.

## What it is

`CheckedParam<Index, T, Check>` derives from `ParamRegister` and stores a `T`
value declared at index `Index`. Construction registers the stored value's
address with the current frame's call context under that index, then queues
`Check::Check` on the calling context instead of running it. The default check is
`NoCheck`, and a `NoCheck` parameter is not queued at all: registration with no
verdict, and no work deferred.

The index is part of the type, so `CheckedParam<T>` no longer names a parameter
and `CheckedParam<Index, T, Check>` is the only form.

## The surface

- Implicit conversion to `T`, address-of and member-access operators recover the
  stored value, so a checked parameter can stand in for the plain parameter at
  the call site.
- The check runs once per call, on the value as passed. The stored value is not
  re-checked on later mutation: checking is an entry event, not an invariant.

## When the check runs

The queue is flushed by `CallContext::CallMade`, which the callee's
`FunctionContext` raises when the callee body is entered. By then every argument
temporary has been constructed and is still alive, so a check can read the
parameters declared beside it. Two consequences for callers:

- A check that throws propagates out of the call, through the callee's context
  construction, and unwinds normally.
- A callee with no `qor_pp_fcontext`/`qor_pp_ofcontext`, or one whose parent
  context is locked at entry, never raises `CallMade`: its parameter checks are
  queued and never run. Instrumented callees are a requirement, not a default.

## The check protocol

`Check::Check(value)` is a static, single-argument entry point; `NoCheck`
provides the do-nothing template that accepts any type. A custom check supplies
its own static `Check`. The protocol differs from the return-check protocol,
which is instance-based — see `checks/returncheck.md`.

The check is reached through a private static thunk, one per instantiation, that
casts the queued object back to `CheckedParam<Index, T, Check>` and passes its
stored value. The queue therefore carries no type information, and the check
sees the same protocol as before.

A check that reads *other* parameters reaches the owning context through
`FunctionContextLock::ParentCallContextPtr()` — the caller's context, where the
parameters were registered. That is one level of nesting, the same limit the
mechanism has always had: a check two frames deep reads the wrong context.

## Assumptions of callers

- `T` is copy-constructible: the constructor argument is copied into the stored
  value, whose address is what gets registered.
- `Index` is unique among the parameters of one call and is not negative; the
  call context reports both at registration.
- The type is used as an argument expression, so the registration lands in the
  calling frame's call context.