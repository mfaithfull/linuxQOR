# wire

Free-function wiring for yaml parser states: `WireRun` assigns a state's
`Enter` and `Resume` workflow hooks to one member handler.

## Contract

- Every yaml state's `Enter` and `Resume` are wired exactly once, in its
  constructor, through this helper; the framework `fastflow::Step` hooks
  stay public and unmodified.
- The binding lives as long as the state: the handler runs on Enter and
  on Resume for the state's whole lifetime. Wiring a state twice replaces
  the first wiring, it does not stack.
- The helper adds no behaviour: the handler runs exactly as the replaced
  lambdas did; phase-based idempotence (D3) remains the handler's own
  contract.

## Decisions

- Free function template, not a yaml-local `State` base
  (ImplementYamlReviewFixes decision 7): `Enter`/`Resume` are framework
  members shared with the io/http parsers, so re-parenting the states
  was rejected.
- Single-handler form only: the live census showed every state wires the
  same handler on both hooks, so the planned two-handler overload was
  not landed (it would have been dead on arrival).
