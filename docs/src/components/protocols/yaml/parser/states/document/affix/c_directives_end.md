# c_directives_end

The `c-directives-end` terminal: the `---` token.

## Contract

- Uses the env's strict marker probe: three `-` plus ws/b-char/EOS
  lookahead; a fourth `-` is not a marker.
- A confirmed marker consumes exactly three code points.
- A front that is selectable but not a marker latches (D7); an
  underivable front waits for more data.
