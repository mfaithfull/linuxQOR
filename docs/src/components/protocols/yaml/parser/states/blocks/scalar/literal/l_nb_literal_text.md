# l_nb_literal_text

One `l-nb-literal-text(n)` production: one literal block-scalar line
plus its leading blank lines.

## Contract

- Every complete blank line of at most n spaces
  (l-empty(n,BLOCK-IN)*) contributes one line feed to the text.
- s-indent(n) is provable as one unit and requires an nb-char at the
  content indent.
- nb-char+: every following non-break code point enters the text
  verbatim; the break that ends the line is not consumed.
