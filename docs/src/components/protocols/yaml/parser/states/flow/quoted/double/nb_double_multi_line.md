# nb_double_multi_line

State for the multi-line branch of `nb-ns-double(n,c)`: the first line
of a double-quoted scalar that may continue on following lines.

## Contract

- Consumes the in-line double-quoted run (escapes decoded into the
  accumulator), then either ends the text at trailing inline white or
  hands the fold to `s-double-next-line`.
- The break decision is a bounded lookahead (flow break at column `n`);
  no committed input is ever re-examined.
- On completion the text accumulator holds the scalar text up to the
  fold point; the closing quote is the caller's.
