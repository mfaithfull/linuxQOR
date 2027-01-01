# Subject base contract

`base.h` defines `qor::assert::subject::Base`, the shared state carrier for every subject
and proposition mixin.

## What it holds

A subject knows where its assertion was written and whether a violation must stop the run:

- source file and line of the `qor_pp_assert_that` / `qor_pp_expect_that` site,
- the fail-on-error flag captured by the macro.

All three are exposed through protected accessors (`getFile`, `getLine`, `getFailOnError`)
so propositions can build a `FailMessage` with the correct location and severity.

## Design commitments

- `Base` is inherited **virtually** by subjects that also multiply-inherit proposition
  mixins. The diamond of mixin → `Base` collapses to one shared instance, so the location
  data a proposition reads is exactly the data the macro recorded. Any subject that drops
  the virtual inheritance breaks this guarantee.
- The state is immutable after construction: a subject never mutates its file, line or
  fail-on-error flag.
- `Base` carries no value data. Each subject stores its own asserted value and exposes it
  to mixins through a `getValue()` override; `Base` only supplies context.

## Assumptions of callers

- The file and line strings come from `__FILE__`/`__LINE__` at the macro site and are
  expected to outlive the subject; they are stored as pointers, not copies.