# HasCoutSupport contract

`has_cout_support` is a compile-time probe answering one question: can a value of type `T`
be streamed into a stream of type `streamtype` with `operator<<`?

## Mechanism and contract

- It uses the classic overload-resolution trick: a `check` overload preferred for
  well-formed expressions and a lower-ranked one selected when the expression is
  ill-formed, distinguished by return size. The result is exposed as `has_cout_support<...>::value`,
  a constant bool usable in template arguments and SFINAE contexts.
- The probe is evaluated on an expression formed from a declared stream reference and a
  declared value of the probed type; neither is ever used at run time, and no object of
  either type is constructed by the probe.
- The failure mode it exists to prevent: the failure-message builder appends expected and
  actual values only when this probe is true, so a type without stream support produces a
  message without value detail instead of failing to compile.

## Guarantees and assumptions

- The probe assumes the expressions it forms are only checked for well-formedness, never
  evaluated, so side effects in `operator<<` are irrelevant.
- It is an internal detail of the test framework (`detail/` namespace) and is not part of
  any author-facing surface.