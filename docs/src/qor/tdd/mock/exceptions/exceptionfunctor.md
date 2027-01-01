# exceptions/exceptionfunctor.h contract

An `ExceptionHolder` whose exception is produced by a caller-supplied callable rather than a
stored object: `rethrow()` simply invokes the stored functor, which is expected to throw.

Used by `TCall::ThrowFunc`, so a test can make a mocked call throw a computed exception —
the functor runs at call time. The functor is stored by value, and nothing validates that it
throws: a non-throwing functor makes the handled call continue as if no exception were
configured.