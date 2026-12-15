# reference_count contract

A reference counter in namespace `qor::qb`, vendored from HarfBuzz.
`reference_count_t` wraps an atomic integer: `init` starts the count
(default one), `inc`/`dec` adjust it atomically, `fini` poisons the
count with a dead sentinel, and `is_inert`/`is_valid` classify zero and
positive counts.

## Contract

- A live object has a positive count. Zero means inert — a never-referenced
  singleton that must not be destroyed. A poisoned (negative sentinel)
  count means the object has been finalised.
- There is no built-in destruction protocol: the code that watches the
  count reaching zero is responsible for running teardown and freeing
  the object.
- The count is manipulated atomically, but ordering beyond the atomic
  operations themselves is the caller's responsibility; objects using
  this header must supply their own publication discipline.

Provenance: HarfBuzz-derived, namespace changed to `qor::qb`.