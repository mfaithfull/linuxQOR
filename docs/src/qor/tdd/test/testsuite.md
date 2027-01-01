# TestSuite contract

`testsuite.h` provides the suite mixin and the low-level assertion helpers that throw
`qor::test::failure`. It is the layer beneath the author-facing macros of `testmacros.h`:
macros add source location and stringised expression text, these helpers do the checking.

## The suite mixin

- `Test<Suite, Case>` virtually inherits `Suite`. A suite is a plain type whose members
  are the shared state and helpers of its cases; the case struct built by
  `qor_pp_test_suite_case` inherits `Test<_Suite, _Case>` so its constructor body sees the
  suite's members. Virtual inheritance keeps the suite subobject unique if a case is ever
  multiply derived. The second template parameter exists for naming only and is unused in
  the derivation.

## Assertion helpers

Every helper takes optional location (`at`) and expression-text (`expr`) arguments,
defaulting to empty, and throws `failure` when the condition it checks is violated:

- `equal(e, a)` fails when `e != a`. There are three overloads: a generic one comparing
  with `!=`, a `const char*` one comparing as strings, and a `double` one comparing with
  a relative tolerance — the difference must not exceed machine epsilon scaled by the
  larger magnitude, with a floor of 1.0 so near-zero values are compared exactly.
- `unequal(e, a)` is the exact complement of `equal`, including the double tolerance
  rule.
- `check(b)` fails when `b` is false.
- `fail(expr)` streams the argument into a message and throws it immediately; it is the
  unconditional-failure helper.

## Guarantees and assumptions

- The helpers are inline and stateless; they record nothing themselves. Failure signalling
  is solely by throwing `failure`, which the test factory catches and reports.
- The generic `equal`/`unequal` assume the operands are inequality-comparable; the
  `const char*` overloads exist because C-string pointers would otherwise compare as
  addresses rather than content.
- The floating-point comparison is deliberately relative, not absolute: the tolerance
  scales with magnitude, so the same helper works across the whole representable range.