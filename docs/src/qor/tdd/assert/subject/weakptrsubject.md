# WeakPtrSubject contract

`WeakPtrSubject<T>` is the subject built for `std::weak_ptr<T>` expressions.

## Propositions

Defined directly on the subject:

- `isExpired()` — the weak pointer no longer owns a reference to the pointee.
- `isNotExpired()` — the weak pointer still refers to a live pointee.

Plus `value()`: locks the weak pointer and returns a fresh subject over the pointee via
`assert_that_internal`, carrying the original fail-on-error flag, file and line. It
assumes the weak pointer is not expired — it dereferences the lock result unconditionally.

## Design commitments

- The subject does **not** inherit `Base`; it stores file, line and fail-on-error itself
  and passes them to `FailMessage` explicitly, so the fail-on-error flag reaches the
  message on every proposition.
- The weak pointer is captured by value; the pointee's liveness is judged at the moment
  each proposition runs, which is the only subject whose verdict can change between
  construction and judgment.
- `value()` extends the pointee's lifetime only for the duration of the chained
  assertion, through the locked shared pointer it holds.