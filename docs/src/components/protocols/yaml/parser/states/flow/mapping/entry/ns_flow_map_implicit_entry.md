# ns_flow_map_implicit_entry

One `ns-flow-map-implicit-entry(n,c)` production: the bounded entry
selector.

## Contract

- `ImplicitEntryBranch` peeks without consuming (D2): a leading `:`
  selects the empty-key entry, a JSON content start the JSON key
  entry, anything else the YAML key entry.
- A view that runs out before the decision returns MORE_DATA; the
  selector never consumes input.
- The chosen entry lands its pair in the mapping the chain shares.
