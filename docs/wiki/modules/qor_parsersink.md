---
Type: WikiPage
PageType: module
Title: "qor_parsersink"
Target: qor_parsersink
Status: current
LastVerified: 2026-11-20
Claims: 14
Summary: "The code-point sink that closes the filter-to-parser chain: Push assigns Parse's measured delta to unitsWritten and answers Empty/Error, but no call path returns Ok, so the sink's success signal never fires; Reset re-arms on the buffer's EOS flag, not on any sink-side EOD state."
Anchors:
  - { kind: in-tree, path: src/components/data/pipeline/sinks/parsersink, symbol: qor_parsersink, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/data/pipeline/sinks/parsersink/CMakeLists.txt, anchor: commit:cc76ea1e26113cbceca6c40080c519749f619229, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/data/pipeline/sinks/parsersink/parsersink.h, symbol: BaseParserSink, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/data/pipeline/sinks/parsersink/parsersink.cpp, symbol: BaseParserSink::Push, verified: 2026-11-20 }
  - { kind: in-tree, path: src/framework/data/pipeline/flow.h, symbol: FlowState, verified: 2026-11-20 }
  - { kind: in-tree, path: src/framework/data/pipeline/sink.h, symbol: Sink::Push, verified: 2026-11-20 }
  - { kind: in-tree, path: test/components/protocols/yaml/CMakeLists.txt, symbol: qor_parsersink, verified: 2026-11-18 }
Sources:
  - hook-cc76ea1e26-qor_parsersink
Judges:
  - cmake --build cmakebuild --target qor_parsersink --parallel 8
---

# qor_parsersink

Configured at `src/components/data/pipeline/sinks/CMakeLists.txt:3`; the folder is 4 files,
187 lines: 13-line `CMakeLists.txt`, 85-line `parsersink.h`, 53-line `parsersink.cpp`,
36-line bootstrap. The `.h`/`.cpp` carry the BSL SPDX line (`:2` each), the bootstrap the
23-line MIT block with no SPDX (`:1-3`). `FEATURES.md:91` carries it as bare "Semi stable" -
a status with no description sentence.

- `BaseParserSink : public pipeline::Sink` (`parsersink.h:17`) holds a `data::Parser` by value
  (`:31`) and a `ref_of<data::AbstractDataContext>` (`:30`); `Push`
  (`parsersink.cpp:24-46`) calls `Parse` and never touches the buffer itself -
  "Parse will read buffer incrementally through context" (`:33` comment).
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
  (`test/components/protocols/yaml/CMakeLists.txt:15`), and `qor_resources`
  (`src/framework/data/resources/CMakeLists.txt:22`).
- The fourth consumer is not built: `examples/experimental/requestread/CMakeLists.txt:15`
  links it, but `requestread` is not among the subdirectories
  `examples/experimental/CMakeLists.txt` configures - that `ParserSink<request>`
  instantiation never compiles.
- `Push` (`parsersink.cpp:24-46`) answers the `pipeline::FlowState` vocabulary
  (`flow.h:9-15`): `Empty` when `unitsToWrite == 0` or after a parse (`:27`, `:45`),
  `Error` only for a null buffer (`:38`). The base `Sink::Push` that maps buffer state to
  `Stalled`/`EndOfStream`/`Ok` (`sink.cpp:157-194`) is wholly replaced by this override.
- `unitsWritten` is the parse result: `unitsWritten = Parse()` (`parsersink.cpp:33`), and
  `ParserSink::Parse` returns the position delta
  `m_sourceContext->GetPosition() - initialPosition` (`parsersink.h:76-79`) - a count of
  code points consumed in this call, not a cumulative position.
- The sink has no EOD state of its own: no `SetEOD` or end-of-data flag exists anywhere in
  the tree, and `Reset` (`parsersink.h:53-67`) gates re-arming on
  `GetBuffer() && !buffer->GetEOS()` (`:57`), logging
  `"EOS reached. Reset not possible."` (`:65`). The flag is set upstream only -
  `copyfilter.cpp:25` and `inlineprocessor.h:115` propagate the source EOS - nothing in
  this folder writes it.
- The judge compiles both named `.cpp` into a 1,046,528-byte dll (`run 20 Nov 2026`) with
  2 warnings, both C4100 `alignment: unreferenced parameter` from the included
  `src/framework/app/workflow/tefallocator.h:27,93` - none from this folder's sources.
- `docs/agent/purposes.md:90` gives it the shared "pipeline sinks" row.

## Failure modes

- `Push` never returns `Ok`: a call that consumed data still answers `Empty`
  (`parsersink.cpp:27`, `:33`, `:45`), so `Sink::Write` returns `Empty` after `Push`
  (`sink.cpp:74-79`), `ShouldContinue` is false at that stage (`flow.h:39`), and the
  success signal the old `OnWriteSuccess` call fired - `WriteSuccessSignal`
  (`sink.cpp:83-86`) - now has no caller in this sink: the measured count reaches the
  out-param but never the pipeline's observers.
- The null-buffer path leaves the caller's `unitsWritten` untouched: the assignment runs
  only inside the buffer test (`parsersink.cpp:31-34`), and the result is `Error` (`:38`).
- Default-ctor template nulls the context: the no-buffer ctor (`parsersink.h:39-42`) leaves
  `m_sourceContext` empty, and `Parse` (`:76`) dereferences it before any buffer test -
  a consumer that constructs `ParserSink<T>()` and later resets or parses crashes on the
  ref, not on a check.
- The dead base `Parse` message misstates the API: `fatal("...Please overrride bool
  Parse(byte*, size_t)...")` (`parsersink.cpp:50`) - the real virtual is `size_t Parse()`
  (`parsersink.h:28`), the spelling is `overrride`, and the closing namespace comment
  (`cpp:53`) says `qor::parser::components` where the code says `qor::pipeline::components`
  (`parsersink.h:15`).
- Two logging entry points in one header: `log::Debug("EOS reached...")` is the flyer class
  (`parsersink.h:65`, `src/qor/flyers/log/debug.h:12`) while `log::debug(...)` at
  `parsersink.h:78` and `parsersink.cpp:43` is the release-elided function
  (`debug.h:23-31`) - mixed casing with different lifetime semantics in the same file.

## See also

[[qor_module]] [[qor_signals]] [[qor_pipeline]] [[qor_parser]] [[qor_unicodetextfilter]]
[[qor_deserializersink]] [[qor_datasink]] [[qor_jsondata]]

Not yet paged: the `requestread` example (never configured, so not a wiki unit), the
`CodePointContext` inside `qor_parser`, and `qor_resources`.
