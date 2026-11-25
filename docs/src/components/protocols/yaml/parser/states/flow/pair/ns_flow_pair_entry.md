# ns_flow_pair_entry

One `ns-flow-pair-entry(n,c)` production: the bounded pair-entry
selector.

## Contract

- The same bounded property-skipping selector as the flow mapping's
  implicit entry (`ImplicitEntryBranch`, D2): a leading `:` selects the
  empty-key entry, a JSON content start the JSON key entry, anything
  else the YAML key entry.
- The chosen entry lands its pair in the single-pair mapping the pair
  production shares.
