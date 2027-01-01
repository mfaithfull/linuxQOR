# FunctionContext contract

The stack frame of an instrumented function: the object the `qor_pp_fcontext`
and `qor_pp_ofcontext` macros create.

## What it is

`FunctionContext` implements `IFunctionContext` and `IProfileReceiver`. It
captures where it was constructed (`std::source_location`), which module it
belongs to, and the object it runs on; it owns the frame's `CallContext`.
Construction registers it with the current thread's context stack; destruction
unregisters it.

## The macros

- `qor_pp_fcontext` — for free functions: creates a stack object named
  `_FContext_` from the current source location, the module name and the
  profiling/coverage flags, with an empty object context.
- `qor_pp_ofcontext` — for member functions: the same, plus `AnyObject(this)`
  as the object context.

Both expand to a stack object; instrumented code and tests reach the frame
through the name `_FContext_`.

## Lifecycle and the call stack

- Construction runs `Init()`: it locks the frame, registers itself with the
  thread context — which hands back the previous frame as the parent — sets its
  trace depth to the parent's depth plus one, and, when the parent is not
  locked and has a call context, notifies the parent's call context of
  `CallMade(this)`. It then unlocks.
- Destruction locks again, notifies the parent's call context of
  `CallCompleted()` under the same not-locked condition, unregisters from the
  thread context, and unlocks.
- The not-locked gate keeps the AOP machinery from reporting itself: while
  interception is operating on a frame (`FunctionContextLock` in scope), frame
  entry and exit are not raised as call events.

## The lock

`Lock`/`Unlock` move a per-thread re-entrancy counter; they are not thread
synchronisation. `Locked()` reports whether the machinery is inside the frame.
`Init` brackets registration with the lock, so registration itself is never
reported as a call.

## Profiling and tracing

- The frame carries a profiling object armed by the profile flag and
  implements `IProfileReceiver`. The `Profile` hook currently does nothing:
  delivery to a profile handler is left unwired.
- `Trace(bool)` sets the frame's trace flag and returns the previous setting.

## Placement

- Copy construction and assignment are deleted, and the placement-new operator
  is deleted, so the frame cannot be built by placement. It is a stack object by
  design: created at the top of a function body, destroyed when the function
  returns.

## Assumptions of callers

- One context per instrumented invocation, created at the top of the function
  body via the macros.
- The macros need `ThisModule()` visible at the expansion site, which names the
  frame's module.
- The thread context stack exists; parent and trace depth derive from its
  registration operations.