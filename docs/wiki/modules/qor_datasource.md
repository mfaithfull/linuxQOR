---
Type: WikiPage
PageType: module
Title: "qor_datasource"
Target: qor_datasource
Status: current
LastVerified: 2026-11-20
Claims: 18
Summary: "The write end of the datasink pair: a Stable source that inserts structs through a header-only Push-mode Writer whose Write discards Insert's bool - and whose Pull, since the commit:9b87d111c7 FlowState update, answers Ok/Stalled/EndOfStream/Error, with a zero clamp that latches to EndOfStream once the flag is set."
Anchors:
  - { kind: in-tree, path: src/components/data/pipeline/sources/datasource, symbol: qor_datasource, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/data/pipeline/sources/datasource/CMakeLists.txt, symbol: qor_datasource, verified: 2026-11-18 }
  - { kind: in-tree, path: src/components/data/pipeline/sources/datasource/CMakeLists.txt, anchor: commit:9b87d111c7eaf87d64b080a774262046d91fdd22, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/data/pipeline/sources/datasource/CMakeLists.txt, anchor: commit:07a6485b94d9070fe1ead8316df67cc226907b8c, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/data/pipeline/sources/datasource/datasource.h, symbol: DataSource, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/data/pipeline/sources/datasource/datasource.cpp, symbol: DataSource::Insert, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/data/pipeline/sources/datasource/datasource.cpp, symbol: DataSource::Pull, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/data/pipeline/sources/datasource/datasource.cpp, symbol: DataSource::SetEOS, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/data/pipeline/sources/datasource/writer.h, symbol: Writer, verified: 2026-11-20 }
  - { kind: in-tree, path: test/pipeline/CMakeLists.txt, symbol: qor_datasource, verified: 2026-11-18 }
Sources:
  - hook-9b87d111c7-qor_datasource
  - hook-07a6485b94-qor_datasource
Judges:
  - cmake --build cmakebuild --target qor_datasource --parallel 8
---

# qor_datasource

Configured at `src/components/data/pipeline/sources/CMakeLists.txt:5`; the folder is 5 files,
261 lines: 13-line `CMakeLists.txt`, 49-line `datasource.h`, 99-line `datasource.cpp`,
15-line bootstrap, 85-line `writer.h`. `FEATURES.md:53` carries it as "Stable - Binary and
structured data source for Pipeline", the direct twin of datasink's row at `:52`; the pair is
the same product read from each end.

- The mirror of datasink: `DataSource : public pipeline::Source` (`datasource.h:18`),
  `m_outputByteOrder{arch::Endian::network}` (`:43`) matching datasink's `:43` default, and
  the `Insert<T>` constraint `std::is_standard_layout_v<T> && std::is_trivially_copyable_v<T>`
  (`:31`) matching `reader.h`'s `operator>>`. The mirror's flow vocabulary matches: this
  one's `Pull` and `m_callBack` (`:41`, `:44`) are `pipeline::FlowState` since
  `commit:9b87d111c7`, and datasink's `Push` (`datasink.h:39`) and callback (`:44`) since
  `commit:3faf404950`.
- Marking is the linereader family, not the sink family: the class carries the gcc form
  `qor_pp_module_interface_gcc(QOR_DATASOURCE)` (`datasource.h:18`) plus eight individually
  marked members (`:23-29`, `:41`).
- Namespace split: the class lives in `qor::pipeline` (`datasource.h:16`) while all four
  sibling sinks sit in `qor::pipeline::components` (`stringsink.h:10`) - the mirror pair is
  not symmetric even in its namespace.
- `writer.h` (85 lines) is a header-only `Writer` (`:21`) owning `DataSource`, `ByteBuffer`
  and `Pipeline` (`:62-64`); it sets `Element::Push` (`:77`) where datasink's `Reader` sets
   Pull, and binds the source callback as a
   `Delegate<pipeline::FlowState(size_t&,size_t)>::Create<Filter, &Filter::Pump>(m_pipeline)`
   of the base `Filter::Pump` member against the `Pipeline` ref (`:78`), since
   `commit:07a6485b94`.
- `Insert` (`datasource.cpp:22-43`) is the product: loop `WriteRequest(byteCount -
  totalWritten)` (`:31-32`), place via `InsertBufferValue` and `WriteAcknowledge(realWrite)`
  (`:36-37`), pump `m_callBack` between chunks while `!pipeline::IsTerminal(...)` (`:41`),
  verdict `totalWritten == byteCount` (`:42`).
- Byte order is swapped chunk-safely: `space[realWrite - (index + 1)] = data[index +
  (size - totalWritten)]` (`:80`) lands each arriving chunk at its final offset - the same
  trick datasink's `ExtractBufferValue` (`datasink.cpp:102-123`) runs on the read side; the
  host-order path memcpy's at `space + (totalWritten - realWrite)` (`:86`).
