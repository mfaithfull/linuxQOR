# FlyStrapBase contract

The chain node of the interception advice: the point-cut base that straps hang
from, and the base of the installed call interceptor.

## What it is

`FlyStrapBase` is a node in a thread-local, append-only chain of advice straps.
It derives from `tflink<FlyStrapBase*>`, so each node points at the strap
appended after it. In AOP terms it is approximately a point cut: a position on
the call stack where advice can join. `CallInterceptor` is
`Flyer<CallInterceptor, FlyStrapBase>`, so the installed interceptor is itself
the head of the chain.

## The chain

- `StrapOn(strap)` appends a strap to the chain, bracketed by the virtual
  hooks `BeforeStrapOn` and `AfterStrapOn`, which are no-ops by default.
  Appending is the only way to join the chain.
- `Next<TFSDerived>(dummy)` returns the next strap cast to the requested type,
  or the supplied dummy — null by default — when the chain ends. Callers walk
  the chain with `FlyStrap*`.
- The chain is append-only and non-owning: it holds pointers, never destroys a
  strap, and offers no detach operation. `UnStrap` is a virtual notification
  hook, not a removal. A strap must outlive its position in the chain; the call
  interceptor tears the chain down with `UnStrap` as it is destroyed.

## Activation notifications

- `OnActivate`, `OnDeactivate` and `OnReactivate` are virtual no-ops by
  default. They are the notifications a chain head receives when it becomes
  current, is displaced by another interceptor, and is restored. The call
  interceptor drives them through the displaced entry it holds from its own
  `Push()`.

## Copying

- Copy construction re-initialises the node as its own chain head; it does not
  copy the chain. Copy assignment is deleted.

## Assumptions of callers

- A strap appended to the chain must remain alive while it is reachable; the
  chain neither owns nor removes it.
- `Next` casts the stored pointer without a check, so the stored strap must
  actually be of the requested type.