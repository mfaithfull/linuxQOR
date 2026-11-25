# ns_s_flow_map_entries

One `ns-s-flow-map-entries(n,c)` production: the comma-separated entry
chain inside a flow mapping.

## Contract

- The chain machinery (entry child, `,` separator, end detection) is
  inherited from `FlowEntryChainBase`; this class supplies the entry
  child: `ns-flow-map-entry`.
- The chain shares the `Mapping` the collection frame created; entries
  land in it as they complete.
