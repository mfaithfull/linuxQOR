---
Type: WikiPage
PageType: module
Title: "qor_datasink"
Target: qor_datasink
Status: current
LastVerified: 2026-11-20
Claims: 15
Summary: "The pull-mode read end of the pipeline: a 125-line Sink whose Extract pumps a FlowState delegate callback, whose Push answers Ok/Stalled/EndOfStream/Error, and which is wrapped by a header-only reflection-driven Reader - whose Read helpers throw away the one bool that reports truncation."
Anchors:
  - { kind: in-tree, path: src/components/data/pipeline/sinks/datasink, symbol: qor_datasink, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/data/pipeline/sinks/datasink/CMakeLists.txt, symbol: qor_datasink, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/data/pipeline/sinks/datasink/CMakeLists.txt, anchor: commit:3faf404950e3e3235fe08ae9b057f6ad260ec36b, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/data/pipeline/sinks/datasink/CMakeLists.txt, anchor: commit:07a6485b94d9070fe1ead8316df67cc226907b8c, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/data/pipeline/sinks/datasink/datasink.h, symbol: DataSink, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/data/pipeline/sinks/datasink/datasink.cpp, symbol: DataSink::Extract, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/data/pipeline/sinks/datasink/reader.h, symbol: Reader, verified: 2026-11-20 }
  - { kind: in-tree, path: test/pipeline/CMakeLists.txt, symbol: qor_datasink, verified: 2026-11-20 }
Sources:
  - hook-3faf404950-qor_datasink
  - hook-07a6485b94-qor_datasink
Judges:
  - cmake --build cmakebuild --target qor_datasink --parallel 8
---

# qor_datasink

Configured at `src/components/data/pipeline/sinks/CMakeLists.txt:1`; the folder is 5 files,
311 lines: 13-line `CMakeLists.txt`, 49-line `datasink.h`, 125-line `datasink.cpp`, 110-line
`reader.h`, 14-line `qor_datasink.cpp`. It is the "Stable" one of the four sinks -
`FEATURES.md:52` gives it the family's only full-sentence row ("Binary and structured data sink
for Pipeline"), where stringsink gets `:81`, parsersink `:91` and deserializersink `:102`.

- `DataSink : public qor::pipeline::Sink` (`datasink.h:18`) is a read end, not a write end:
  `Extract(byte*, size_t)` (`datasink.cpp:28-44`) pumps until the count arrives or the source
  runs dry, and its verdict is `totalPumped == byteCount` (`:43`).
- The sink has no pump of its own: `Push` (`datasink.cpp:48-77`) clamps
  `min(unitsToWrite, buffer->ReadCapacity())` (`:56`) into a `pipeline::FlowState` - `Ok`
  (`:59`), `EndOfStream` when the zero clamp finds the buffer's EOS flag (`:63`), `Stalled`
  at zero without it (`:67`), `Error` when no buffer is set (`:73`) - and the driving force
  is the `Delegate<pipeline::FlowState(size_t&, size_t)>` callback (`datasink.h:44`) invoked
   at `datasink.cpp:36`, which `reader.h:103` binds as
   `Delegate<pipeline::FlowState(size_t&,size_t)>::Create<Filter, &Filter::Pump>(&m_pipeline)` -
   the base `Filter::Pump` member taken against the `Pipeline` member, since
   `commit:07a6485b94`. That is why a
   sink folder ships a pipeline-wiring header.
- `reader.h` (110 lines) is a header-only `Reader` (`:22`): it owns `DataSink`, `ByteBuffer` and
  `Pipeline` (`:88-90`), sets `Element::Pull` (`:102`), and exposes `Read<T>` constrained to
  arithmetic types (`:54`) and `operator>>` constrained to standard-layout + trivially-copyable
  (`:67`); `ReadStructure` (`:74-84`) extracts a struct field-by-field through
  `qor::reflection::for_each_field` (`:78`).
