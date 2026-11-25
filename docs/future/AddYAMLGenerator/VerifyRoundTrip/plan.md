---
Type: Plan
Title: "Verify the round trip"
Parent: ../plan.md
Level: 1
Cursor: 4
Items:
  - Title: Round-trip representative fixtures
    Status: Atomic
    Content:
  - Title: Run the corpus round trip and log mismatches
    Status: Atomic
    Content:
  - Title: Triage and fix corpus mismatches
    Status: Atomic
    Content:
  - Title: Record the verified result
    Status: Atomic
    Content:
---

## Goal

Prove the final validation: parse a YAML file to the model, write the model to a second YAML file, re-parse it, and verify the second model is identical to the first - over representative fixtures and then the whole parseable `yaml_*.yaml` corpus.

## Context

Root goal: add a generator to the YAML library that writes a parsed `model::yaml` tree back out as YAML, staged so each increment builds and produces output, validated by a full parse -> write -> parse -> compare round trip.

Locked decisions (root): G2 file output via `GeneratorSource` + `FileConnector`; G3 fidelity is model-driven; G5 green = `[OK](n/n)` + exit 0 from the exe's own build directory; G6 the round trip runs over the existing `test/data/yaml_*.yaml` corpus.

Sibling plans: Scaffold the generator, Generate scalars, Generate collections, Generate the document layer, Model equality comparison - all done first, so the full state set (`_stream` down to the scalar states, anchors/tags/aliases) and `Stream::Equals`/`Document::Equals`/`Value::Equals` exist.

Existing pieces to reuse: `test/components/protocols/yaml/yamlreader.h` (`YAMLDocumentReader::TryParse` -> `Result.m_docs`), the `YAMLWriter` helper from Generate collections with its `_stream` variant from the document layer, the JSON round-trip precedent in `test/components/formats/json` (`jsoncompare.h` shape, fixtures written under `test/data`). Generated outputs use the `yamlgen_*` prefix (G10) so they never enter the `yaml_*.yaml` corpus glob.

## Round-trip representative fixtures

Add a round-trip block to `test_yamlgenerator.cpp` over a named set covering every feature - `yaml_gap_literal.yaml`, `yaml_gap_folded.yaml`, `yaml_gap_single_quote.yaml`, `yaml_gap_escape.yaml`, `yaml_gap_number_int.yaml`, `yaml_gap_block_mapping.yaml`, `yaml_gap_block_sequence.yaml`, `yaml_gap_multidoc.yaml`, `yaml_gap_anchor.yaml`, `yaml_gap_alias.yaml`, `yaml_gap_tag.yaml`, `yaml_nested.yaml` - parse the fixture, write the model to `test/data/yamlgen_roundtrip_<name>.yaml`, re-parse, and assert `Stream::Equals` (or per-document `Equals`) between the two models. Wrap the block in try/catch reporting through `qor::log::Debug` so one mismatch does not abort the run (the JSON round-trip precedent).

## Run the corpus round trip and log mismatches

Extend the block to enumerate every `test/data/yaml_*.yaml` fixture whose parse status is `parsed` (skip the `error`/reject fixtures): parse -> write -> re-parse -> compare, logging each mismatch as a named failure. This item is the gate run only - no fixes.

## Triage and fix corpus mismatches

Triage every logged mismatch to a generator defect (style/indent/chomp/escape/alias fidelity) and fix it in the owning state, re-running the corpus run until it is clean or each remaining mismatch is documented as a known model-fidelity gap in `status.md`. This sweep is deliberately open-ended: it can spawn fix work in any state that the tree does not pre-enumerate.

## Record the verified result

Update `src/components/protocols/yaml/generator/status.md` with the verified round-trip result: the `[OK](n/n)` count, exit code, corpus coverage, and any documented fidelity gaps. The root plan's final validation is met when the corpus round trip is green.
