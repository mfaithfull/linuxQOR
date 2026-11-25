# sequence

`Sequence` is the sequence node of the `model::yaml` AST. It derives from
`Container` and holds its children as an ordered list of node references.

## Contract

- `GetType()` reports `ValueType::sequence`.
- `Append` adds each completed child to the end of `m_values`. Children keep
  source order, and every child — including one that was written as an
  alias — is retained as its own `Value` reference.
- `m_flow` records the presentation form: true when the sequence was
  written in flow form (`[ ... ]`), false for a block sequence. It exists
  for generator fidelity and defaults to false.
- A sequence may be empty; an empty `m_values` is a valid parsed result,
  not an error state.
- `Equals` compares sequences structurally and order-sensitively: same flow
  flag, same children in the same order (the generator preserves child
  order, so a reordered sequence is a real difference). The plain
  `Equals(const Sequence&)` does the work; the override of the virtual
  `ValueModel::Equals` checks type and style first, then delegates.

## Decisions

- Children are stored as references rather than embedded payloads so an
  alias child and an inline child remain distinguishable to a generator.
- Flow vs block is a flag on the node rather than two subclasses: the two
  forms have identical structure and differ only in how they should be
  re-emitted.
