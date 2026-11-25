# c_flow_mapping

One `c-flow-mapping(n,c)` production: the `{` collection frame.

## Contract

- The frame machinery (open brace, entries child, `}` close probe,
  attach) is inherited from `FlowCollectionFrameBase`; this class
  supplies the entries child.
- The entries child is `ns-s-flow-map-entries` in the grammar's inner
  context: FLOW-KEY for the key contexts, FLOW-IN otherwise.
- The frame pops its own open-container entry, then the completed
  `Mapping` attaches through the env's pending property (D8) onto the
  parent's open container, which is not popped (D4).
