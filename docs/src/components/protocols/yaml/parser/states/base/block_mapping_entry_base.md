# block_mapping_entry_base

Cross-folder base for the block map-entry pair owners: the map ref and
the value-line probe over `MapPairFrameBase`.

## Contract

- The entry's pair is created and appended to `m_map` at entry time;
  the key and value nodes land through the open mapping, so the entry
  has no slot to pop at finish.
- `ExplicitValueAhead` is a peek-only tri-state probe: 1 when the
  content line at the view front is exactly n spaces deep and starts
  the mapping-value `:` (followed by white, a break, or
  end-of-stream), 0 when it does not (the `e-node` branch), -1 when
  more data is needed. It consumes no input, so the calling phase
  stays idempotent (D3).
- A `:` at end-of-stream is a legal guard end and counts as a proved
  value.