- `Pull` (`datasource.cpp:45-71`) answers with a `pipeline::FlowState`: a null buffer leaves
  `Error` (`:48`, `:70`); otherwise `unitsRead = std::min(unitsToRead, buffer->
  ReadCapacity())` (`:52`) yields `Ok` (`:67`), and the zero clamp splits on
  `buffer->GetEOS()` (`:55`) - `Stalled` (`:57`) without the flag, `OnEndOfData()` plus
  `EndOfStream` (`:61-62`) with it.
- `SetEOS` (`datasource.cpp:90-97`) flags the buffer end-of-stream when a buffer exists -
  and `Writer` never calls it, so in this folder the flag arrives only through the base
  `Source::OnEndOfData`, which sets it itself.
- Link line is the quartet `qor_module qor_signals qor_pipeline qor_error`
  (`CMakeLists.txt:13`), matching `docs/agent/repo_map.md:95` - and `qor_error` is named by
  no source in the folder: the orphan edge datasink closed at `commit:3faf404950` is still
  open here.
- The license split closed at `commit:9b87d111c7`: every named file and the bootstrap now
  carries the BSL-1.0 SPDX ("2008 - Present", `:1-2`) - the 23-line MIT block
  `datasource.cpp` carried is gone - and the 15-line bootstrap is the short SPDX-era
  `ThisModule()` shape that unicodetextfilter uses, naming "Querysoft Open Runtime: Data
  Source Module".
- Consumers are the pipeline test tree: `QORTestPipelines` links it
  (`test/pipeline/CMakeLists.txt:15`, configured at `test/CMakeLists.txt:121`);
  `testwriter.cpp:38` and `testttfreader.cpp:38` include `writer.h`, and `testwriter.cpp`
  instantiates bare `DataSource` objects twice (`:59`, `:107`).
- The judge compiles both named `.cpp` (`CMakeLists.txt:3`) into an 86,528-byte dll with 0
  warnings (run 20 Nov 2026 - the dll post-dates every FlowState-era source, newest
  `writer.h` 14:38:50, dll 18:06:06).

## Failure modes

- The wrapper discards the verdict: `Write` (`writer.h:50`) and `operator<<` (`:56`) drop
  the `bool` from `Insert`, whose only witness is the verdict at `datasource.cpp:42` - a
  failed insert is invisible at the Writer end, the same shape as datasink's `Reader::Read`
  throwing away `Extract`'s bool.
- The grant is counted before it succeeds: `totalWritten += realWrite` (`datasource.cpp:33`)
  runs before the `if(space)` test (`:34`), so a null final `WriteRequest` skips the write
  and acknowledge yet still reports `totalWritten == byteCount` as success (`:42`) - the
  caller gets `true` for bytes that were never acknowledged.
- Unchecked buffer: `Insert` takes `GetBuffer()` (`:24`) and dereferences it at `:32` with
  no null test - a bare `DataSource` with no `Writer` behind it (legal at
  `testwriter.cpp:59`) crashes on first insert, while its own `Pull` does check (`:49`).
- `Ok` promises bytes it never copies: `unitsRead` is the capacity clamp (`:52`) and that
  branch returns without moving a byte - data only appears from a prior `Insert` or the
  Push callback.
- A momentary full buffer latches the stream: `OnEndOfData()` fires whenever the zero clamp
  finds the EOS flag (`:55`, `:61`), the base `Source::OnEndOfData()` sets that flag itself,
  and `SetEOS(true)` (`:95`) is the only other writer in the folder - nothing clears it, so
  one latch flips every later zero clamp from `Stalled` to `EndOfStream`, and `IsTerminal`
  treats `EndOfStream` as terminal for the `Insert` loop (`:41`).
- The callback's progress out-param is dead: `unitsPumped = 0` (`:40`) is handed to
  `m_callBack(unitsPumped, realWrite)` (`:41`) and never read afterwards - the Pump report
  is discarded at the source end, mirroring datasink.cpp:36; since `commit:9b87d111c7` the
  FlowState return is consulted, the pumped count is not.
- Unchecked Plug cast: `dynamic_cast<Sink*>` (`writer.h:27`) with no null test before
  `sink->SetBuffer(...)` (`:71`) - a Plug that resolves to anything but a Sink crashes at
  Writer construction, the twin of the defect datasink's `Reader` carries.

## See also

[[qor_datasink]] [[qor_module]] [[qor_signals]] [[qor_pipeline]] [[qor_error]]
[[qor_aggregatesource]]

Not yet paged: `qor_fileconnector` (`ComponentsPagesGroup4` - `writer.h:13` carries its
dead include exactly as datasink's `reader.h:13` does), the `QORTestPipelines` target, and
the `Pipeline`/`ByteBuffer` types wiring both ends (`src/framework/data/pipeline`, in scope
of `qor_pipeline`).
