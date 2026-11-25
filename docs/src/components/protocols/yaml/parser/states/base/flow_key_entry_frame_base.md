# flow_key_entry_frame_base

Shared key-entry pair wrapper over `MapPairFrameBase` for the
flow-mapping and flow-pair key-entry classes (SplitFlowCollections).

## Contract

- The entry creates and appends its pair at entry time; the key and
  value children land through the enclosing open mapping, which routes
  them into the pair. The entry pushes and pops nothing on the
  open-container stack (D4).
- The explicit-key flag given at construction is recorded on the pair
  at creation: an entry reached from the explicit (`?`) form keeps its
  explicit-key state, and the key node - a collection key included -
  is retained as a node on the pair.
- `RunKeyFrame` is the direct form: pair, key child, value child,
  done; the value chain follows the key unconditionally (the empty-key
  and pair key entries).
- `RunDispatchedKeyFrame` is the implicit-entry form: after the key
  completes, an optional `s-separate(n,c)?` and the `:` decide between
  the value chain and the `e-node` empty-value alternative (the YAML
  and JSON flow-mapping key entries). End-of-stream after the key also
  takes the `e-node` alternative; the parent reports the unclosed flow
  (D7).
- Both frames return true when a child was pushed (the caller reports
  `MORE_DATA`) and false when the entry is done (the caller reports
  `SUCCESS` and pops its step). The step pop is the entry's
  completion; there is no slot to pop.
- The key child is built while the mapping is open, so the key node's
  pending anchor/tag apply through the normal completion path (D8).
