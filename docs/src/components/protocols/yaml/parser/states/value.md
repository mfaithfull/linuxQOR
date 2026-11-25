# value

The parser's root value state: the streaming entry point that hosts one
`l-yaml-stream` over the shared `YamlEnv`.

## Contract

- On first entry the env is initialised from the parser's buffer context;
  the whole code point buffer is consumed by one `l-yaml-stream` (D6/D7).
- Re-entry happens only after the stream has completed and popped itself
  at true end-of-stream (D5).
- The stream emits one `DocumentNode` per completed document; this state
  only supplies the empty-stream fallback: when the stream produced no
  document (empty or blank-only input), it creates a `Document` with a
  null root value and emits it through the shared document-node helper,
  so the reader always receives at least one document.
- Grammar errors latch through `Serious` thrown anywhere in the cluster;
  the result reports the total consumed length.
