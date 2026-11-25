# c_flow_sequence

One `c-flow-sequence(n,c)` production: the `[` collection frame.

## Contract

- The frame machinery (open bracket, entries child, `]` close probe,
  attach) is inherited from `FlowCollectionFrameBase`; this class
  supplies the entries child: `in-flow`.
- The completed `Sequence` attaches through the env's pending property
  (D8) onto the slot the parent pushed; the slot is not popped (D4).
