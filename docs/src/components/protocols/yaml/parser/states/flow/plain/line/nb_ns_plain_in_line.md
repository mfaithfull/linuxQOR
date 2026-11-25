# nb_ns_plain_in_line

State for the `nb-ns-plain-in-line(c)` production: the plain-character
run within one line.

## Contract

- Consumes plain characters and inline white for the context `c` into
  the accumulator, stopping at a flow indicator, `: ` / ` #` boundary,
  line break or end of input.
- Tracks whether the run ended on an ns-char (the shared `prevNs` flag)
  so callers can decide whether a following `:` or `#` is adjacent.
- A partial run at the buffer edge returns MORE_DATA and resumes where
  it stopped.
