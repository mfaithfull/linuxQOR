# env

The shared parse environment for the streaming YAML parser. It owns the
lookahead view over the pipeline, the current column, the model attachment
stack, and the small cross-state frames that productions use to hand results
to one another.

## Contract

- `YamlEnv` is initialized with the pipeline context and then passed by
  reference to the states that participate in a parse. States do not own the
  view; they ask the environment to grow it and commit the items they accept.
- `Ensure()` is the way to make lookahead available. A false result means the
  pipeline cannot supply more right now; `AtEnd()` distinguishes a starved
  ring from end-of-stream.
- Lookahead helpers do not consume input. They return a tri-state when the
  answer depends on data that has not arrived yet, so callers can retry after
  more input is available.
- Committing advances column position and consumes the view. The environment
  tracks column, not line number; indentation decisions are made from column
  and the structural frames passed between states.
- Node attachment is stack-based. A state pushes the slot its child will fill,
  completed children attach to the top slot, and the pushing state pops the
  slot when the child is complete.
- Pending properties, version, block-scalar headers, anchors, and tag handles
  are shared frames, not parser-local temporaries. Document-scoped frames are
  reset at document boundaries; stream-scoped document emission state is not.
- Character-class predicates come from `charclass`; `YamlEnv` exposes only the
  small set of tests states need without duplicating the vocabulary.
- The incremental name readers stop on a per-kind predicate. The anchor and
  alias name share one stop set: white, end-of-stream, and the five flow
  indicators (`,` `[` `]` `{` `}`) - never `:`, which is not a flow indicator,
  so an anchor name and the alias that resolves it read the same token. The
  tag reader keeps its own narrower set.

## Decisions

- The environment keeps a code-point view rather than a byte view because the
  parser consumes Unicode code points from the text pipeline.
- The pipeline is read through the virtual item path because filters in the
  chain do not maintain the base buffer bookkeeping used by bulk helpers.
- `YamlWarningHandler` is a scoped flyer handler for tolerated YAML version
  warnings; it prevents a warning from latching in the flyer chain.
