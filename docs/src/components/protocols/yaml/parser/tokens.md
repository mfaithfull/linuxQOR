# tokens

The YAML parser's token vocabulary for the framework parser plumbing. It names
the state token used by the root value state and the node token used for each
completed document node.

## Contract

- The token kinds are stable identifiers for the framework's state cache and
  node stack. They do not describe lexical tokens produced by the streaming
  grammar states.
- The streaming grammar states consume through `YamlEnv` and report grammar
  failures through the issue chain; they do not emit a token stream.
- Token names are not part of the parser contract. Debug output or future
  tooling may derive labels from the enum, but the parser does not depend on a
  name table.

## Decisions

- The enum starts above the framework token range so YAML-specific tokens do
  not collide with generic parser tokens.
- The umbrella parser header was removed because consumers include the root
  value state directly; the token header remains only for the token enum.
