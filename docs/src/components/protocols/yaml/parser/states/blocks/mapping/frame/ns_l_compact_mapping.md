# ns_l_compact_mapping

One `l+compact-mapping` frame: the entry siblings of a block mapping
at a pinned column.

## Contract

- The `Mapping` exists from open, is pushed on the env's
  open-container stack for the entry chain, and is passed to the entry
  chain directly: pairs are appended at entry time and the key/value
  nodes attach through the open mapping (D4).
- Properties landed in front of the frame are stashed so the entry
  nodes cannot consume them (D8), and restored before the finish so
  the attach applies them to the collection node.
- The entry sibling loop is peek-only until the next entry's shape and
  column are proved (D1-collapse); content latching deeper than the
  entry column is a grammar error.
- The frame closes unconsumed on a marker, end-of-stream, or a
  shallower line (D1); on finish it pops its own open mapping and
  attaches the wrap through the parent's open container (D4).
