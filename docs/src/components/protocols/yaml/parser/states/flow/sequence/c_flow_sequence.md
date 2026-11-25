# c_flow_sequence

One `c-flow-sequence(n,c)` production: the `[` collection frame.

## Contract

- The frame machinery (open bracket, entries child, `]` close probe,
  attach) is inherited from `FlowCollectionFrameBase`; this class
  supplies the entries child: `in-flow`.
- The frame pops its own open-container entry, then the completed
  `Sequence` attaches through the env's pending property (D8) onto the
  parent's open container, which is not popped (D4).
