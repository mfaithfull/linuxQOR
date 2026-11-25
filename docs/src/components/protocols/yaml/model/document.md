# document

`Document` is one document within a stream: its root node plus the
document-level metadata — the `%YAML` version directive and the explicit
`---` / `...` markers. It derives from `Container`.

## Contract

- The version and the start/end markers are properties of the document, not
  of its root node. A document whose root is an alias or a scalar still
  carries them; the root `Value` never does.
- `Document` is a `Container` so the parser's open-container stack can hold
  it. The completed root node is delivered through `Append` and becomes the
  root; `GetRoot`/`SetRoot` read and replace the same slot.
- Version state is tri-state through `HasYamlVersion()`: false means the
  document had no `%YAML` directive and the major/minor getters are
  meaningless; true means a version was declared and is reported as read. A
  tolerated 1.x minor is accepted with a warning and recorded as declared,
  not normalized.
- `m_explicitStart` records that a `---` start marker was present;
  `m_explicitEnd` records that a `...` end marker was present. Both default
  to false, matching an implicit document.
- `Equals(const Document&)` compares documents structurally: the recorded
  `%YAML` version (presence, then major/minor), the explicit start/end
  markers, and the root node through `ValuesEqual`. It is a plain member,
  not the `ValueModel::Equals` override: a `Document` is never held as a
  `Value` payload.

## Decisions

- Document-level metadata was moved off the root `Value` onto `Document`
  because it describes the document boundary; keeping it on the root made
  alias-rooted and scalar-rooted documents unable to carry their own
  version.
- The marker flags are presence booleans rather than reconstructed text:
  they exist so a generator can round-trip explicit document boundaries.
