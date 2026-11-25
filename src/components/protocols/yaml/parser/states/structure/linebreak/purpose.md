Break and blank-line productions (grammar section 6, lines 431-520):
b-as-space, b-l-folded, s-flow-folded. The greedy blank-line peek-and-commit
probe ConsumeBlankLines lives in the folder-local BlankLineProbeBase, and
l-empty and b-l-trimmed are recognised through that probe rather than as
states.
