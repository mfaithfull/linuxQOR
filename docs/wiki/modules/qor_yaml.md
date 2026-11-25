---
Type: WikiPage
PageType: module
Title: "qor_yaml"
Target: qor_yaml
Status: current
LastVerified: 2026-11-25
Claims: 15
Summary: "The YAML 1.2 grammar and its writing cluster as 13.3k .cpp lines in 151 one-class TUs; all 150 QOR_YAML marks sit on spec-named state classes in headers, anchors and directives are scoped per document, and two test executables link it - the QORTestYAML conformance harness and QORTestYAMLGenerator."
Anchors:
  - { kind: in-tree, path: src/components/protocols/yaml, symbol: qor_yaml, verified: 2026-11-24 }
  - { kind: in-tree, path: src/components/protocols/yaml/CMakeLists.txt, symbol: qor_yaml, verified: 2026-11-24 }
  - { kind: in-tree, path: src/components/protocols/yaml/CMakeLists.txt, anchor: commit:a2d6f84155f274706cabacb736f9e12d5b24fdae, verified: 2026-11-21 }
  - { kind: in-tree, path: src/components/protocols/yaml/CMakeLists.txt, anchor: commit:e16928a6d2586112946ce95ddd38f31642719691, verified: 2026-11-22 }
  - { kind: in-tree, path: src/components/protocols/yaml/CMakeLists.txt, anchor: commit:6bf5fe9e6e9bd8904fa389b52556d3da56bf4d1d, verified: 2026-11-24 }
  - { kind: in-tree, path: src/components/protocols/yaml/CMakeLists.txt, anchor: commit:20def3689868089d9245b182f7dd101e8547a4f3, verified: 2026-11-25 }
  - { kind: in-tree, path: src/components/protocols/yaml/parser/states/flow/sequence/c_flow_sequence.h, symbol: c_flow_sequence, verified: 2026-11-24 }
  - { kind: in-tree, path: src/components/protocols/yaml/parser/states/blocks/mapping/frame/ns_l_block_map_entry.h, symbol: ns_l_block_map_entry, verified: 2026-11-24 }
  - { kind: in-tree, path: src/components/protocols/yaml/parser/env.h, symbol: DocumentScope, verified: 2026-11-25 }
  - { kind: in-tree, path: src/components/protocols/yaml/parser/env.cpp, symbol: PeekQuotedStart, verified: 2026-11-25 }
  - { kind: in-tree, path: src/components/protocols/yaml/parser/states/document/stream/l_yaml_stream.cpp, symbol: l_yaml_stream, verified: 2026-11-25 }
  - { kind: in-tree, path: src/components/protocols/yaml/generator/generator.h, symbol: _stream, verified: 2026-11-25 }
  - { kind: in-tree, path: src/components/protocols/yaml/model/valuemodel.h, symbol: ValueType, verified: 2026-11-24 }
  - { kind: in-tree, path: test/components/protocols/yaml/CMakeLists.txt, symbol: qor_yaml, verified: 2026-11-24 }
Sources:
  - hook-a2d6f84155-qor_yaml
  - hook-e16928a6d2-qor_yaml
  - hook-6bf5fe9e6e-qor_yaml
  - hook-20def36898-qor_yaml
Judges:
  - cmake --build cmakebuild --target qor_yaml --parallel 8
---

# qor_yaml

The folder documents itself folder by folder - 44 `purpose.md`, one per folder of
`parser/states/` plus one for `generator/`, and a `generator/status.md` - but no row of
`docs/agent/purposes.md` names it: the purposes grep for the module comes back empty at the tree
this page's anchors sit on. What the vocabulary is, the state class names state it.

- The folder is 366 files: 151 `.cpp` (13,321 lines), 169 `.h` (6,604), 44 `purpose.md`,
  `generator/status.md` and a 163-line `CMakeLists.txt`; built SHARED, and `add_library`
  (`CMakeLists.txt:3-153`) names exactly the 151 `.cpp` - `qor_yaml.cpp` (14 lines),
  `parser/env.cpp` (970), `parser/charclass.cpp` (271), 136 one-class TUs under `parser/states/`
  and 12 under `generator/states/`.
- Each production is its own class in its own TU under `parser/states/<family>/<sub>/` - the
  families `blocks` (sequence, mapping, scalar), `directives` (entry), `document` (affix, stream),
  `flow` (alias, empty, key, mapping, node, pair, plain, quoted, sequence), `properties` (anchor,
  tag) and `structure` (comment, indent, linebreak, separator) - over 29 shared bases in
  `states/base`; the class-per-file refactor completed at `commit:3431d80d`, and the directives
  family was cut back to `entry` at `commit:6bf5fe9e6e`.
- `generator/states/` is the writing cluster: 12 `_name` TUs (`_stream`, `_document`, `_properties`,
  `_value`, `_mapping`, `_sequence`, `_blockscalar`, `_string`, `_number`, `_true`, `_false`,
  `_null`) forward-declared in `generator/generator.h` as "the states that make up the YAML writing
  cluster", built into this same library and driven through [[qor_generator]] states.
