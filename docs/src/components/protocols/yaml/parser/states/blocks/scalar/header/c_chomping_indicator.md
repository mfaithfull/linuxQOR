# c_chomping_indicator

One `c-chomping-indicator` production: the header's chomp indicator.

## Contract

- CLIP matches empty and consumes nothing.
- STRIP consumes `-` and KEEP consumes `+`; the wrong indicator is a
  grammar error.
- The mode is recorded in the env's block-scalar state for the content
  productions.
