# ns_plain_one_line

State for the `ns-plain-in-line(c)` production: one line of a plain
scalar.

## Contract

- Sequences `ns-plain-first(c)` then `nb-ns-plain-in-line(c)` into the
  shared accumulator and the shared `prevNs` flag.
- Never crosses a line break: the caller decides whether a following
  fold continues the scalar.
