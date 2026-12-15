# testfailurereporting.cpp contract

The forwarding implementation of `ITestFailureReporting`: the proxy that
routes a test-failure report to the installed implementation when there is
one, and writes it to the console when there is not.

## The forwarding rule

- The reporting method first checks whether an implementation is installed
  through `TestFailureImpl()`. If one is, the report is forwarded to it
  virtually. If not, the fallback writes a line prefixed with "Test failure:"
  and the message to standard output.
- Like the assertion face, the test-failure fallback never throws or
  terminates: a test failure with no implementation installed is reported and
  execution continues.

## The registration seam

- `TestFailureImpl()` returns a reference to a function-local static pointer,
  process-global and created on first use. The error library assigns its
  implementation through this reference when its module is first touched.
- Nothing in this library installs an implementation; it provides the seam and
  the console fallback only.

## Assumptions

- The installed implementation must override the method it can receive; an
  un-overridden method recurses through the base forwarding, as recorded in
  `itestfailurereporting.md`.
- Installation is a plain pointer assignment, not synchronised against
  concurrent reporting.

## Relationship to the family

Same shape as `errorreporting.md` and `assertionfailurereporting.md`; the
interface contract is in `itestfailurereporting.md`.