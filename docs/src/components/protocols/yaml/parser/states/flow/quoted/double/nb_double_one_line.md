# nb_double_one_line

State for the one-line form of the double-quoted text: the whole
`nb-ns-double` run fits on one line.

## Contract

- Consumes the complete in-line double-quoted run, decoding escapes into
  the accumulator, and stops before the closing quote.
- The run cannot cross a line break: a break inside the scalar is left
  for the caller's multi-line path or is a grammar error there.
- A partial run at the buffer edge returns MORE_DATA and resumes where
  it stopped.
