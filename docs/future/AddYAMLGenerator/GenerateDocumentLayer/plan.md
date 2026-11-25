---
Type: Plan
Title: "Generate the document layer"
Parent: ../plan.md
Level: 1
Cursor: 0
Items:
  - Title: Add the _document state
    Status: Atomic
    Content:
  - Title: Add the _stream state
    Status: Atomic
    Content:
  - Title: Emit anchor and tag properties
    Status: Atomic
    Content:
  - Title: Re-emit repeated nodes as aliases
    Status: Atomic
    Content:
  - Title: Round-trip a multi-document fixture
    Status: Atomic
    Content:
  - Title: Run the stage gate
    Status: Atomic
    Content:
---

## Goal

Write the document/stream half of the YAML generator: `_document` (the `%YAML` directive when recorded, the `---`/`...` markers per the explicit-start/end flags, root via `_value`) and `_stream` (multiple documents with separators), plus node-property emission for anchors, tags, and alias re-emission.

## Context

Root goal: add a generator to the YAML library that writes a parsed `model::yaml` tree back out as YAML, staged so each increment builds and produces output, validated by a full parse -> write -> parse -> compare round trip.

Locked decisions (root): G1 states in `qor_yaml` `generator/states/`, namespace `qor::protocols::generator::yaml`. G2 `GeneratorState` subclasses driven by `Generator`, octets into the `Context`. G3 fidelity is model-driven: re-emit the recorded document markers, version, tags and anchors. G5 tests in `QORTestYAMLGenerator`, green = `[OK](n/n)` + exit 0.

Sibling plans: Scaffold the generator, Generate scalars, Generate collections (all done first: the scalar and collection states, `_value`, the file-write helper, the gate), Model equality comparison, Verify the round trip.

Model facts: `Document` carries `m_root` (`ref_of<Value>::type`), `HasYamlVersion()`/`GetYamlMajor()`/`GetYamlMinor()`, and `m_explicitStart`/`m_explicitEnd`. `Stream::m_documents` is a `vector<ref_of<Document>::type>`. `Value` carries `m_tag` and `m_anchor` (empty = absent). The parser resolves an alias to the SAME model node object (`env.cpp:943-945`) and resets the anchor table per document (`l_yaml_stream.cpp:38`), so repeated identity is detectable by ref identity and the generator's emitted-anchor set must be per-document. G9: tags are emitted verbatim `!<resolved-uri>`.

## Add the _document state

Create `generator/states/_document.{h,cpp}`: takes a `Document*`. When `HasYamlVersion()` emit `%YAML <major>.<minor>`; when `m_explicitStart` emit `---`; write the root through `_value`; when `m_explicitEnd` emit `...`. Cases: bare document, explicit-start document, versioned document, explicit-end document.

## Add the _stream state

Create `generator/states/_stream.{h,cpp}`: takes a `Stream*`, drives each `Document` through `_document`, inserting a `---` separator between documents that did not already carry an explicit start. Cases: single-document stream, two-document stream, three-document stream with mixed markers.

## Emit anchor and tag properties

Create `generator/states/_properties.{h,cpp}`: a prologue state taking a `Value*` that emits `&name` and/or the verbatim tag `!<resolved-uri>` (G9) when `Value::GetAnchor()`/`GetTag()` are non-empty, then pops; `_value` pushes it before the node state. Cases: anchored scalar, tagged scalar, tag+anchor.

## Re-emit repeated nodes as aliases

Edit `_value` to consult a per-document set of already-emitted anchored nodes (threaded through `_document`/`_stream` and the collection states): a node whose ref identity is in the set emits `*anchor` instead of re-writing it; an anchored node not yet emitted writes `&name` inline and joins the set. Cases: an alias value pointing at an earlier anchored node, an anchored node never aliased, anchors scoped per document.

## Round-trip a multi-document fixture

Add a case that parses `test/data/yaml_gap_multidoc.yaml` with the existing `YAMLDocumentReader`, writes the resulting `Stream` through the `YAMLWriter` helper (extended here with a `GeneratorSource<_stream>` variant) to `test/data/yamlgen_multidoc.yaml`, re-parses that file, and asserts the document count and each root type match. This is the first end-to-end parse -> write -> parse check; full model equality comes in the next sibling plan.

## Run the stage gate

Rebuild `qor_yaml` and `QORTestYAMLGenerator`, run the exe from its build directory: all cases `[OK](n/n)` + exit 0, the multi-doc file written and re-parsed, and update `generator/status.md`.
