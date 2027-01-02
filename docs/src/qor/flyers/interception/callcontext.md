# CallContext contract

The observation point of a call: where parameter and return registrations land,
where deferred parameter checks are run, and where call events are raised from.

## What it is

`CallContext` implements `ICallContext` and carries the interception state of a
call: the parameters registered for it keyed by declared index, a single
return-value slot, and the parameter checks waiting to run. Every
`FunctionContext` owns one, and the context is the object handed to interceptors
as `CallContext*`.

## Registrations

- `Register(int index, T&)` captures the parameter's address in a `ParameterPass`
  and forwards it, with the declared index, to `OutOfLineRegistration` — the
  single point that validates and stores. A negative index, or an index already
  present in this context, raises `std::logic_error` where the registration
  happens: a collision is a caller error, reported, not inherited. There is no
  capacity limit and nothing is silently dropped; any index `>= 0` is accepted.
- `RegisterReturn(T&)` stores the return-value slot, overwriting any previous
  return registration. The return path never touches parameters.
- `Parameters()` returns `const std::map<int, ParameterBase>&` keyed by declared
  index, so a read names the parameter it means rather than a slot; readers use
  `find`. `ReturnValue()` exposes the return slot as `ParameterBase*`.
- A `ParameterPass` captures the address at construction; its typed accessor
  recovers the referenced parameter from the stored pointer. Copies carry only
  the pointer. The pointee must remain valid while the registration is read.

## Deferred checks

- `QueueCheck(pCheckable, pRun)` records an object and a type-erased entry point
  on the context of the call the arguments belong to. One entry per queued check;
  the entry point is a per-instantiation static thunk, so the queue holds no
  template knowledge.
- `CallMade` runs the queued checks at its top, before the interceptor lookup and
  forwarding: no interceptor observes a call whose parameter checks have not run.
  The queue is emptied as it is run, so a check that throws leaves nothing behind
  and is never retried against a later call on the same context.
- Deferral is what makes a check that reads *other* parameters sound. At
  construction only the parameters declared so far are registered; by `CallMade`
  every argument exists. The queue holds pointers into the argument temporaries,
  which are alive for the whole call — a flush after the call would dangle.
- A context with no deferral point never runs what it queued: a callee without
  `qor_pp_fcontext`/`qor_pp_ofcontext`, or one whose parent context is locked at
  entry, gets no `CallMade`.

## Events

- The four event methods — `CallMade`, `CallCompleted`, `OnReturnAssignment`
  and `OnReturn` — look up the installed `CallInterceptor` on this thread with
  `new_ref` and forward the event with this context. If no interceptor is
  installed, the event is silently dropped: interception is opt-in per thread.
- `CallMade` carries the callee's `IFunctionContext*`; the other three take no
  arguments, because the context already knows which call it belongs to.

## Invariants

- Parameter indices are unique per context, and no index is negative; both are
  reported at registration rather than stored.
- One return-value slot per context; the latest registration wins.
- Queued checks run at most once per context, at `CallMade`, before the
  interceptor sees the call.
- The context belongs to its `FunctionContext` and lives and dies with it.

## Assumptions of callers

- The pointee of a registration outlives the reads of the context.
- `CallInterceptor`'s `guid_of`/`ref_of` specialisations are visible, so the
  lookup resolves.