# ns_s_flow_seq_entries

One `ns-s-flow-seq-entries(n,c)` production: the comma-separated entry
chain inside a flow sequence.

## Contract

- The chain machinery (entry child, `,` separator, end detection) is
  inherited from `FlowEntryChainBase`; this class supplies the entry
  child: `ns-flow-seq-entry`.
- Entries land in the `Sequence` the collection frame created.
