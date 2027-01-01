# exceptions/exceptionwrapper.h contract

The concrete `ExceptionHolder` for a stored exception object: the wrapper keeps a copy of the
exception the test configured and `rethrow()` throws it.

## Guarantees

- The exception is copied at configuration time (`Throw(ex)` passes by value), so the thrown
  object is independent of whatever the test did afterwards.
- `rethrow()` throws the stored copy by value: a call handled repeatedly throws the same
  exception type every time, and catching is by the configured type.