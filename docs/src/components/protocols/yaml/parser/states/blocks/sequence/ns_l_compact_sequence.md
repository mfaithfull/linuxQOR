# ns_l_compact_sequence

One `l+compact-sequence` frame: the entry siblings of a block sequence
at a pinned column.

## Contract

- The `Sequence` and its one reused SeqItem slot exist from open (D4):
  an empty frame still finishes as an empty sequence.
- Properties landed in front of the frame are stashed so the entry
  nodes cannot consume them (D8), and restored before the finish.
- The entry sibling loop is peek-only until the next entry's shape and
  column are proved (D1-collapse); content latching deeper than the
  entry column is a grammar error.
- The frame closes unconsumed on a marker, end-of-stream, or a
  shallower line (D1); on finish it pops its own slot, then attaches
  the wrap through the slot the parent pushed (never popping it, D4).
