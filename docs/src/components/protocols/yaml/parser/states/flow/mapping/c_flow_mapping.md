# c_flow_mapping

One `c-flow-mapping(n,c)` production: the `{` collection frame.

## Contract

- The frame machinery (open brace, entries child, `}` close probe,
  attach) is inherited from `FlowCollectionFrameBase`; this class
  supplies the entries child.
- The entries child is `ns-s-flow-map-entries` in the grammar's inner
  context: FLOW-KEY for the key contexts, FLOW-IN otherwise.
- The completed `Mapping` attaches through the env's pending property
  (D8) onto the slot the parent pushed; the slot is not popped (D4).
