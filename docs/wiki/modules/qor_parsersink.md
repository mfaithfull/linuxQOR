---
Type: WikiPage
PageType: module
Title: "qor_parsersink"
Target: qor_parsersink
Status: current
LastVerified: 2026-11-24
Claims: 14
Summary: "The code-point sink that closes the filter-to-parser chain: Push assigns Parse's measured delta to unitsWritten, answers Ok and fires the success signal when the parse consumed units and EndOfStream when it consumed none on an EOS buffer; Reset re-arms unconditionally, with no EOS gate and no sink-side EOD state."
Anchors:
  - { kind: in-tree, path: src/components/data/pipeline/sinks/parsersink, symbol: qor_parsersink, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/data/pipeline/sinks/parsersink/CMakeLists.txt, anchor: commit:cc76ea1e26113cbceca6c40080c519749f619229, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/data/pipeline/sinks/parsersink/CMakeLists.txt, anchor: commit:9ad9b80d25a07687de02054195e949806edadfeb, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/data/pipeline/sinks/parsersink/CMakeLists.txt, anchor: commit:fe85cade0b459f9e3f02e3b69d7f1bb308f8b921, verified: 2026-11-21 }
  - { kind: in-tree, path: src/components/data/pipeline/sinks/parsersink/CMakeLists.txt, anchor: commit:b17b0ac021570618948bc4c60b5ea1f7f6d89048, verified: 2026-11-22 }
  - { kind: in-tree, path: src/components/data/pipeline/sinks/parsersink/parsersink.h, symbol: BaseParserSink, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/data/pipeline/sinks/parsersink/parsersink.cpp, symbol: BaseParserSink::Push, verified: 2026-11-20 }
  - { kind: in-tree, path: src/framework/data/pipeline/flow.h, symbol: FlowState, verified: 2026-11-20 }
  - { kind: in-tree, path: src/framework/data/pipeline/sink.h, symbol: Sink::Push, verified: 2026-11-20 }
  - { kind: in-tree, path: test/components/protocols/yaml/CMakeLists.txt, symbol: qor_parsersink, verified: 2026-11-18 }
Sources:
  - hook-cc76ea1e26-qor_parsersink
  - hook-9ad9b80d25-qor_parsersink
  - hook-fe85cade0b-qor_parsersink
  - hook-b17b0ac021-qor_parsersink
Judges:
  - cmake --build cmakebuild --target qor_parsersink --parallel 8
---

# qor_parsersink

Configured at `src/components/data/pipeline/sinks/CMakeLists.txt:3`; the folder is 4 files,
191 lines: 13-line `CMakeLists.txt`, 78-line `parsersink.h`, 64-line `parsersink.cpp`,
36-line bootstrap. The `.h`/`.cpp` carry the BSL SPDX line (`:2` each), the bootstrap the
23-line MIT block with no SPDX (`:1-3`). `FEATURES.md:91` carries it as bare "Semi stable" -
a status with no description sentence.

- `BaseParserSink : public pipeline::Sink`   (`parsersink.h:17`) holds a `data::Parser` by value
  (`:31`) and a `ref_of<data::AbstractDataContext>` (`:30`); `Push`
  (`parsersink.cpp:26-57`) calls `Parse` and never touches the buffer itself -
  "Parse will read buffer incrementally through context" (`:35` comment).
- `ParserSink<TObjectState>`'s buffer ctor (`parsersink.h:44-49`) pins the context to
  `data::parser::CodePointContext(&buffer)` (`:47`) - this sink consumes code points, not
  bytes, which is why it is the sink half of the `unicodetextfilter`-to-parser chain:
  `test/components/formats/json/jsonreader.h:52-53` holds the filter and this sink side by
  side.
- Template state wiring mirrors the deserializer sibling: `new_ref<TObjectState>(&m_parser)`
  plus `SetInitialStep` (`:39-42`). The tree instantiates it four ways: `JSONPartObjectT`
  (`jsonreader.h:53`), `data::parser::json::object` (`:86`),
  `protocols::yaml::mapping` (`test_yaml.cpp:25`), and the http `request` state
  (`examples/experimental/requestread/requestreader.h:37`).
- Link line is the same seven-set as `qor_deserializersink` - `qor_module qor_signals
  qor_pipeline qor_error qor_log qor_workflow qor_parser` (`CMakeLists.txt:13`,
  `docs/agent/repo_map.md:91`, `docs/agent/deps.dot:112`) - and here the parser edge is
  actually present, unlike that sibling's missing `qor_serialize` (its link line ends at
  `qor_error`, `datasink` quartet shape).
- It has the most configured consumers of the four sinks: the json test
  (`test/components/formats/json/CMakeLists.txt:17`, `:24`), the yaml test
  (`test/components/protocols/yaml/CMakeLists.txt:14`), and `qor_resources`
  (`src/framework/data/resources/CMakeLists.txt:22`).
