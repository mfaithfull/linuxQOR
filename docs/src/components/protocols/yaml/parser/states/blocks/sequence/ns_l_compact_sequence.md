# ns_l_compact_sequence

One `l+compact-sequence` frame: the entry siblings of a block sequence
at a pinned column.

## Contract

- The `Sequence` is created at open, marked with the block form, and
  pushed on the env's open-container stack (D4): an empty frame still
  finishes as an empty sequence.
- Properties landed in front of the frame are stashed so the entry
  nodes cannot consume them (D8), and restored before the finish.
- The entry sibling loop is peek-only until the next entry's shape and
  column are proved (D1-collapse); content latching deeper than the
  entry column is a grammar error.
- The frame closes unconsumed on a marker, end-of-stream, or a
  shallower line (D1); on finish it pops its own open container, then
  attaches the wrap through the parent's open container (never
  popping it, D4).
