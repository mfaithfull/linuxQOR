# ns_l_compact_mapping

One `l+compact-mapping` frame: the entry siblings of a block mapping
at a pinned column.

## Contract

- The `Mapping` exists from open and is passed to the entry chain
  directly: pairs are appended at entry time, so the frame pushes no
  slot of its own (D4).
- Properties landed in front of the frame are stashed so the entry
  nodes cannot consume them (D8), and restored before the finish.
- The entry sibling loop is peek-only until the next entry's shape and
  column are proved (D1-collapse); content latching deeper than the
  entry column is a grammar error.
- The frame closes unconsumed on a marker, end-of-stream, or a
  shallower line (D1); on finish it attaches the wrap through the slot
  the parent pushed (D4).
