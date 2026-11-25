# c_single_quoted

One `c-single-quoted(n,c)` production: the open `'`, the `nb-single-text`
body, the closing `'`.

## Contract

- The wrapper machinery (open quote, body child, close probe, attach) is
  inherited from `QuotedScalarBase`; this class supplies the body child:
  `nb-single-one-line` for the key contexts, `nb-single-multi-line`
  otherwise.
- The accumulated text becomes a string node recording the `single`
  scalar style, applied through the env's pending property (anchor/tag,
  D8) onto the innermost open container; the container is not popped
  (D4).
- An unclosed scalar at end-of-stream latches a grammar error (D7).
