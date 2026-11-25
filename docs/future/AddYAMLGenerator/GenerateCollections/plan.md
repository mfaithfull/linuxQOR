---
Type: Plan
Title: "Generate collections"
Parent: ../plan.md
Level: 1
Cursor: 0
Items:
  - Title: Add the _sequence state
    Status: Atomic
    Content:
  - Title: Add the _mapping state
    Status: Atomic
    Content:
  - Title: Extend _value to route collections
    Status: Atomic
    Content:
  - Title: Carry indent through the collection states
    Status: Atomic
    Content:
  - Title: Add the YAMLWriter test helper
    Status: Atomic
    Content:
  - Title: Write a nested model to a file
    Status: Atomic
    Content:
  - Title: Run the stage gate
    Status: Atomic
    Content:
---

## Goal

Write the collection half of the YAML generator: `_sequence` and `_mapping` states that re-emit block or flow form per the model's `m_flow` flag (and explicit-key form per `m_explicitKey`), with nested children routed back through `_value` and indentation carried down the state stack.

## Context

Root goal: add a generator to the YAML library that writes a parsed `model::yaml` tree back out as YAML, staged so each increment builds and produces output, validated by a full parse -> write -> parse -> compare round trip.

Locked decisions (root): G1 states in `qor_yaml` `generator/states/`, namespace `qor::protocols::generator::yaml`. G2 `GeneratorState` subclasses driven by `Generator`, octets into the `Context`; indentation-sensitive output means states carry indent context. G3 fidelity is model-driven: block is the default, flow only where the model says so. G5 tests in `QORTestYAMLGenerator`, green = `[OK](n/n)` + exit 0.

Sibling plans: Scaffold the generator, Generate scalars (both done first: `_null`, `_true`/`_false`, `_number`, `_string`, `_blockscalar`, `_value` dispatcher, the exe, the gate), Generate the document layer, Model equality comparison, Verify the round trip.

Model facts: `Sequence::m_values` is a `vector<ref_of<Value>::type>` with `m_flow`; `Mapping::m_pairs` is a `vector<ref_of<Pair>::type>` with `m_flow`; `Pair` holds `m_key`/`m_value` (`ref_of<Value>::type`) and `m_explicitKey`.

Generated outputs use the `yamlgen_*` prefix (G10) so they never enter the `yaml_*.yaml` corpus glob. The exe sits one directory deeper than `QORTestYAML`, whose fixture path is `../../../../../../test/data` (`main.cpp:401`) - adjust the `..` count to the generator exe's own build directory.

## Add the _sequence state

Create `generator/states/_sequence.{h,cpp}`: takes a `Sequence*` plus an indent level. Flow form (`m_flow`) emits `[` entries `,` `]` inline; block form emits each entry as `- ` at the current indent with nested content indented two columns deeper. Cases: empty flow `[]`, flow with scalars, block sequence of scalars.

## Add the _mapping state

Create `generator/states/_mapping.{h,cpp}`: takes a `Mapping*` plus an indent level. Flow form emits `{ key: value, ... }`; block form emits `key: value` per pair at the current indent, and for `m_explicitKey` pairs emits the `? key` / `: value` explicit form. Keys route through `_value` so a scalar key writes correctly. Cases: empty flow `{}`, flow map, block map, one explicit-key entry.

## Extend _value to route collections

Edit `generator/states/_value.{h,cpp}` to push `_sequence`/`_mapping` for those `ValueType`s. Cases: a sequence and a mapping routed through `_value` rather than the leaf state directly.

## Carry indent through the collection states

Edit `_sequence`/`_mapping` to push their child `Value`s back through `_value` with the deeper indent. Cases: sequence of sequences, mapping of mappings, mapping with a sequence value, sequence with a mapping entry - each asserting the re-emitted text re-parses to the same shape (read the bytes back through the existing YAML reader if convenient, else assert the exact emitted text).

## Add the YAMLWriter test helper

Create `test/components/protocols/yaml/yamlwriter.h` complete: a `YAMLWriter` that runs `GeneratorSource<_value>(buffer, model)` + `FileConnector(outFile, buffer, WriteOnly)` through one `PODBuffer` with `.Connect().PumpAll()`, mirroring `test/components/formats/json/jsonwriter.h`. Doc-link comment per conventions.

## Write a nested model to a file

Add a case that builds a nested model in code, writes `test/data/yamlgen_nested.yaml` through the helper, and asserts the file is non-empty. The test exe already registers the FileSystem subsystem (scaffold); run from its own build directory so the relative `test/data` path resolves.

## Run the stage gate

Rebuild `qor_yaml` and `QORTestYAMLGenerator`, run the exe from its build directory: all cases `[OK](n/n)` + exit 0, the nested file written, and update `generator/status.md`.
