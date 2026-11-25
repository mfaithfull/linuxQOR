# c_l_block_seq_entry

One `c-l-block-seq-entry(n)` production: one block sequence entry.

## Contract

- The parent frame consumed the line's s-indent, so the view front is
  the `-`; the env's dash probe enforces its white/EOL/EOS lookahead
  (never an ns-char).
- The node chain (properties, separator, node) is inherited from
  `BlockNodeChainBase` in BLOCK-IN context.
- The item node attaches to the frame's open Sequence container (D4);
  this entry pushes no open container and pops none.
