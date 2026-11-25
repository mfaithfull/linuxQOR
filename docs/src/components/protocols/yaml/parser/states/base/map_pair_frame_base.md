# map_pair_frame_base

Cross-folder base owning the `Pair` reference and the map-pair creation
repeated by the flow and block map-entry classes.

## Contract

- `StartPair` creates the entry's `Pair`, records on it whether the
  entry used the explicit `?` key indicator, and appends it to the
  entry's `Mapping`. The entry state holds the pair reference for its
  lifetime.
- The pair is appended at entry time; its key and value land later
  through the open-container stack: while the mapping is the innermost
  open container, `Mapping::Append` fills the current pair's key when
  it is null and otherwise its value.
- A `Pair` is not an open container and is never pushed on the env's
  open-container stack: the enclosing `Mapping` is the open container
  that routes the entry's key and value nodes into the pair.
- Assumes the mapping outlives the entry and is open on the env stack
  when the entry's key and value children complete.

## Decisions

- The pair is created and appended at entry rather than at entry
  completion so the key and value land through the normal completion
  path - pending anchor and tag applied by `AttachCompleted` (D8) -
  with no per-entry handoff slot.