- Byte order is a member, defaulting to `arch::Endian::network` (`datasink.h:43`); when it
  differs from the host, `ExtractBufferValue` (`datasink.cpp:102-123`) reverses each arriving
  chunk into `space[index + (size-totalRead)]` (`:113`) - chunks land at their final
  little-endian offsets no matter how the stream splits the value; the host-order path fills
  forward (`:119`).
- The judge compiles both named `.cpp` (`CMakeLists.txt:3`) into a dll with 0 warnings -
   cleanest of the sinks so far.
- Link line is the quartet `qor_module qor_signals qor_pipeline qor_error` (`:13`), matching
  `docs/agent/repo_map.md:89` and `docs/agent/deps.dot:110`; `qor_error` has a named user
  since `commit:3faf404950`: `datasink.cpp:5` includes `src/qor/flyers/error/error.h` and
  `Push` reports the no-buffer case through `serious(...)` at `:72`.
- License is uniform at BSL-1.0: every C++ file in the folder carries the 2-line SPDX header
  at `:1-2` ("2008 - Present") - the 23-line MIT block the bootstrap `qor_datasink.cpp`
  carried closed at `commit:3faf404950`.
- Consumers are real and configured: the `QORTestPipelines` target links it
  (`test/pipeline/CMakeLists.txt:15`, configured at `test/CMakeLists.txt:121`);
  `testwriter.cpp:37` includes `reader.h` and uses a bare `DataSink` twice (`:81`, `:130`);
  `testttfreader.cpp:37` includes `reader.h`.
- The dependency leaks upward: `src/components/data/formats/ttf/reader.h:30` includes
  `datasink/reader.h`, yet `qor_ttf`'s own link line carries no datasink lib at all - the
  test target pays the difference by linking `qor_datasink qor_datasource qor_fileconnector`
  at `test/pipeline/CMakeLists.txt:15`.
- `docs/agent/purposes.md:90` compresses all four sinks into one row, "pipeline sinks".

## Failure modes

- Truncation reads as zero: `Reader::Read<T>()` (`reader.h:54-60`) discards `Extract`'s bool
  and returns `t{0}`; `operator>>` (`:70`) and `ReadStructure`'s `T result{}` (`:77`) do the
  same - on a dead stream a missing `int` is indistinguishable from a zero one, and the only
  witness (`datasink.cpp:43`) is never read.
- `Extract` is total, not counted: the loop (`:33-42`) copies every delivered chunk into the
  caller's `space` before the final `totalPumped == byteCount` check (`:43`), so a failed
  extract leaves partially-valid bytes with no count of what is valid.
- Callback verdict discarded: `m_callBack(unitsPumped, byteCount - totalPumped)` at `:36`
  throws away the delegate's `pipeline::FlowState` - since `commit:3faf404950` that return
  is the pipeline's verdict vocabulary (`Push` itself answers `Ok`/`EndOfStream`/`Stalled`/
  `Error` at `:59-73`), yet `Extract` reads none of it: a pump that reports failure yet
  delivered bytes is consumed, and one that fails silently at zero is identical to
  end-of-stream (`:42-43`).
- Unchecked `dynamic_cast`: the `Plug` ctor (`reader.h:27-30`) casts to `Source*` with no
  null test and `SetupPipeline` dereferences `source->SetBuffer(...)` (`:97`) - a Plug that
  resolves to anything but a Source crashes at construction, not at first read.
- The public header carries an unused cross-component include: `reader.h:13` includes
  `fileconnector/fileconnector.h` and the file never names `FileConnector` - every includer
  of `datasink/reader.h` inherits the connectors' include tree, which is the same coupling
  that forces `qor_ttf` consumers to link `qor_fileconnector`.

## See also

[[qor_module]] [[qor_signals]] [[qor_pipeline]] [[qor_error]] [[qor_ttf]]
[[qor_unicodetextfilter]]
