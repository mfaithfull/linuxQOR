# env

The shared parse environment for the streaming YAML parser. It owns the
lookahead view over the pipeline, the current column, the open-container
stack that completed nodes attach to, and the small cross-state frames
that productions use to hand results to one another.

## Contract

- `YamlEnv` is initialized with the pipeline context and then passed by
  reference to the states that participate in a parse. States do not own
  the view; they ask the environment to grow it and commit the items they
  accept.
- `Init()` clears all parser reuse state - the view, the open-container
  stack, the collected stream, pending properties, version state,
  block-scalar header, and document scope - so a reused environment
  cannot leak documents, open containers, stream state, pending
  properties, version state, or document scope from a previous parse.
- `Ensure()` is the way to make lookahead available. A false result means
  the pipeline cannot supply more right now; `AtEnd()` distinguishes a
  starved ring from end-of-stream.
- Lookahead helpers do not consume input. They return a tri-state when
  the answer depends on data that has not arrived yet, so callers can
  retry after more input is available.
- Committing advances column position and consumes the view. The
  environment tracks column, not line number; indentation decisions are
  made from column and the structural frames passed between states.
- Node attachment is an open-container stack. A state pushes the
  container that is currently open - `Document`, `Sequence`, or
  `Mapping` - with `PushOpen`, completed nodes attach to the innermost
  one, and the pushing state pops it with `PopOpen` when the container
  is complete. A `Pair` is not an open container and is never pushed:
  the mapping productions assemble it and deliver it as a completed
  value.
- `AttachCompleted` is the single completion path: it registers the
  pending anchor, applies the pending tag to the node, appends the
  completed value to the innermost open container, and clears the
  pending tag and anchor. A null reference is registered but not tagged
  or appended.
- Scalar constructors and `ResolveScalar` carry the scalar's
  `ScalarStyle` onto the produced model value, so the plain, single-
  quoted, double-quoted, literal, and folded forms survive into the
  model for round-trip fidelity.
- Pending properties, version, block-scalar headers, anchors, and tag
  handles are shared frames, not parser-local temporaries. Document-scoped
  frames are reset at document boundaries; the stream-scoped document
  collection is not.
- Character-class predicates come from `charclass`; `YamlEnv` exposes
  only the small set of tests states need without duplicating the
  vocabulary.
- The incremental name readers stop on a per-kind predicate. The anchor
  and alias name share one stop set: white, end-of-stream, and the five
  flow indicators (`,` `[` `]` `{` `}`) - never `:`, which is not a flow
  indicator, so an anchor name and the alias that resolves it read the
  same token. The tag reader keeps its own narrower set.

## Decisions

- The environment keeps a code-point view rather than a byte view because
  the parser consumes Unicode code points from the text pipeline.
- The pipeline is read through the virtual item path because filters in
  the chain do not maintain the base buffer bookkeeping used by bulk
  helpers.
- Completed nodes attach to the innermost open container rather than to
  per-production slots: the stack mirrors the grammar's nesting, so a
  completed child always finds its parent without a handoff frame per
  production.
- `YamlWarningHandler` is a scoped flyer handler for tolerated YAML
  version warnings; it prevents a warning from latching in the flyer
  chain.
