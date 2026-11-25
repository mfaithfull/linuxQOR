# YAML Generator — status

**Last updated:** 25 Nov 2026

## Round-trip verification increment (docs/future/AddYAMLGenerator/VerifyRoundTrip) — COMPLETE

`test_yamlgenerator.cpp` gained a `RoundTripParsed(dataPath, name, parsed, reason)`
helper and two cases: `yaml_generator_round_trips_representative_fixtures` (the
named feature set) and `yaml_generator_round_trips_parseable_corpus`, which
enumerates `test/data/yaml_*.yaml`, skips the reject fixtures, and for every
parsed fixture runs parse -> write (`yamlgen_roundtrip_<rest>.yaml` through
`YAMLStreamWriter`) -> re-parse -> `Stream::Equals`, naming each mismatch. The
first corpus run logged 17 mismatches, then 6, then 1, then 0.

Triage fixes:
- `UnicodeTextFilter` (`src/components/data/pipeline/filters/unicodetextfilter/textfilter.cpp`):
  BOM-less input now defaults to UTF-8 (`UTF8LeadByteHandler`) instead of the
  ASCII pass-through, and the UTF-8 BOM probe fallbacks do the same. This was
  the UTF-8 fixture mismatch.
- `_blockscalar` contract: no line feed after the last content line (the
  consumer supplies the terminator); keep writes `trailing - 1` feeds; folded
  blank-line separators are suppressed adjacent to more-indented lines (G8).
  Block-scalar unit-test expectations updated to the new contract.
- Separator space: `NeedsIndicatorSpace` in `states/_value.h`; `_mapping`,
  `_sequence` and `_document` push a space before a block-collection child that
  carries properties or repeats (anchor/tag/alias); the `_mapping` flow path
  emits `? ` for explicit keys; `_stream` omits the `---` separator when the
  previous document recorded an explicit `...` end.
- Parser (`parser/env.{h,cpp}`): new `PeekQuotedStart` treats `"`/`'` as a
  quoted-scalar start only at a token boundary (scan start, s-white, or a flow
  indicator); a quote glued to plain text is `ns_char` content. `PeekKeyColon`
  uses it, so plain keys like `a"b: one` are recognised as mapping entries.

Gate run 25 Nov 2026: `qor_yaml`, `QORTestYAMLGenerator` and `QORTestYAML`
build clean; the generator exe run from its build directory prints `[OK](54/54)`
+ exit 0 with zero corpus mismatches over every parsed `yaml_*.yaml` fixture;
`QORTestYAML` covers `215/215` + exit 0 (no parser regressions). Blast radius:
`QORTestJSONGenerator` prints `[OK](36/36)` + exit 0; `QORTestJSON` crashes with
a null-reference exception that is pre-existing on `main` (it reproduces with
the filter change stashed) and unrelated to this increment. No residual
fidelity gaps.

## Model equality increment (docs/future/AddYAMLGenerator/ModelEqualityComparison) — COMPLETE

`model/valuemodel.h` gained a virtual `bool Equals(const ValueModel&) const`
(false by default) plus a shared `SameTypeAndStyle` helper with the G7
plain/single/double_ tolerance (literal/folded strict). The scalar models
override it: `_null`, `_true`, `_false`, `number` (exact `double` compare),
`string`. `Value::Equals` compares type, style, tag, anchor then delegates to
the model; a free `ValuesEqual` helper compares ref slots (null equal only to
null). `Pair::Equals` compares key/value and `m_explicitKey`.
`Mapping::Equals`/`Sequence::Equals` compare size, `m_flow` and per-entry in
order (order-sensitive), and override the virtual delegating via
`static_cast`. `Document::Equals` compares the recorded version, explicit
start/end markers and the root; `Stream::Equals` compares document count and
per-document equality in stream order. Const trap resolved: `GetType()` is now
const on `ValueModel`, every override and `Value`; `Number::GetValue()`,
`String::GetValue()` and `_False::GetValue()` are const. Gate run 25 Nov 2026:
`qor_yaml.dll`, `QORTestYAML` and the generator exe build clean; the generator
exe run from its build directory prints `[OK](52/52)` + exit 0 (four new
equality cases, including two parses of `yaml_nested.yaml`,
`yaml_gap_alias.yaml` and `yaml_gap_multidoc.yaml` comparing equal);
`QORTestYAML` run from its build directory covers `215/215`.

## Document layer increment (docs/future/AddYAMLGenerator/GenerateDocumentLayer) — COMPLETE

