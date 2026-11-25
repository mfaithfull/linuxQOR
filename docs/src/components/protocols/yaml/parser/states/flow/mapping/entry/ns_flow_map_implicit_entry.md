# ns_flow_map_implicit_entry

One `ns-flow-map-implicit-entry(n,c)` production: the bounded entry
selector.

## Contract

- `ImplicitEntryBranch` peeks without consuming (D2): a leading `:`
  selects the empty-key entry, a JSON content start the JSON key
  entry, anything else the YAML key entry.
- A view that runs out before the decision returns MORE_DATA; the
  selector never consumes input.
- The explicit-key state received from the entry chain is passed
  unchanged to the chosen key entry, so an entry reached from the
  explicit (`?`) form still marks its pair explicit and retains the
  key node, a collection key included.
- The chosen entry lands its pair in the mapping the chain shares.
