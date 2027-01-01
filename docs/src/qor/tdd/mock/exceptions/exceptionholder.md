# exceptions/exceptionholder.h contract

The type-erased "throw this when the call is handled" interface behind `TCall::Throw` and
`TCall::ThrowFunc`.

## Guarantees

- `rethrow()` is the only behaviour: whatever the holder holds is thrown at call time, before
  any return value would be produced.
- `ExceptionHolder::Create<T>(ex)` is the factory for wrapping a concrete exception object;
  its definition lives in exceptionholderimpl.h and produces an `ExceptionWrapper`. The
  declaration stays here so the interface header is self-contained.

## Implementations

- `ExceptionWrapper<T>` — a stored copy thrown by value (exceptionwrapper.md).
- `ExceptionFunctor` — a callable that throws (exceptionfunctor.md).