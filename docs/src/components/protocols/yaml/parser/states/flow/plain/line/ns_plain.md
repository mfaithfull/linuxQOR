# ns_plain

State for the `ns-plain(n,c)` production: a complete plain scalar.

## Contract

- Dispatches by context: key contexts take the one-line form, other
  contexts the multi-line form; the body is accumulated in a local
  buffer.
- On completion resolves the text against the core schema
  (null/true/false/int/float, else string), records the `plain` scalar
  style on the value, and attaches it to the innermost open container,
  applying the env's pending anchor/tag; the container is not popped.
- The state never emits partial values: attachment happens exactly once,
  after the body is complete.
