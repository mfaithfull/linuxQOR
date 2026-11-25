# l_yaml_stream

One `l-yaml-stream` production (grammar section 9): the streaming frame
over the whole code point buffer.

## Contract

- The frame drives `l-document-prefix*` / `l-any-document?` /
  `l-document-suffix+` per the production; every handler is phase-based
  and idempotent (D3).
- Each document opens one `Document` entry on the env's open-container
  stack before its child runs and pops that entry when the child
  completes; the document-scoped directive frame (version, `%TAG`
  handles) and anchor table are reset when the entry opens, so
  directives and anchors never cross a document boundary.
- The `---` start marker is probed before the first document entry opens
  (including directive documents), and the `...` end marker is probed
  before the entry is popped; the document records whether its start and
  end markers were explicit (`m_explicitStart` / `m_explicitEnd`).
- On each document completion the shared document-node helper stamps the
  document-scoped `%YAML` version onto the document, adds it to the
  env's stream collection, and emits one `DocumentNode` onto the
  parser's node stack, so every document reaches the reader.
- Marker lookahead is strict (D7): `---`/`...` match only as whole
  marker lines; a BOM is allowed only in the stream-start prefix and
  latches mid-stream; content after a document without `...` latches.
- The stream completes (and pops itself) only at true end-of-stream.
