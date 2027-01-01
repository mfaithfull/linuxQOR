# IFunctionContext contract

The vocabulary of a frame on the thread's call stack.

## What it is

`IFunctionContext` is the abstract interface every function context implements:
frame identity (file, name, line, column, module), the call-stack link (parent
get/set, trace depth), the object context (`TypedAny`), the call-context
accessor, and the re-entrancy lock (`Lock`/`Unlock`/`Locked`).

## The contract

- `GetCallContext()` returns the frame's call context as `ICallContext*` — the
  seam through which events are raised. Consumers that need the parameter
  storage downcast to `CallContext`; `FunctionContextLock` does exactly that.
- `Lock`/`Unlock`/`Locked` are the per-thread re-entrancy guard, not thread
  synchronisation. They count how deep the interception machinery is inside
  this frame. `Locked()` is the signal the function context uses to suppress
  call notifications while the machinery is operating on the frame.
- `TypedAny()` returns the object context the frame was constructed with —
  empty for a free function, the instance for a member function.
- `TraceDepth()` reports the frame's depth in the current thread's stack; the
  outermost frame is the first level.
- `File`, `Name`, `Line` and `Column` come from the source location captured at
  construction; `Module` from the module name the frame was given.

## Assumptions of callers

- `Lock`/`Unlock` are balanced by whoever takes them; `FunctionContextLock` is
  the RAII guard that does so.
- The parent link is maintained by the thread context's registration
  operations; `SetParent` is the manual override seam.