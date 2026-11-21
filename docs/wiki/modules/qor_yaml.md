---
Type: WikiPage
PageType: module
Title: "qor_yaml"
Target: qor_yaml
Status: current
LastVerified: 2026-11-21
Claims: 11
Summary: "The YAML 1.2 grammar as 14.4k .cpp lines in eight production-family state TUs; every one of its 141 QOR_YAML marks sits on a spec-named ParserState subclass in a header, and exactly one consumer in the tree links it - the QORTestYAML coverage harness."
Anchors:
  - { kind: in-tree, path: src/components/protocols/yaml, symbol: qor_yaml, verified: 2026-11-21 }
  - { kind: in-tree, path: src/components/protocols/yaml/CMakeLists.txt, symbol: qor_yaml, verified: 2026-11-21 }
  - { kind: in-tree, path: src/components/protocols/yaml/CMakeLists.txt, anchor: commit:a2d6f84155f274706cabacb736f9e12d5b24fdae, verified: 2026-11-21 }
  - { kind: in-tree, path: src/components/protocols/yaml/parser/states/flow_collections.h, symbol: c_flow_sequence, verified: 2026-11-21 }
  - { kind: in-tree, path: src/components/protocols/yaml/parser/states/block_collections.h, symbol: ns_l_block_map_entry, verified: 2026-11-21 }
  - { kind: in-tree, path: src/components/protocols/yaml/model/valuemodel.h, symbol: ValueType, verified: 2026-11-21 }
  - { kind: in-tree, path: test/components/protocols/yaml/CMakeLists.txt, symbol: qor_yaml, verified: 2026-11-21 }
Sources:
  - hook-a2d6f84155-qor_yaml
Judges:
  - cmake --build cmakebuild --target qor_yaml --parallel 8
---

# qor_yaml

The folder documents nothing about itself: there is no `purpose.md` anywhere under
`src/components/protocols/yaml`, and no row of `docs/agent/purposes.md` names it - the
purposes grep for the module comes back empty at the tree this page's anchor pins
(`commit:a2d6f84155`). What the vocabulary is, the state class names state.

- The folder is 48 files: 13 `.cpp` (14,435 lines), 34 `.h` (3,981) and a 24-line
  `CMakeLists.txt`; built SHARED, and `add_library` (`CMakeLists.txt:3-14`) names exactly
  the 13 `.cpp` - `qor_yaml.cpp` and `yaml.cpp` (14 lines each), `parser/env.cpp` (1,003),
  `parser/charclass.cpp` (478), the eight `parser/states/*.cpp` families and
  `parser/states/_4/value.cpp`.
- The grammar is eight `.cpp`/`.h` families under `parser/states/`, sized
  `flow_collections` 2,729, `flow_quoted` 2,300, `block_collections` 1,817,
  `block_scalars` 1,770, `foundational` 1,312, `directives` 1,128, `document` 923,
  `tagprops` 846; the ninth TU `states/_4/value.cpp` is 101 lines.
- `QOR_YAML` has 141 hits in 10 files and every one is a `.h`: the states headers
  (`flow_quoted.h` 31, `flow_collections.h` 27, `foundational.h` 19, `block_scalars.h` 19,
  `directives.h` 14, `block_collections.h` 11, `document.h` 10, `tagprops.h` 8) plus
  `parser/env.h` 1 and `states/_4/value.h` 1. Each mark sits on a `ParserState` subclass
  named after a YAML 1.2 production - `s_indent` (`foundational.h:29`),
  `c_flow_sequence` (`flow_collections.h:89`), `ns_l_block_map_entry`
  (`block_collections.h:130`) - and the target stamps `QOR_YAML` PRIVATE
  (`CMakeLists.txt:19`).
- The link line (`CMakeLists.txt:24`) names eleven libraries - `qor_module qor_host
  qor_current qor_sync qor_injection qor_parser qor_workflow qor_pipeline qor_issue
  qor_error qor_log` - so the grammar stands on both [[qor_parser]] states and
  [[qor_pipeline]] buffers.
- Two `CMakeLists.txt` in the tree name the target: its own and
  `test/components/protocols/yaml/CMakeLists.txt:14`, the `QORTestYAML` executable (`:1`)
  configured at `test/CMakeLists.txt:131` - every other consumer of the grammar builds
  through [[qor_parsersink]] state classes instead of linking this library.
- The value model is header-only in `model/` (11 `.h`): the `ValueType` enum
  (`model/valuemodel.h:10`) with per-type classes overriding `GetType`
  (`mapping.h:19`, `number.h:20`, `sequence.h:19`, `string.h:23`), and `parser/nodes/`
  mirrors the same nine node kinds one level down.
- The one consumer is a coverage harness, not an assertion suite: it names its own wiring -
  "FileConnector -> UnicodeTextFilter -> ParserSink pipeline" - builds a fresh
  `YAMLDocumentReader` per fixture and reports which documents parse
  (`test/components/protocols/yaml/main.cpp:7-9`, `:331-334`).
- The judge build changes nothing: exit 0, an up-to-date log with no `cl.exe` and no
  warning, and `qor_yaml.dll` (4,093,952 bytes) stamped 21 Nov 2026 22:30:27, with
  `QORTestYAML.exe` (1,369,088 bytes, 22:30:28) sitting beside copied runtime dlls
  (`test/components/protocols/yaml/CMakeLists.txt:26-32`).

## Failure modes

- Correctness lives only in the harness: the gap fixtures are a codified list of grammar
  known not to parse - they "deliberately probe grammar the parser has not implemented
  yet" (`test/components/protocols/yaml/main.cpp:8-9`, `:96`) - and the judge build, which
  compiles nothing, cannot distinguish a grammar that parses from one that never did.
- The library has exactly one consumer, so a marked `ParserState` change recompiles the
  library and one test executable only: no downstream module build can catch a semantic
  break in the grammar, only the fixture set can.
- The folder is 14.4k `.cpp` lines with no `purpose.md` and no `purposes.md` row: an
  agent working blind against this grammar has the YAML 1.2 production names in headers
  (`flow_collections.h:89`) as its only in-tree map, and the page's `commit:` anchor is
  what bounds any claim about the family layout it pins.

## See also

[[qor_parser]] [[qor_parsersink]] [[qor_pipeline]] [[qor_workflow]]
[[qor_unicodetextfilter]] [[qor_fileconnector]] [[qor_current]] [[qor_module]]
