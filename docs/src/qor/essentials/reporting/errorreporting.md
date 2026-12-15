# errorreporting.cpp contract

The forwarding implementation of `IErrorReporting`: the proxy that routes a
report to the installed implementation when there is one, and answers with a
built-in fallback when there is not. This is the mechanism that lets low-level
libraries report errors without linking the error library.

## The forwarding rule

- Every severity method first checks whether an implementation is installed
  through `ErrorImpl()`. If one is, the report is forwarded to it
  virtually. If not, the fallback below runs.
- The fallback escalates with severity:
  - note and warning are written to standard output and nothing else happens.
  - continuable and serious are written to standard output and then raise a
    logic error carrying the message, so a caller that ignores the report
    still cannot proceed silently past a serious condition.
  - fatal is written to standard output, flushed, and terminates the process.
- The fallback is what makes the library usable standalone: with no error
  library loaded, reports still surface, and the severe ones still stop
  execution.

## The registration seam

- `ErrorImpl()` returns a reference to a function-local static pointer, so the
  installed implementation is process-global and created on first use. The
  error library assigns its implementation through this reference when its own
  module is first touched.
- Nothing in this library installs an implementation; it only provides the
  seam and the fallback. A consumer that wants routing through the error
  library must load it; a consumer that does not gets the fallback.

## Assumptions

- The installed implementation must override the methods it can receive; an
  un-overridden method recurses through the base forwarding, as recorded in
  `ierrorreporting.md`.
- Installation is a plain pointer assignment and is not synchronised against
  concurrent reporting.
- The fallback writes to standard output, so a library that reports through
  this proxy produces console output when no implementation is installed.
  Callers that need reports routed elsewhere must install an implementation.

## Relationship to the family

The assertion and test-failure counterparts follow the same shape with a
single method each and a console fallback; see `assertionfailurereporting.md`
and `testfailurereporting.md`. The interface contracts are recorded in
`ierrorreporting.md` and its siblings.