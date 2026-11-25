# flow_collection_frame_base

Base for the `c-flow-sequence` / `c-flow-mapping` frame
(SplitFlowCollections): the open indicator, the property capture, the
container, the optional separator, the entries, the close, and the
finish.

## Contract

- The frame advances open, optional separator, entries, close and
  finish; the collection kind selects the indicators, the container,
  and the latch messages, and the leaf supplies the entries child.
- The container (a `Sequence` for a flow sequence, a `Mapping` for a
  flow mapping) is marked with the flow form and pushed on the env's
  open-container stack at open, for the whole frame: entry nodes
  attach through it (D4).
- Properties that landed in front of the open are stashed so the entry
  nodes cannot consume them (D8), and restored before the finish so
  the attach applies them to the collection node and registers its
  anchor.
- The entries are taken unless the close indicator or end-of-stream
  follows immediately; an unclosed flow at end-of-stream latches a
  grammar error (D7).
- Null-container guard: when no container was ever opened, an empty
  one is wrapped at finish, so an empty collection still finishes as
  an empty collection.
- On finish the frame pops its own open container, then attaches
  `Wrap(container)` through the parent's open container, which is not
  popped (D4).
