# document

The parser-side node that carries one completed document across the
reader boundary, and the shared helper that emits it.

## Contract

- `DocumentNode` wraps the `model::yaml::Document` reference. The
  document root, its tag/anchor properties, and its per-document
  `%YAML` version live on that model, so the node carries the whole
  document without copying it and aliases inside the document keep
  their identity.
- `MakeDocumentNode` is the single emission path, shared by the stream
  production and the root value state's empty-stream fallback. It
  stamps the document-scoped `%YAML` version onto the `Document`
  before the next document's directive-frame reset can clear it, adds
  the document to the env's stream collection, and pushes a
  `DocumentNode` onto the parser's node stack.
- A null document reference is replaced with a fresh empty `Document`,
  so emission always yields a node.
- Every completed document in the stream reaches the reader as exactly
  one node, and the env's stream collection mirrors the emitted nodes.
