# c_double_quoted

One `c-double-quoted(n,c)` production: the open `"`, the `nb-double-text`
body, the closing `"`.

## Contract

- The wrapper machinery (open quote, body child, close probe, attach) is
  inherited from `QuotedScalarBase`; this class supplies the body child:
  `nb-double-one-line` for the key contexts, `nb-double-multi-line`
  otherwise.
- The accumulated text becomes a string node applied through the env's
  pending property (anchor/tag, D8) onto the slot the parent pushed; the
  slot is not popped (D4).
- An unclosed scalar at end-of-stream latches a grammar error (D7).
