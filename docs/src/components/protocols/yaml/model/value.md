# value

`Value` is the node handle of the `model::yaml` AST: a reference to a
polymorphic `ValueModel` payload plus the node-level properties that are not
part of any payload — the resolved tag and the anchor name. Every edge in the
tree (document root, sequence child, pair key/value) is a `ref_of<Value>`.

## Contract

- The payload is reached through `GetValue()`/`SetValue()` as a
  `polymorphic<ValueModel>`; `GetType()` forwards to the payload so callers
  rarely need to touch the payload directly.
- Tag and anchor are strings with empty meaning absent: an empty tag is an
  untagged node, an empty anchor is an unanchored node. The tag stored here
  is the resolved tag, not the shorthand as written.
- `Value` carries no document-level metadata. The `%YAML` version directive
  is a property of the `Document`, not of the root node, so a root `Value`
  never holds it; a document whose root is an alias or scalar still carries
  its version and markers.
- `Value` holds no children. Nodes that hold children express that through a
  `Container` payload, not through extra members here.
- `Equals(const Value&)` compares the nodes structurally: type and style
  under the G7 tolerance, then tag and anchor, then the payload through the
  virtual `ValueModel::Equals`. The namespace helper `ValuesEqual` compares
  two `ref_of<Value>` slots, treating a null slot as equal only to a null
  slot.

## Decisions

- Tag and anchor sit on the handle rather than on `ValueModel` because they
  apply equally to scalars, sequences, mappings, and alias references, and
  because they belong to the node's identity in the document rather than to
  the payload's value semantics.
- Keeping the payload polymorphic lets the parser swap or attach payloads
  without changing the node references already handed to open containers.
