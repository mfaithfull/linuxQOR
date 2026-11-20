---
Type: WikiPage
PageType: module
Title: "qor_deserializersink"
Target: qor_deserializersink
Status: current
LastVerified: 2026-11-20
Claims: 16
Summary: "The Experimental sink that feeds pipeline bytes into the qor_serialize Deserializer: a 178-line folder now carrying BSL SPDX, whose export macro is misspelled, whose link line drops qor_log the generators still list and omits the library its own header names, and whose Pull ternary tests a zero-valued enumerator so the source is never read."
Anchors:
  - { kind: in-tree, path: src/components/data/pipeline/sinks/deserializersink, symbol: qor_deserializersink, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/data/pipeline/sinks/deserializersink/CMakeLists.txt, symbol: qor_deserializersink, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/data/pipeline/sinks/deserializersink/CMakeLists.txt, anchor: commit:0d390e46a61544c0cb27fbf7d3ab8683a7568b02, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/data/pipeline/sinks/deserializersink/deserializersink.h, symbol: BaseDeserializerSink, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/data/pipeline/sinks/deserializersink/deserializersink.cpp, symbol: BaseDeserializerSink::Push, verified: 2026-11-20 }
  - { kind: in-tree, path: src/framework/data/pipeline/flow.h, symbol: FlowState, verified: 2026-11-20 }
  - { kind: in-tree, path: src/framework/data/pipeline/element.h, symbol: Element::FlowMode, verified: 2026-11-20 }
  - { kind: in-tree, path: src/framework/data/resources/CMakeLists.txt, symbol: qor_deserializersink, verified: 2026-11-20 }
Sources:
  - hook-0d390e46a6-qor_deserializersink
Judges:
  - cmake --build cmakebuild --target qor_deserializersink --parallel 8
---

# qor_deserializersink

Configured at `src/components/data/pipeline/sinks/CMakeLists.txt:2`; the folder is 4 files,
178 lines: 13-line `CMakeLists.txt`, 74-line `deserializersink.h`, 77-line
`deserializersink.cpp`, 14-line bootstrap. All three sources carry the copyright line
`2008 - Present` plus `SPDX-License-Identifier: BSL-1.0` at `:1-2`, and `FEATURES.md:102`
keeps the "Experimental" badge.

- Flow is Write→Pull→Push in the `pipeline::FlowState` vocabulary (`flow.h:9-16`):
  `Write` (`deserializersink.cpp:17-33`) answers `Empty` and logs `"Nothing to Write!"`
  when `unitsToWrite == 0` (`:20`, `:30`), otherwise runs `Pull` and only then
  `Push` - and only `if IsProgress` (`:22-25`, `flow.h:35`).
- `Push` (`deserializersink.cpp:41-75`) requests buffer units (`:46-49`), calls the
  pure-virtual `Read` (`:50`, implemented at `deserializersink.h:64-69` as
  `Context::SetData` + `Deserializer::Read` + return of `Context::GetPosition`), and
  converts `bytesParsed / buffer->GetUnitSize()` into acknowledged units (`:58-59`) -
  zero-parsed-with-EOS answers `EndOfStream` (`:52-55`), zero-parsed-without-EOS answers
  `Error` (`:63-66`), a null buffer logs `serious("No buffer on Deserializer Sink.")`
  and answers `Error` (`:68-72`), and parsed data answers `Ok` after
  `OnWriteSuccess(unitsWritten)` (`:60-61`).
- `DeserializerSink<TObjectState>` (`deserializersink.h:38-70`) is the half the library
  ships: an intrusive-refs state object created with `new_ref<TObjectState>(&m_deserializer)`
  and pinned as the deserializer's initial state (`:43-46`); the base holds a
  `Deserializer` and a `Context` member by value/ref (`:34-35`).
- The export macro is `QOR_DESERIALSINK` - a truncated spelling of the target, applied
  bare via `qor_pp_module_interface(QOR_DESERIALSINK)` on the class
  (`deserializersink.h:14`) and as the compile definition (`CMakeLists.txt:8`); it is
  missing the middle syllable.
- Link line is the six-set `qor_module qor_signals qor_pipeline qor_error qor_workflow
  qor_parser` (`CMakeLists.txt:13`) - no longer the widest of the four sinks:
  `qor_parsersink` keeps seven including `qor_log` (its `:13`), `qor_datasink` four and
  `qor_stringsink` three (both `:13`).
- `docs/agent/repo_map.md:90` and `docs/agent/deps.dot:111` still list the seven-set with
  `qor_log` for this target: the generated docs trail the link line in the tree at the
  pinned commit.
- The header includes `src/components/io/deserializer/deserializer.h` and `context.h`
  (`deserializersink.h:9-10`); those classes are built by the `qor_serialize` target
  (`repo_map.md:98`), which this sink does not link.
- Its only consumer in the tree is a framework library: `qor_resources` links
  `qor_deserializersink` (`src/framework/data/resources/CMakeLists.txt:23`) - a
  framework→components edge - and closes the missing serialize edge itself by naming
  `qor_serialize` in the same `target_link_libraries` command (`:21-23`).
- Those consumers instantiate the templates the library never does:
  `src/framework/data/resources/types/font/reader.h:31` uses
  `DeserializerSink<DesignatorState>` and `:42` uses `DeserializerSink<TTFInitialState>` -
  no state type is named in this folder, so the dll exports the base and the template
  work happens in the consumer.
- No test target links it: a tree-wide `qor_deserializersink` search finds one linking
  `CMakeLists.txt` line outside docs - `src/framework/data/resources/CMakeLists.txt:23`.
- `docs/agent/purposes.md:90` gives it the shared one-line row "pipeline sinks".

## Failure modes

- The Pull ternary tests a zero-valued enumerator: `Pull` (`deserializersink.cpp:35-39`)
  conditions on bare `FlowMode::Pull` (`:37`), `Element::FlowMode` declares `Pull` first
  so the enumerator is 0 (`element.h:19-23`), and with the `GetFlowMode() ==` comparison
  absent the condition is always false: the source `Read` never runs in any flow mode and
  `Pull` always answers `Ok`.
- The output parameter is the input count: `Write` calls `Push(unitsWritten, unitsWritten)`
  (`deserializersink.cpp:25`) - with `Pull` never writing `unitsWritten` (`:37`), the
  number of units the sink parses equals whatever the caller's `unitsWritten` variable
  held on entry; an entry value of 0 makes `Push` answer `Empty` without reading the
  buffer at all (`:44`, `:74`).
- Mid-unit truncation re-feeds bytes: `unitsWritten = bytesParsed / buffer->GetUnitSize()`
  (`:58`) integer-divides with no divisibility test, and `ReadAcknowledge(unitsWritten)`
  (`:59`) acknowledges whole units only - if the parse stops inside a multi-byte unit, the
  partial bytes stay in the buffer and are re-presented to `Read` on the next call.
- The link edge to `qor_serialize` is absent from `CMakeLists.txt:13`: every consumer
  that includes `deserializersink.h` must discover and link `qor_serialize` itself -
  `qor_resources` does (`:23`), and nothing here tells the next one.
- Zero falsification coverage: no test links the target, so the only thing that proves
  this folder compiles is the `qor_resources` build plus the judge above - the `:25`,
  `:37` and `:58` defects are unobservable to the test tree today.

## See also

[[qor_signals]] [[qor_pipeline]] [[qor_parser]] [[qor_module]] [[qor_datasink]]
[[qor_log]] [[qor_workflow]] [[qor_serialize]]
