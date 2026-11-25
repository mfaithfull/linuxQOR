---
Type: WikiPage
PageType: module
Title: "qor_yaml"
Target: qor_yaml
Status: current
LastVerified: 2026-11-25
Claims: 12
Summary: "The YAML 1.2 grammar as 11.9k .cpp lines in 136 one-class TUs; all 138 QOR_YAML marks sit on spec-named ParserState subclasses in headers, anchors and directives are scoped per document, and exactly one consumer links it - the QORTestYAML coverage harness."
Anchors:
  - { kind: in-tree, path: src/components/protocols/yaml, symbol: qor_yaml, verified: 2026-11-24 }
  - { kind: in-tree, path: src/components/protocols/yaml/CMakeLists.txt, symbol: qor_yaml, verified: 2026-11-24 }
  - { kind: in-tree, path: src/components/protocols/yaml/CMakeLists.txt, anchor: commit:a2d6f84155f274706cabacb736f9e12d5b24fdae, verified: 2026-11-21 }
  - { kind: in-tree, path: src/components/protocols/yaml/CMakeLists.txt, anchor: commit:e16928a6d2586112946ce95ddd38f31642719691, verified: 2026-11-22 }
  - { kind: in-tree, path: src/components/protocols/yaml/CMakeLists.txt, anchor: commit:6bf5fe9e6e9bd8904fa389b52556d3da56bf4d1d, verified: 2026-11-24 }
  - { kind: in-tree, path: src/components/protocols/yaml/parser/states/flow/sequence/c_flow_sequence.h, symbol: c_flow_sequence, verified: 2026-11-24 }
  - { kind: in-tree, path: src/components/protocols/yaml/parser/states/blocks/mapping/frame/ns_l_block_map_entry.h, symbol: ns_l_block_map_entry, verified: 2026-11-24 }
  - { kind: in-tree, path: src/components/protocols/yaml/parser/env.h, symbol: DocumentScope, verified: 2026-11-25 }
  - { kind: in-tree, path: src/components/protocols/yaml/model/valuemodel.h, symbol: ValueType, verified: 2026-11-24 }
  - { kind: in-tree, path: test/components/protocols/yaml/CMakeLists.txt, symbol: qor_yaml, verified: 2026-11-24 }
Sources:
  - hook-a2d6f84155-qor_yaml
  - hook-e16928a6d2-qor_yaml
  - hook-6bf5fe9e6e-qor_yaml
Judges:
  - cmake --build cmakebuild --target qor_yaml --parallel 8
---

# qor_yaml

The folder now documents itself folder by folder - 43 `purpose.md`, one per folder of
`parser/states/` - but no row of `docs/agent/purposes.md` names it: the purposes grep for the
module comes back empty at the tree this page's anchors sit on. What the vocabulary is, the state
class names state it.

- The folder is 339 files: 139 `.cpp` (11,892 lines), 156 `.h` (5,823), 43 `purpose.md` and a
  151-line `CMakeLists.txt`; built SHARED, and `add_library` (`CMakeLists.txt:3-141`) names
  exactly the 139 `.cpp` - `qor_yaml.cpp` (14 lines), `parser/env.cpp` (951), `parser/charclass.cpp`
  (271) and 136 one-class TUs under `parser/states/`.
- Each production is its own class in its own TU under `parser/states/<family>/<sub>/` - the
  families `blocks` (sequence, mapping, scalar), `directives` (entry), `document` (affix, stream),
  `flow` (alias, empty, key, mapping, node, pair, plain, quoted, sequence), `properties` (anchor,
  tag) and `structure` (comment, indent, linebreak, separator) - over 28 shared bases in
  `states/base`; the class-per-file refactor completed at `commit:3431d80d`, and the directives
  family was cut back to `entry` at `commit:6bf5fe9e6e`.