- The fourth consumer is not built: `examples/experimental/requestread/CMakeLists.txt:15`
  links it, but `requestread` is not among the subdirectories
  `examples/experimental/CMakeLists.txt` configures - that `ParserSink<request>`
  instantiation never compiles.
- `Push` (`parsersink.cpp:26-57`) answers the `pipeline::FlowState` vocabulary
  (`flow.h:9-15`): `Empty` when `unitsToWrite == 0` (`:52-56`), `Ok` with
  `OnWriteSuccess(unitsWritten)` when the parse consumed units (`:36-40`), `EndOfStream` when
  it consumed none and the buffer's EOS flag is set (`:41-44`), `Error` - after
  `serious("No buffer on Parser Sink.")` - only for a null buffer (`:46-50`). It reads the
  buffer's EOS flag but never moves units through it. The base `Sink::Push` that maps buffer
  state to `Stalled`/`EndOfStream`/`Ok` (`sink.cpp:157-194`) is wholly replaced by this
  override.
- `unitsWritten` is the parse result: `unitsWritten = Parse()` (`parsersink.cpp:35`), and
  `ParserSink::Parse` returns the position delta
  `m_sourceContext->GetPosition() - initialPosition` (`parsersink.h:66-73`) - a count of
  code points consumed in this call, not a cumulative position.
- The sink has no EOD state of its own: no `SetEOD` or end-of-data flag exists anywhere in
  the tree, and `Reset` (`parsersink.h:53-60`) re-arms unconditionally - `m_parser.Reset()`
  (`:56`, added at `commit:b17b0ac021`), context `Reset()` plus a fresh `TObjectState`
  (`:57-59`) - with no EOS gate and no log; the
  `"EOS reached. Reset not possible."` branch is gone since `commit:9ad9b80d25`. The flag
  is set upstream only -
  `copyfilter.cpp:25` and `inlineprocessor.h:115` propagate the source EOS - nothing in
  this folder writes it.
- The judge compiles the named `.cpp` into a 1,046,528-byte dll (stamped 22 Nov 2026
  00:45:50, rebuilt with the parser reset `commit:b17b0ac021` put into `Reset`); a re-run prints
  up-to-date lines only, no `cl.exe` and no warning - the 2 C4100 `alignment: unreferenced
  parameter` warnings come from the included
  `src/framework/app/workflow/tefallocator.h:27,93` - none from this folder's sources.
- `docs/agent/purposes.md:90` gives it the shared "pipeline sinks" row.

## Failure modes

- The `EndOfStream` answer needs a dry parse on a flagged buffer: `Ok` fires only when
  `unitsWritten > 0` (`parsersink.cpp:36-40`), and `EndOfStream` only when the parse consumed
  nothing while `buffer->GetEOS()` is set (`:41-44`); since `commit:9ad9b80d25` the success
  signal `WriteSuccessSignal` fires again - `OnWriteSuccess(unitsWritten)` (`:39`) is the only
  caller-side path - and the zero-unit call still answers the initial `Empty` (`:29`, `:56`).
- The null-buffer path leaves the caller's `unitsWritten` untouched: the assignment runs
  only inside the buffer test (`parsersink.cpp:33-36`), and the result is `Error` (`:49`).
- Default-ctor template nulls the context: the no-buffer ctor (`parsersink.h:39-42`) leaves
  `m_sourceContext` empty, and both `Parse` (`:69`) and `Reset` (`:57`) dereference it before
  any buffer test -
  a consumer that constructs `ParserSink<T>()` and later resets or parses crashes on the
  ref, not on a check.
- The dead base `Parse` message misstates the API: `fatal("...Please overrride bool
  Parse(byte*, size_t)...")` (`parsersink.cpp:61`) - the real virtual is `size_t Parse()`
  (`parsersink.h:28`), the spelling is `overrride`, and the closing namespace comment
  (`cpp:64`) says `qor::parser::components` where the code says `qor::pipeline::components`
  (`parsersink.h:75`).
- Release-elided logging with no flyer left: `log::debug("Nothing to Push!")`
  (`parsersink.cpp:54`) and `log::debug("Parser consumed {0} bytes.")` (`parsersink.h:71`)
  are the release-elided function (`src/qor/flyers/log/debug.h:23-31`), while the error paths
  use the `serious`/`fatal` flyers (`parsersink.cpp:48`, `:61`); the `log::Debug` flyer call
  the old `Reset` carried is gone since `commit:9ad9b80d25`.

## See also

[[qor_module]] [[qor_signals]] [[qor_pipeline]] [[qor_parser]] [[qor_unicodetextfilter]]
[[qor_deserializersink]] [[qor_datasink]] [[qor_jsondata]]

Not yet paged: the `requestread` example (never configured, so not a wiki unit), the
`CodePointContext` inside `qor_parser`, and `qor_resources`.
