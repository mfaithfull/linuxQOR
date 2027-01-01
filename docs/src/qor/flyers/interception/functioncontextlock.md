# FunctionContextLock contract

The RAII guard the interception machinery uses to operate on a frame without
reporting itself as a call.

## What it is

A scope-bound guard: on construction it takes the thread's current
`FunctionContext`, locks it with the re-entrancy counter, and caches the frame's
`CallContext` and the parent frame's `CallContext`. On destruction it unlocks.
This is not thread synchronisation — it is a per-thread recursion limit that
lets the interception machinery touch call contexts while the frame suppresses
call notifications.

## The contract

- `CallContextPtr()` returns the current frame's call context: where parameters
  registered by this thread's machinery land.
- `ParentCallContextPtr()` returns the parent frame's call context: where return
  values and return events land — the caller's observation point.
- `Level()` returns the re-entrancy count after the lock was taken.
- When the thread has no current function context, the guard holds nothing:
  both pointers stay null and `Level()` keeps its sentinel. Callers
  dereference the pointers without checking, so the guard is only meaningful
  inside an instrumented function.
- The guard is non-copyable.

## Assumptions of callers

- Constructed only inside an instrumented function where the machinery needs
  the frame's call contexts.
- The dynamic cast from `ICallContext*` to `CallContext*` assumes the frame's
  call context is a `CallContext`; `FunctionContext` is the only implementation
  in the tree, so the cast succeeds there.