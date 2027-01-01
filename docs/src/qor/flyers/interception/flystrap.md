# FlyStrap contract

The advice object that hangs from the interception chain and receives the call
events.

## What it is

`FlyStrap` derives from `FlyStrapBase` and adds the event surface that
interception delivers to advice. Each event arrives as a pair: a condition hook
and an advice hook. `PreCondition`/`Pre` cover the call being made,
`OnAssignmentCondition`/`OnReturnAssignment` cover the return being assigned,
`PostCondition`/`Post` cover the call completing, and `OnReturn` covers the
return moment. `OnReturn` has no condition companion; it is pure advice.

## Defaults

- The advice hooks (`Pre`, `Post`, `OnReturnAssignment`, `OnReturn`) return
  true: advice passes by default.
- The condition hooks (`PreCondition`, `OnAssignmentCondition`,
  `PostCondition`) return false: a condition holds only when a derived strap
  says so.

## Attachment

- `Strap<T>()` looks up flyer type `T` in the current thread's flyer map. When
  an instance is installed and resolves to a `FlyStrapBase*`, the strap
  attaches to it with `StrapOn(this)`. When no instance of `T` is installed,
  the strap silently attaches to nothing: attachment is opt-in per thread,
  matching the flyer discipline.
- The constructor taking a `FlyStrapBase*` join point attaches immediately when
  the pointer is non-null.

## Chain delivery

- `CallPre`, `CallOnReturnAssignment` and `CallPost` are the chain entry points
  the installed interceptor forwards events to. Each evaluates this strap's
  hooks and passes the event on to the next strap, so every strap in the chain
  sees every event. The interceptor does not consume the verdicts these return,
  so the surface is advisory: straps observe and advise, they do not gate the
  call.

## Copying

- Copy construction re-initialises the strap as an unattached node; it does not
  copy the chain or re-attach. Copy assignment is deleted.

## Assumptions of callers

- `Strap<T>()` requires `guid_of<T>` and `ref_of<T>` specialised for the flyer
  type, and the flyer must be installed on this thread for attachment to
  happen.
- A strap must outlive the chain it joined; the chain holds pointers and never
  removes a strap.