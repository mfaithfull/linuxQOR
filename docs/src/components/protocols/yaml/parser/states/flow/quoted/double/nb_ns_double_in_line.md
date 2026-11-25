# nb_ns_double_in_line

State for the `nb-ns-double-in-line` production: the run of
double-quoted characters within one line.

## Contract

- Consumes `ns-double-char` and inline white until the closing quote, a
  line break or end of input, decoding every escape into the
  accumulator.
- Never consumes the closing quote and never crosses a line break.
- A partial character or escape at the buffer edge returns MORE_DATA and
  the run resumes where it stopped.
