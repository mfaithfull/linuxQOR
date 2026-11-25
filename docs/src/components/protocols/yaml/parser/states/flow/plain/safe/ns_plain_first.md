# ns_plain_first

State for the `ns-plain-first(c)` production: the safe first character
of a plain scalar.

## Contract

- Accepts a non-indicator `ns-char` directly; an indicator (`?`, `:`,
  `-`) is accepted only when a bounded lookahead proves the rest of the
  line is a safe plain continuation for the context.
- Records in the shared `prevNs` flag whether the accepted start is an
  ns-char (an indicator start is not).
- Anything else is a grammar error: the caller must only enter this
  state when a plain scalar start is expected.
