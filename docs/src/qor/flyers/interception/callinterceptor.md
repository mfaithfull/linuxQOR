# CallInterceptor contract

The flyer that owns the interception chain: the head of the strap chain and the
single point through which call events reach advice.

## What it is

`CallInterceptor` is `Flyer<CallInterceptor, FlyStrapBase>`. It registers
itself in the thread's flyer map under `CallInterceptorGUID` and, because its
base is `FlyStrapBase`, it is itself the head of the advice chain. Its GUID and
its `ref_of` — a `FlyerRef` — are specialised in this header, so
`new_ref<CallInterceptor>()` is a flyer-map lookup of the installed
interceptor, never a construction.

## Installation

- Construction pushes this interceptor, displacing whatever was current. The
  displaced instance, if any, is notified `OnDeactivate()`; this instance is
  notified `OnActivate()`.
- Destruction notifies the head strap `UnStrap()`, notifies the displaced
  instance, if any, `OnReactivate()`, and pops, restoring the displaced
  interceptor.
- Net effect: interceptors nest as a stack. The newest is current; the
  displaced one is deactivated but kept; unwinding reactivates it.

## Event forwarding

The interceptor is the recipient of the four call events a `CallContext`
raises:

- `CallMade(call, function)` forwards to the head strap's `CallPre`.
- `OnReturnAssignment(call)` forwards to the head strap's
  `CallOnReturnAssignment`.
- `OnReturn(call)` forwards to the head strap's `OnReturn`.
- `CallCompleted(call)` forwards to the head strap's `CallPost`.

Forwarding finds the head with `Next` and does nothing when no strap is
attached. The forwarded events' verdicts are not consumed: the surface is
observational, straps advise rather than gate.

## Identity

- `CallInterceptorGUID` is declared here, and the `guid_of`/`ref_of`
  specialisations live in this header, so every consumer resolves the same
  identity and the same weak, thread-confined reference.

## Assumptions of callers

- Derived interceptors override the event methods to add behaviour; the base
  forwarding is the default behaviour.
- The interceptor is a stack object: its registration lives exactly as long as
  its scope, per the flyer rule.