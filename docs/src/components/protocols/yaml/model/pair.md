# pair

`Pair` is one mapping entry: a key node and a value node, plus a flag
recording whether the key was explicit. It is an entry record owned by a
`Mapping`, not a node in the tree — it is not a `ValueModel` and never
appears as a child.

## Contract

- `m_key` and `m_value` are node references (`ref_of<Value>`), not
  flattened text or by-value copies. A collection used as a key is retained
  as a collection node, and a value that was written as an alias keeps its
  identity so a generator can re-emit it as an alias.
- A null key slot means the entry is open and awaiting its key; `Mapping`
  fills slots in key-then-value order. A null value slot means the entry has
  no value node (an empty value in the source).
- `m_explicitKey` records that the key was introduced by the `?`
  mapping-key indicator, so a round-trip can restore the explicit form. It
  defaults to false for ordinary `key:` entries.
- `Equals(const Pair&)` compares the entry structurally: the explicit-key
  flag and both node slots through `ValuesEqual` (a null slot is equal only
  to a null slot).

## Decisions

- Key and value stay as references rather than being coerced to strings so
  the model can represent complex keys and alias values faithfully; any
  "string key" convenience belongs to consumers, not to the AST.
- Explicit-key presence is stored as a boolean on the pair rather than
  reconstructed from the key node, because the indicator is a property of
  the entry, not of the key.
