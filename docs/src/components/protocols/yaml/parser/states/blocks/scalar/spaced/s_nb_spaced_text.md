# s_nb_spaced_text

One `s-nb-spaced-text(n)` production: one spaced block-scalar line
(leading white kept).

## Contract

- s-indent(n) is provable as one unit (the pusher checked column n)
  and requires a white space at the content indent.
- s-white nb-char*: the rest of the line enters the text verbatim; the
  break that ends the line is not consumed.
