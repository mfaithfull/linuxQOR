# l_yaml_stream

One `l-yaml-stream` production (grammar section 9): the streaming frame
over the whole code point buffer.

## Contract

- The frame drives `l-document-prefix*` / `l-any-document?` /
  `l-document-suffix+` per the production; every handler is phase-based
  and idempotent (D3).
- Each document gets one RootDoc slot pushed before it and popped when
  its child completes; the document-scoped directive frame (version,
  `%TAG` handles) and anchor table are reset per document.
- On each document completion one `DocumentNode` is emitted onto the
  parser's node stack, stamped with the document's `%YAML` version, so
  every document reaches the reader.
- Marker lookahead is strict (D7): `---`/`...` match only as whole
  marker lines; a BOM is allowed only in the stream-start prefix and
  latches mid-stream; content after a document without `...` latches.
- The stream completes (and pops itself) only at true end-of-stream.