- `QOR_YAML` has 150 hits in 149 `.h` and none in a `.cpp`: one mark per states header - parser and
  generator - except the two helper headers (`states/blocks/scalar/header/echomp.h`,
  `states/structure/context.h`) and two in `parser/env.h`. Every mark sits on a parser or generator
  state class named after a YAML 1.2 production - `s_indent_less_than`
  (`states/structure/indent/s_indent_less_than.h:14`), `c_flow_sequence`
  (`states/flow/sequence/c_flow_sequence.h:24`), `ns_l_block_map_entry`
  (`states/blocks/mapping/frame/ns_l_block_map_entry.h:18`) - and the target stamps `QOR_YAML`
  PRIVATE (`CMakeLists.txt:158`).
- The link line (`CMakeLists.txt:163`) names twelve libraries - `qor_module qor_host qor_current
  qor_sync qor_injection qor_parser qor_generator qor_workflow qor_pipeline qor_issue qor_error
  qor_log` - so grammar and generator stand on [[qor_parser]] and [[qor_generator]] states over
  [[qor_pipeline]] buffers.
- Document state is scoped to its document: the env's `DocumentScope` frame (`parser/env.h:169`)
  holds the anchor table, the `%TAG` handle table (`m_docScope.m_tagHandles`, `parser/env.h:188`)
  and `m_version` (`parser/env.h:177`), and `l_yaml_stream` opens one scope per document and
  stamps that document's `%YAML` version on its root node before its own directives are parsed,
  per YAML 1.2 6.10.2 and 6.8: an alias, a shorthand tag or a version directive may not cross a
  document boundary. The per-document clear landed inline at `commit:e16928a6d2`; the object-model
  refactor moved it into the env's scope frames.
- `l_yaml_stream::Run` decides explicit-start from the stream's first byte: a leading `%`
  c-directive or a `---` marker sets `m_explicitStart` on the pushed document
  (`parser/states/document/stream/l_yaml_stream.cpp:95-125`, `commit:20def368`).
- `PeekKeyColon` treats a quote as a token start only when it is glued to nothing on its left:
  `PeekQuotedStart` (`parser/env.cpp:283`) gates both quote arms (`parser/env.cpp:425`, `:471`),
  so a quote inside plain-scalar text no longer opens a quoted token (`commit:20def368`).
- Three `CMakeLists.txt` in the tree name the target: its own,
  `test/components/protocols/yaml/CMakeLists.txt:14` - the `QORTestYAML` executable (`:1`)
  configured at `test/CMakeLists.txt:132` - and
  `test/components/protocols/yaml/generator/CMakeLists.txt:18` - `QORTestYAMLGenerator` (`:1`)
  configured at `test/CMakeLists.txt:133`; every other consumer of the grammar builds through
  [[qor_parsersink]] state classes instead of linking this library.
- The value model is header-only in `model/` (13 `.h`): the `ValueType` enum
  (`model/valuemodel.h:11`) with per-type classes overriding `GetType`
  (`mapping.h:21`, `number.h:21`, `sequence.h:20`, `string.h:24`), and `parser/nodes/` is a
  single `document.h`: `DocumentNode` wraps one completed document's model root and
  `MakeDocumentNode` emits one per document across the reader boundary without copying the
  model.
- `QORTestYAML` is a conformance harness, not a bare reporter: it runs every `yaml_*.yaml` fixture
  through the "FileConnector -> UnicodeTextFilter -> ParserSink" pipeline and checks each against
  its expectation - status, document count, root type, tag/anchor probes, `%YAML` version
  (`test/components/protocols/yaml/main.cpp:5-13`); `QORTestYAMLGenerator` drives the 12 generator
  state classes through qor tdd assertions
  (`test/components/protocols/yaml/generator/test_yamlgenerator.cpp`, 1,454 lines).
- The judge build changes nothing: exit 0, an up-to-date log with no `cl.exe` and no
  warning, and `qor_yaml.dll` (4,530,176 bytes) stamped 25 Nov 2026 22:53:14, with
  `QORTestYAML.exe` (1,445,376 bytes, 16:38:43) sitting beside copied runtime dlls
  (`test/components/protocols/yaml/CMakeLists.txt:26-32`).

## Failure modes

- Correctness lives in the fixture harness: the `yaml_gap_*` rows - once-unimplemented grammar,
  now kept as regression coverage expected to parse
  (`test/components/protocols/yaml/main.cpp:128-145`) - and the per-fixture conformance
  expectations are the only semantic check; the judge build, which compiles nothing on an
  up-to-date tree, cannot distinguish a grammar that parses from one that never did.
- The library has two test consumers, so a marked `ParserState` change recompiles the library and
  two test executables only: no downstream module build can catch a semantic break in the
  grammar, only the fixture set and the generator test can.
- The folder is 13.3k `.cpp` lines across 148 one-class state TUs with per-folder `purpose.md` but
  no `purposes.md` row: an agent working against this grammar has the YAML 1.2 production names in
  headers (`flow/sequence/c_flow_sequence.h:24`) and the `// doc:` links now carried on those
  headers as its in-tree map, and the page's `commit:` anchors are what bound any claim about the
  layout.

## See also

[[qor_parser]] [[qor_parsersink]] [[qor_pipeline]] [[qor_workflow]] [[qor_generator]]
[[qor_unicodetextfilter]] [[qor_fileconnector]] [[qor_current]] [[qor_module]]
