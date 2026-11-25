# nb_ns_single_in_line

State for the `nb-ns-single-in-line` production: the run of
single-quoted characters within one line.

## Contract

- Consumes `ns-single-char` and inline white until the closing quote, a
  line break or end of input, appending the text (with `''` decoded to
  a single quote) to the accumulator.
- Never consumes the closing quote and never crosses a line break.
- A partial run at the buffer edge returns MORE_DATA and resumes where
  it stopped.
