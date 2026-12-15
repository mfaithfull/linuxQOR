# ITestFailureReporting contract

The reporting interface for test failures, one face of the reporting trio that
lets low-level libraries report without depending on the error library.

## The contract

- The interface declares a single reporting method, `TestFailure`, taking a
  message.
- `TestFailureImpl()` returns a reference to the process-global pointer
  holding the installed implementation. An implementation is installed by
  assigning through this reference; the error library installs its
  implementation here alongside the error and assertion-failure
  implementations. Until something is installed, the pointer is null and
  reporting falls back to the console, as recorded in
  `testfailurereporting.md`.
- The interface is exported by the reporting library, so consumers never link
  the error library to report a test failure.

## What an installed implementation must do

- As with the other faces, the interface method forwards through the installed
  implementation, so an implementation must override the method it can receive
  or the call recurses. The error library's implementation overrides all three
  faces.

## Relationship to the family

Siblings: `ierrorreporting.md` (the severity ladder) and
`iassertionfailurereporting.md` (assertion failures). All three are installed
together by the error library from one implementation object, and all three
follow the same proxy-and-fallback shape.