# e_scalar

State for the `e-scalar` production: the empty scalar.

## Contract

- Consumes no input and attaches a null scalar to the innermost open
  container (applying the env's pending anchor/tag); the container is
  not popped.
- Succeeds exactly once per entry: the attachment happens on the first
  handler run.
