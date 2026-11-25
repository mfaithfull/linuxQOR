# value

The parser's root value state: the streaming entry point that hosts one
`l-yaml-stream` over the shared `YamlEnv`.

## Contract

- On first entry the env is initialised from the parser's buffer context;
  the whole code point buffer is consumed by one `l-yaml-stream` (D6/D7).
- Re-entry happens only after the stream has completed and popped itself
  at true end-of-stream (D5).
- The stream emits one `DocumentNode` per completed document; this state
  only supplies the fallback null document node when the stream produced
  none (empty or blank-only input).
- Grammar errors latch through `Serious` thrown anywhere in the cluster;
  the result reports the total consumed length.
