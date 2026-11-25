# nb_single_one_line

State for the one-line form of the single-quoted text: the whole
`nb-ns-single` run fits on one line.

## Contract

- Consumes the complete in-line single-quoted run into the accumulator
  and stops before the closing quote.
- The run cannot cross a line break: a break inside the scalar belongs
  to the caller's multi-line path.
- A partial run at the buffer edge returns MORE_DATA and resumes where
  it stopped.
