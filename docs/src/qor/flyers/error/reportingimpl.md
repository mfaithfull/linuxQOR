# ReportingImpl contract

The error module's installed reporting implementation: the bridge from
the tree-wide reporting interfaces into the error raise path.

## What it is

`ReportingImpl` implements the error, assertion-failure and test-failure
reporting interfaces from one object. Each severity method raises the
matching error through the module's free functions; assertion and test
failures both raise as serious errors.

## Contract

- The methods are pure forwarding: no formatting, no metadata, no
  filtering — the message passes through to the raise path unchanged.
- Every method the interfaces can deliver is overridden, so a report
  never recurses back through the installed implementation.
- The object is installed process-globally by the module's `ThisModule()`
  and must outlive every report that reaches it; it is a process-lifetime
  static.

## Assumptions of callers

- Reports reach this implementation only after the error module has been
  touched; reports issued before installation use the reporting
  library's fallback.
- Raising a fatal report through the interface ends the process like any
  other fatal raise — the adapter does not soften the ladder.