- `QOR_YAML` has 138 hits in 137 `.h` and none in a `.cpp`: one mark per states header except the
  two helper headers (`states/blocks/scalar/header/echomp.h`, `states/structure/context.h`) and
  two in `parser/env.h`. Every mark sits on a `ParserState` subclass named after a YAML 1.2
  production - `s_indent_less_than` (`states/structure/indent/s_indent_less_than.h:14`),
  `c_flow_sequence` (`states/flow/sequence/c_flow_sequence.h:24`), `ns_l_block_map_entry`
  (`states/blocks/mapping/frame/ns_l_block_map_entry.h:18`) - and the target stamps `QOR_YAML`
  PRIVATE (`CMakeLists.txt:146`).
- The link line (`CMakeLists.txt:151`) names eleven libraries - `qor_module qor_host qor_current
  qor_sync qor_injection qor_parser qor_workflow qor_pipeline qor_issue qor_error qor_log` - so
  the grammar stands on both [[qor_parser]] states and [[qor_pipeline]] buffers.
- Document state is scoped to its document: the env's `DocumentScope` frame (`parser/env.h:169`)
  holds the anchor table, the `%TAG` handle table (`m_docScope.m_tagHandles`, `parser/env.h:188`)
  and `m_version` (`parser/env.h:177`), and `l_yaml_stream` opens one scope per document and
  stamps that document's `%YAML` version on its root node before its own directives are parsed,
  per YAML 1.2 6.10.2 and 6.8: an alias, a shorthand tag or a version directive may not cross a
  document boundary. The per-document clear landed inline at `commit:e16928a6d2`; the object-model
  refactor moved it into the env's scope frames.
- Two `CMakeLists.txt` in the tree name the target: its own and
  `test/components/protocols/yaml/CMakeLists.txt:14`, the `QORTestYAML` executable (`:1`)
  configured at `test/CMakeLists.txt:131` - every other consumer of the grammar builds
  through [[qor_parsersink]] state classes instead of linking this library.
- The value model is header-only in `model/` (13 `.h`): the `ValueType` enum
  (`model/valuemodel.h:11`) with per-type classes overriding `GetType`
  (`mapping.h:19`, `number.h:20`, `sequence.h:19`, `string.h:23`), and `parser/nodes/` is a
  single `document.h`: `DocumentNode` wraps one completed document's model root and
  `MakeDocumentNode` emits one per document across the reader boundary without copying the
  model.
- The one consumer is a coverage harness, not an assertion suite: it names its own wiring -
  "FileConnector -> UnicodeTextFilter -> ParserSink pipeline" - builds a fresh
  `YAMLDocumentReader` per fixture and reports which documents parse
  (`test/components/protocols/yaml/main.cpp:7`).
- The judge build changes nothing: exit 0, an up-to-date log with no `cl.exe` and no
  warning, and `qor_yaml.dll` (5,348,864 bytes) stamped 23 Nov 2026 23:51:00, with
  `QORTestYAML.exe` (1,451,520 bytes, 23:51:04) sitting beside copied runtime dlls
  (`test/components/protocols/yaml/CMakeLists.txt:27-29`).

## Failure modes

- Correctness lives only in the harness: the early `yaml_gap_*` fixtures - once-unimplemented
  grammar, now kept as regression coverage (`test/components/protocols/yaml/main.cpp:128-132`) -
  and the judge build, which compiles nothing, cannot distinguish a grammar that parses from one
  that never did.
- The library has exactly one consumer, so a marked `ParserState` change recompiles the
  library and one test executable only: no downstream module build can catch a semantic
  break in the grammar, only the fixture set can.
- The folder is 11.9k `.cpp` lines across 136 one-class TUs with per-folder `purpose.md` but no
  `purposes.md` row: an agent working against this grammar has the YAML 1.2 production names in
  headers (`flow/sequence/c_flow_sequence.h:24`) and the `// doc:` links now carried on those
  headers as its in-tree map, and the page's `commit:` anchors are what bound any claim about the
  layout.

## See also

[[qor_parser]] [[qor_parsersink]] [[qor_pipeline]] [[qor_workflow]]
[[qor_unicodetextfilter]] [[qor_fileconnector]] [[qor_current]] [[qor_module]]
