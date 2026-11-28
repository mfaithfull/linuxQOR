---
Type: Plan
Title: "Model equality comparison"
Parent: ../plan.md
Level: 1
Cursor: 7
Items:
  - Title: Add the virtual Equals to ValueModel
    Status: Atomic
    Content:
  - Title: Override Equals in the scalar models
    Status: Atomic
    Content:
  - Title: Add Value equality
    Status: Atomic
    Content:
  - Title: Add Pair equality
    Status: Atomic
    Content:
  - Title: Add Mapping and Sequence equality
    Status: Atomic
    Content:
  - Title: Add Document and Stream equality
    Status: Atomic
    Content:
  - Title: Unit-test equality and run the gate
    Status: Atomic
    Content:
---

## Goal

Give the `model::yaml` classes structural equality so two independently parsed models can be compared field by field - the prerequisite the final round-trip validation needs.

## Context

Root goal: add a generator to the YAML library that writes a parsed `model::yaml` tree back out as YAML, staged so each increment builds and produces output, validated by a full parse -> write -> parse -> compare round trip.

Locked decisions (root): G6 model equality lands as its own increment before the round-trip increment; the round trip runs over the `test/data/yaml_*.yaml` corpus. G5 tests in `QORTestYAMLGenerator`, green = `[OK](n/n)` + exit 0.

Sibling plans: Scaffold the generator, Generate scalars, Generate collections, Generate the document layer (all done first: the full generator state set), Verify the round trip (consumes this plan's equality).

This plan's locked mechanism: a virtual `bool Equals(const ValueModel& other) const` on `ValueModel` (false by default, overridden per concrete model - the collection models override it too, delegating to their plain members, since `Value::Equals` delegates through the virtual), non-virtual `Value::Equals(const Value&)` comparing type, style (with the G7 plain/quoted tolerance), tag, anchor then delegating to the models; `Pair::Equals`, `Mapping::Equals`, `Sequence::Equals`, `Document::Equals`, `Stream::Equals` as plain members. `operator==` is not added - the tree uses named methods, and virtual dispatch needs the method form. Const trap: `GetType()` is non-const on `Value`/`ValueModel`/the models, and `Value::GetValue()` returns a non-const `polymorphic&` - make these const where `Equals(const Value&)` needs them, or compare through the const model ref.

## Add the virtual Equals to ValueModel

Edit `model/valuemodel.h` to add the virtual `bool Equals(const ValueModel& other) const` returning false by default, plus a shared helper comparing `GetType()` and `GetStyle()` with the G7 plain/quoted tolerance. Update the shadow doc for the edited header.

## Override Equals in the scalar models

Override `Equals` in `model/_null.h`, `model/_true.h`, `model/_false.h`, `model/number.h` (exact `double` compare - safe because the generator writes shortest round-trip text) and `model/string.h` (string compare). Update the shadow docs for edited headers that carry a `// doc:` link.

## Add Value equality

Edit `model/value.h`: `Value::Equals(const Value& other)` compares `GetType()`, `GetStyle()` (G7 tolerance), `m_tag`, `m_anchor`, then delegates to `m_valueModel->Equals(*other.m_valueModel)`; make `GetType()`/`GetValue()` const-correct as needed. Update the shadow doc.

## Add Pair equality

Edit `model/pair.h`: `Pair::Equals` comparing `m_key`/`m_value` via `Value::Equals` and `m_explicitKey`. Update the shadow doc.

## Add Mapping and Sequence equality

Edit `model/mapping.h` and `model/sequence.h`: size, per-pair/per-value `Equals`, `m_flow` - as plain members and as overrides of the virtual `ValueModel::Equals` delegating to them. Order-sensitive: the generator preserves entry order, so a reordered model is a real difference. Update the shadow docs.

## Add Document and Stream equality

Edit `model/document.h` (`HasYamlVersion`/major/minor, `m_explicitStart`/`m_explicitEnd`, root via `Value::Equals`) and `model/stream.h` (document count and per-document `Equals` in stream order).

## Unit-test equality and run the gate

Add equality cases to `test_yamlgenerator.cpp`: identical scalars equal, differing style/tag/anchor unequal, nested collections equal and unequal on order/flow/keys, two parses of the same fixture compare equal. Rebuild `qor_yaml` and `QORTestYAMLGenerator`, run from the build directory: `[OK](n/n)` + exit 0; update `generator/status.md`.
