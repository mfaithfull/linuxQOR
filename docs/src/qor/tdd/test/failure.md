# Failure contract

`failure` is the exception type the test framework throws to signal an assertion failure.
It is deliberately not derived from `std::exception`; it exists solely as the framework's
own failure channel, which the factory catches by type before any generic handler.

## Message construction

- The plain constructor takes location and expression text and stores their concatenation.
- The comparison constructor takes expected and actual values plus location and expression
  text, and appends type-annotated value detail — the demangled expected and actual types
  with their values — but only when both types support streaming to an ostream, decided at
  compile time by `detail::has_cout_support` and rendered by `detail::extra_information`.
  Types without stream support yield a location/expression-only message rather than a
  compile error.
- `what()` returns the stored message. The destructor and `what()` are virtual so the type
  remains usable as a base for framework-internal variants.

## Guarantees and assumptions

- The message is formatted once, at throw time, and is immutable afterwards; reporters
  read it verbatim.
- The type assumes the stream-support probe and the extra-information helper are
  available, both supplied by the `detail/` headers, and assumes the demangling facility
  from the platform compiler headers.
- Throwing is the only signalling mechanism: helpers throw this type, the factory catches
  it, and anything that escapes as another type is reported as an unknown exception.