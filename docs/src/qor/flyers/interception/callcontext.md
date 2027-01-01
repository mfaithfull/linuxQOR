# CallContext contract

The observation point of a call: where parameter and return registrations land,
and where call events are raised from.

## What it is

`CallContext` implements `ICallContext` and carries the interception state of a
call: a fixed-capacity array of registered parameters and a single return-value
slot. Every `FunctionContext` owns one, and the context is the object handed to
interceptors as `CallContext*`.

## Registrations

- `Register(T&)` captures the parameter's address in a `ParameterPass` and
  stores it in the next free slot. The array has a fixed capacity
  (`s_maxParams`); once full, further registrations are silently dropped —
  nothing is displaced or wrapped.
- `RegisterReturn(T&)` stores the return-value slot, overwriting any previous
  return registration.
- `Parameters()` and `ReturnValue()` expose the array and the slot as
  `ParameterBase*`.
- A `ParameterPass` captures the address at construction; its typed accessor
  recovers the referenced parameter from the stored pointer. Copies carry only
  the pointer. The pointee must remain valid while the registration is read.

## Events

- The four event methods — `CallMade`, `CallCompleted`, `OnReturnAssignment`
  and `OnReturn` — look up the installed `CallInterceptor` on this thread with
  `new_ref` and forward the event with this context. If no interceptor is
  installed, the event is silently dropped: interception is opt-in per thread.
- `CallMade` carries the callee's `IFunctionContext*`; the other three take no
  arguments, because the context already knows which call it belongs to.

## Invariants

- At most `s_maxParams` parameter registrations are retained per context.
- One return-value slot per context; the latest registration wins.
- The context belongs to its `FunctionContext` and lives and dies with it.

## Assumptions of callers

- The pointee of a registration outlives the reads of the context.
- `CallInterceptor`'s `guid_of`/`ref_of` specialisations are visible, so the
  lookup resolves.