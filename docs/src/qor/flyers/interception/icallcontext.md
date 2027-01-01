# ICallContext contract

The abstract seam for a call context.

## What it is

`ICallContext` declares the four call events — `CallMade(IFunctionContext*)`,
`CallCompleted()`, `OnReturnAssignment()` and `OnReturn()` — as pure virtuals.
It is the type `IFunctionContext::GetCallContext()` returns, so interception
machinery can raise call events without seeing the concrete `CallContext`
storage.

## The contract

- The interface fixes the event vocabulary only; implementations own how each
  event is delivered.
- `CallMade` receives the callee's function context; the other three take no
  arguments, because the implementing context already knows which call it
  belongs to.

## Assumptions of callers

- The forward declaration of `IFunctionContext` is guarded so this header and
  `ifunctioncontext.h` can be included in either order within one translation
  unit.