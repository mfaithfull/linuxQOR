# s_nb_folded_text

One `s-nb-folded-text(n)` production: one folded block-scalar line.

## Contract

- s-indent(n) is provable as one unit (the pusher checked column n)
  and requires an ns-char at the content indent.
- ns-char nb-char*: the rest of the line enters the text verbatim; the
  break that ends the line is not consumed.