`states/_document.{h,cpp}` writes the recorded `%YAML` directive, `---` start
marker, root through `_value`, trailing newline, and `...` end marker. It owns a
per-document `EmittedNodes` set for anchor/alias identity. `states/_stream.{h,cpp}`
drives each `Document` through `_document`, inserting `---` before documents that
did not record an explicit start. `states/_properties.{h,cpp}` emits the node
property prologue: `*anchor` for repeated nodes, `&anchor`, verbatim
`!<tag>` (G9), and `&anchor !<tag>` when both are present. `_value` threads the
emitted set through `_sequence`/`_mapping`, checks ref identity before routing,
and pushes `_properties` for anchored/tagged/aliased nodes.

The parser first-document explicit-start flag was fixed in
`parser/states/document/stream/l_yaml_stream.cpp`: the stream start now probes
`---` (and directive-document starts) before opening the `Document` entry, so
`Document::m_explicitStart` is recorded for the first explicit document as well
as later documents. `test/components/protocols/yaml/yamlwriter.h` gained
`YAMLStreamWriter` for `Stream` models. Gate run 25 Nov 2026: `qor_yaml.dll`,
`QORTestYAML`, and the generator exe build clean; `QORTestYAML` run from its
build directory covers `215/215`; the generator exe run from its build directory
prints `[OK](48/48)` + exit 0, and `test/data/yamlgen_multidoc.yaml` round-trips
with `---`, the flow mapping root, and `...`.

## Collections increment (docs/future/AddYAMLGenerator/GenerateCollections) — COMPLETE

`states/_sequence.{h,cpp}` and `states/_mapping.{h,cpp}` re-emit the recorded
form (G3): flow inline (`[...]` / `{...}`) when `m_flow`, otherwise block form
one entry per line at the carried indent, with the `? key` / `: value` explicit
form for `m_explicitKey` pairs. Each state builds a step list in its
constructor (single octets plus child `Value` pointers) and Enter walks it,
routing children back through `_value` at indent + 2. A block-collection child
starts its own line, so the parent emits no space before it. `_value` gained an
indent parameter, routes `sequence`/`mapping` to the collection states, and
passes indent + 2 to `_blockscalar`. `test/components/protocols/yaml/
yamlwriter.h` (mirroring `jsonwriter.h`) runs `GeneratorSource<_value>` +
`FileConnector` through one `PODBuffer`; a nested model is written to
`test/data/yamlgen_nested.yaml`. All new TUs compile into `qor_yaml`. Gate run
25 Nov 2026: `qor_yaml.dll` and the exe build clean, the exe run from its build
directory prints `[OK](36/36)` + exit 0, the nested file written.

## Scalars increment (docs/future/AddYAMLGenerator/GenerateScalars) — COMPLETE

`states/_true.{h,cpp}` and `_false.{h,cpp}` write `true`/`false` through
`ASCIIChar` sub-states like `_null`. `states/_number.{h,cpp}` renders the model
double with `std::to_chars` shortest round-trip (G4) and fails on non-finite
values. `states/_string.{h,cpp}` honours the recorded `ScalarStyle`: single
with `''` doubling, double_ with YAML escapes (`\"`, `\\`, `\n`, `\t`, `\r`,
`\u00XX` for C0/DEL, UTF-8 verbatim), plain when safe with a fallback to the
double-quoted form (the plain-safety guard mirrors `YamlEnv::ResolveScalar` so
quoted text keeps the string type; G7 tolerates the style change).
`states/_blockscalar.{h,cpp}` reproduces literal/folded exactly (G8): chomping
from the stored trailing line feeds, folded breaks back to blank lines, an
explicit indentation indicator when the content starts with a space; the
content indent is a constructor parameter (default 2) that the collection
states will carry. `states/_value.{h,cpp}` routes a `Value` by `ValueType` and
style; collections fail until the collections increment. All six TUs compile
into `qor_yaml`. Gate run 25 Nov 2026: `qor_yaml.dll` and the exe build clean,
the exe run from its build directory prints `[OK](24/24)` + exit 0.

## Scaffold increment (docs/future/AddYAMLGenerator/ScaffoldGenerator) — COMPLETE

`generator.h` declares the planned state cluster; `states/_null.{h,cpp}` writes
`null` through `ASCIIChar` sub-states; `qor_yaml` compiles the state and links
`qor_generator`; `QORTestYAMLGenerator` (`test/components/protocols/yaml/generator/`)
is registered in `test/CMakeLists.txt`. Gate run 25 Nov 2026: `qor_yaml.dll` and
the exe build clean, the exe run from its build directory prints `[OK](1/1)` +
exit 0. The stage gate is in force for every later increment.

State cluster (declared in `generator.h`, all implemented):
`_null` (done), `_true` (done), `_false` (done), `_string` (done),
`_number` (done), `_blockscalar` (done), `_value` (done), `_sequence` (done),
`_mapping` (done), `_document` (done), `_stream` (done).

All increments of `docs/future/AddYAMLGenerator` are complete; the round-trip
validation over the full parseable corpus is green.
