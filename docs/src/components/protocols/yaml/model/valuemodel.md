# valuemodel

Base of every node payload in the `model::yaml` AST. `ValueModel` carries the
properties common to all nodes — the resolved value type and the scalar
presentation style — and is the polymorphic target held by `Value`.

## Contract

- `ValueType` names the resolved kind of a node: `_null`, `_true`, `_false`,
  `number`, `string`, `sequence`, `mapping`. The boolean members are distinct
  from `_null` and from `number` so a resolved plain scalar keeps its YAML
  core-schema identity without re-parsing text.
- `GetType()` is virtual and defaults to `ValueType::_null`. A concrete
  payload that does not override it is treated as a null node; every real
  scalar and collection overrides it.
- `ScalarStyle` records how a scalar was written in the source: `plain`,
  `single`, `double_`, `literal`, `folded`. `double_` stands in for the
  double-quoted style because `double` is a C++ keyword.
- Style is stored on the base and defaults to `plain`. It exists for
  generator fidelity: a round-trip can re-emit the scalar the way it was
  read. Collections inherit the member but are never given a non-plain
  style; their form is recorded on the collection itself (flow vs block),
  not here.
- `ValueModel` owns no child storage and no node properties that belong to
  the node rather than the payload (tag, anchor); those live on `Value`.
- `Equals(const ValueModel&)` is virtual and false on the base: the base
  owns no payload to compare, so every concrete model overrides it, starting
  from `SameTypeAndStyle` (same resolved type, style under the G7
  tolerance) before comparing its own members. The collection models
  override it too, delegating to their plain `Equals`.
- `StyleEquivalent` is the shared G7 rule: `plain`/`single`/`double_` are
  interchangeable when payload and type match (the generator's plain-safety
  fallback may change the quoted form), while `literal`/`folded` are
  compared strictly because the generator reproduces them exactly.

## Decisions

- Style lives on the base rather than on each scalar payload so the
  generator can ask any node for it uniformly; the cost is one inherited
  field on collections that stays at its default.
- The type enum is resolved at parse time rather than left as raw text, so
  downstream consumers do not re-apply core-schema resolution.
