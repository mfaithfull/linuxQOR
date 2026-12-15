# IErrorReporting contract

The reporting interface for errors, and the registration seam that lets a
low-level library report errors without depending on the error library.

## The contract

- The interface defines a severity ladder: note, warning, continuable,
  serious and fatal. Each takes a message. The ladder is ordered by how
  forcefully the fallback answers each level — see `errorreporting.md` for the
  forwarding behaviour.
- `ErrorImpl()` returns a reference to the process-global pointer holding the
  installed implementation. An implementation is installed by assigning
  through this reference; the error library does it when its module is first
  touched. Until something is installed, the pointer is null and reporting
  falls back.
- The interface is exported by the reporting library, so consumers link
  against `qor_reporting` and never against the error library to report.

## What an installed implementation must do

- An implementation is reached by virtual dispatch from the interface's
  forwarding methods. Because those forwarding methods call back through the
  installed implementation, an implementation that does not override a method
  it can receive will recurse: the base forwards to the implementation, the
  implementation inherits the base forwarding, and the call loops. An
  implementation must therefore override every method it might receive, which
  is what the error library's implementation does.
- Installation assigns a raw pointer to a long-lived object. The implementation
  must outlive every report that reaches it.

## What it assumes

- It assumes reporting happens after installation if the caller wants the
  installed implementation; reports issued before installation use the
  fallback. Installation is not synchronised against reporting, so a caller
  that installs while other threads report is racing the pointer write.
- The message is a string the implementation renders as it wishes; the
  interface attaches no formatting or severity metadata beyond the method
  chosen.

## Relationship to the family

This is the error face of the reporting trio. `iassertionfailurereporting.md`
and `itestfailurereporting.md` are the assertion and test-failure faces, with
the same proxy-and-fallback shape. All three are installed together by the
error library from one implementation object.