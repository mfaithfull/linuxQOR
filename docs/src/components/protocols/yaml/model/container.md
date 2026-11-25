# container

`Container` is the common base of every node payload that holds completed
children: `Sequence`, `Mapping`, and the document-level `Document`. It adds
one pure virtual operation, `Append`, to `ValueModel`.

## Contract

- `Append(ref_of<Value>)` accepts one completed child. The interface
  guarantees only that the child is accepted; each concrete container
  decides where it lands (sequence tail, current pair slot, document root).
- The parser drives construction through a stack of open containers
  (`ref_of<Container>`). When a child node completes it is appended through
  the top of that stack, so the model tree itself is the single encoding of
  the open path — there is no parallel slot stack that the parser maintains
  alongside the model.
- A child appended to a container is always a completed node. Partial or
  in-progress children are never handed to `Append`; a container only ever
  sees finished `Value` references.
- `Container` inherits the scalar style from `ValueModel` but collections do
  not use it; their presentation form (flow vs block) is recorded on the
  concrete class.

## Decisions

- Making `Document` a container, alongside sequences and mappings, lets the
  parser push it on the same open-container stack and deliver the completed
  root node through the same `Append` path as any other child.
- Keeping `Append` pure virtual rather than giving `Container` shared child
  storage reflects that the three containers store children in genuinely
  different shapes (list, pair slots, single root).
