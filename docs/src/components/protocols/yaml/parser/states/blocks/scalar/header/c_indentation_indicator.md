# c_indentation_indicator

One `c-indentation-indicator` production: the header's indent digit.

## Contract

- Consumes one digit [x31-x39] and records it in the env's
  block-scalar state as the explicit content indent.
- Any other char is a grammar error.
