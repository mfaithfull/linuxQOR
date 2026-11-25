# c_ns_alias_node

One `c-ns-alias-node` production: `*anchor`.

## Contract

- Requires the `*` indicator; the name token is read through the env's
  `ReadAlias`, which resolves the anchor against the pending anchors.
- An unknown anchor resolves to null and is a grammar error.
- Spec aliasing: the SAME model node object attaches to the innermost
  open container; the container is not popped (D4/D8).
- End-of-stream before the name completes latches a grammar error (D7).
