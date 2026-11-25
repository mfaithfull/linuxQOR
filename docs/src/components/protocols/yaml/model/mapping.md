# mapping

`Mapping` is the mapping node of the `model::yaml` AST. It derives from
`Container` and holds its entries as an ordered list of `Pair` records.

## Contract

- `GetType()` reports `ValueType::mapping`.
- Entries live in `m_pairs` in source order. Duplicate keys are not
  collapsed: each entry in the source is a distinct `Pair`.
- An entry is opened by `AddPair`, which appends the pair at entry time;
  the entry's key and value then arrive through `Append`. `Append` fills the
  empty slot of the last pair — key first, then value — so the parser can
  push the mapping on the open-container stack before the key node has
  completed.
- `Append` with no open entry does nothing. A child is never silently
  attached to an earlier, already-complete entry.
- `m_flow` records the presentation form: true when the mapping was written
  in flow form (`{ ... }`), false for a block mapping. It exists for
  generator fidelity and defaults to false.
- `Equals` compares mappings structurally and order-sensitively: same flow
  flag, same entries in the same order (the generator preserves entry
  order, so a reordered mapping is a real difference). The plain
  `Equals(const Mapping&)` does the work; the override of the virtual
  `ValueModel::Equals` checks type and style first, then delegates.

## Decisions

- Entries are an ordered list of pairs rather than a key/value map: the AST
  must preserve source order, allow duplicate and complex keys, and let a
  generator re-emit what was read. Any lookup-by-key behavior belongs to
  consumers.
- Opening an entry before its children exist (pair appended empty, slots
  filled later) keeps the model tree the single encoding of the open parse
  path, matching how `Sequence` and `Document` receive children.
