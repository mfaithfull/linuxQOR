# stream

`Stream` is the whole input: the ordered documents produced by a parse. It is
the top of the `model::yaml` AST.

## Contract

- Documents appear in `m_documents` in source order. The parser appends each
  completed `Document` as it emits the matching node; the stream never
  reorders or merges documents.
- A stream may be empty (`IsEmpty`), and `Count` reports the number of
  documents accumulated. `Clear` discards them, leaving a stream that can
  receive a fresh parse.
- `Stream` owns no parse state and no node metadata beyond the document
  list; it is a container of completed documents, nothing else.
- `Equals(const Stream&)` compares streams structurally: the same documents
  in the same stream order, each through `Document::Equals`.

## Decisions

- The stream level was added because multi-document data previously existed
  only as separate document payloads with no representation of their order
  or grouping; a parse of a multi-document input now yields one `Stream`.
- The document vector is exposed rather than hidden behind accessors,
  matching the plain-data style of the model types: consumers iterate it
  directly.
