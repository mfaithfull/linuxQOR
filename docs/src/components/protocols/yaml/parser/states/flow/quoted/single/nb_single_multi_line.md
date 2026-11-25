# nb_single_multi_line

State for the multi-line branch of `nb-ns-single(n,c)`: the first line
of a single-quoted scalar that may continue on following lines.

## Contract

- Consumes the in-line single-quoted run, then either ends the text at
  trailing inline white or hands the fold to `s-single-next-line`.
- The break decision is a bounded lookahead (flow break at column `n`);
  single-quoted scalars have no escaped-break branch.
- On completion the text accumulator holds the scalar text up to the
  fold point; the closing quote is the caller's.
