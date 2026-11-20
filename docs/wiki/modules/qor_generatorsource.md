---
Type: WikiPage
PageType: module
Title: "qor_generatorsource"
Target: qor_generatorsource
Status: current
LastVerified: 2026-11-20
Claims: 15
Summary: "The pipeline source that drives a qor_generator state machine into the pipeline's write buffer: a header-only template on a three-member cpp base whose Pull truncates byte counts to whole units and, since the commit:50d2e90f15 FlowState update, reports Ok/Stalled/EndOfStream/Error - and still reads a zero-byte pull as end-of-data."
Anchors:
  - { kind: in-tree, path: src/components/data/pipeline/sources/generatorsource, symbol: qor_generatorsource, verified: 2026-11-18 }
  - { kind: in-tree, path: src/components/data/pipeline/sources/generatorsource/CMakeLists.txt, symbol: qor_generatorsource, verified: 2026-11-18 }
  - { kind: in-tree, path: src/components/data/pipeline/sources/generatorsource/CMakeLists.txt, anchor: commit:50d2e90f15a77ffd1c825d0889ab523e47b35db9, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/data/pipeline/sources/generatorsource/generatorsource.h, symbol: BaseGeneratorSource, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/data/pipeline/sources/generatorsource/generatorsource.h, symbol: GeneratorSource, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/data/pipeline/sources/generatorsource/generatorsource.cpp, symbol: BaseGeneratorSource::Pull, verified: 2026-11-20 }
  - { kind: in-tree, path: test/components/formats/json/CMakeLists.txt, symbol: qor_generatorsource, verified: 2026-11-18 }
Sources:
  - hook-50d2e90f15-qor_generatorsource
Judges:
  - cmake --build cmakebuild --target qor_generatorsource --parallel 8
---

# qor_generatorsource

Configured at `src/components/data/pipeline/sources/CMakeLists.txt:3` (family order
`stringsource` :1, `randomsource` :2, `generatorsource` :3, `aggregatesource` :4,
`datasource` :5); the folder is 4 files, 167 lines: 13-line `CMakeLists.txt`, 92-line
`generatorsource.h`, 48-line `generatorsource.cpp`, 14-line bootstrap. `FEATURES.md:105`
carries it as "Experimental" - as Experimental as its dependency `qor_generator` at
`:104` - and `docs/agent/purposes.md:91` lumps all five pipeline sources onto one line.

- Its job is the source that runs a `qor_generator` state machine into the pipeline's
  write buffer; the header names its own mirror, "Mirrors ParserSink(const
  pipeline::Buffer&)" (`generatorsource.h:47`), directly above the pipeline-driven
  constructor (`:53`).
- Shape: `BaseGeneratorSource : public pipeline::Source` (`:16`) in
  `qor::pipeline::components` (`:14`) - the sink-family namespace, not datasource's
  `qor::pipeline` anomaly; marking is the MSVC form `qor_pp_module_interface(QOR_GENERATORSOURCE)`
   (`:16`) paired with the compile definition `QOR_GENERATORSOURCE` (`CMakeLists.txt:8`),
   with no individually marked members (datasource carries eight).
- The dll is a base-class holder: `add_library` (`CMakeLists.txt:3`) compiles only the
  bootstrap and the three `BaseGeneratorSource` members; `GeneratorSource<TObjectState>`
  (`:38`) is header-only throughout, and the only in-tree instantiation is
  `test/components/formats/json/jsonwriter.h:52` (`GeneratorSource<JSONPartStateT>
  source(m_buffer, model);`).
- The dependency is embedded by value: `m_generator` is a whole
  `qor::components::generator::Generator` member (`:34`) beside the `ref_of<Context>`
  (`:33`) - that is why `qor_generator` is on the link line.
- Link line, index and graph agree: the quartet `qor_module qor_signals qor_pipeline
  qor_generator` (`CMakeLists.txt:13`) is `docs/agent/repo_map.md:95` is
  `docs/agent/deps.dot:116`. The inversions: the folder's one flyer user includes
  `src/qor/flyers/error/error.h` (`generatorsource.cpp:8`) and fires `continuable`
  (`:25`) without linking `qor_error`, and `qor_signals` is on the line named by no
  source in the folder - the orphan-edge anomaly datasource carries, run backwards.
- The commented pure-virtual is gone since `commit:50d2e90f15`: `BaseGeneratorSource`
  declares no `ReadBytes` at all, so the bare call in `Pull` (`generatorsource.cpp:30`)
  binds the framework virtual `pipeline::Source::ReadBytes`
  (`src/framework/data/pipeline/source.h:51`), whose empty base fatals
  (`src/framework/data/pipeline/source.cpp:198-202`); the template's override
  (`generatorsource.h:80`) is found through the vtable alone.
- Context discipline: `ReadBytes` returns 0 when the context is null or the generator is
  complete (`:82-84`); null because the default ctor (`:42`) never makes one - only the
  pipeline-driven ctor (`:53-59`) sets the buffer, `new_ref`s the `Context` and installs
  the initial state, its variadic `TArgs` handing model data to the state (the shape
  recorded at `src/components/data/formats/json/generator/status.md:72`).
- `Pull` (`generatorsource.cpp:16-46`) answers with a `pipeline::FlowState` since
  `commit:50d2e90f15`: `flowResult` opens `Error` (`:19`) and a null buffer returns it
  (`:45`); null space raises the flyer (`:25`) and yields `Stalled` (`:26`);
  `charsRead > 0` units conversion (`:33`), `WriteAcknowledge` (`:34`),
  `OnReadSuccess` (`:35`), `Ok` (`:36`); `charsRead == 0` `OnEndOfData()` (`:40`) and
  `EndOfStream` (`:41`).
- Consumers are the json test trees: `QORTestJSON` links it on both branches
  (`test/components/formats/json/CMakeLists.txt:17`, `:24`), `QORTestJSONGenerator`
  through its library set (`test/components/formats/json/generator/CMakeLists.txt:18`),
  and `jsonwriter.h:24` includes the header - the `QORTestPipelines` tree that consumes
  the datasource page does not link this target.
- The license split closed at `commit:50d2e90f15`: all three sources now carry the
  BSL-1.0 SPDX "2008 - Present" (`generatorsource.h:1-2`, `generatorsource.cpp:1-2`,
  `qor_generatorsource.cpp:1-2`) - the full MIT blocks both `.cpp` files carried are
  gone; the bootstrap's `ThisModule` names "Querysoft Open Runtime: Generator Source
  Module" (`qor_generatorsource.cpp:12`).
- The judge compiled both named `.cpp` fresh and linked a 1,028,608-byte dll
  (run 20 Nov 2026 - unchanged in byte size across the FlowState update, and still an
  order of magnitude over the sibling datasource dll's 86,016 B); the dll stamped
  20 Nov 07:58:53 is newer than every folder file (newest source `generatorsource.cpp`
  at 07:58:31) - fresh over the FlowState edits.

## Failure modes

- Units truncate on the way up: `unitsRead = (charsRead * sizeof(char)) /
  buffer->GetUnitSize()` (`:33`) is integer division - an odd-byte generation into a
  wide-unit buffer lands `unitsRead = 0`, so `WriteAcknowledge(0)` publishes nothing
  (`:34`), `OnReadSuccess(0)` fires (`:35`) and `Pull` reports `Ok` (`:36`):
  generated bytes are silently lost and the pump re-enters.
- A transient zero reads as end-of-data: any pull with `charsRead == 0` calls
  `OnEndOfData()` (`:39-41`) - but the header promises "Generation that runs out of
  space mid state leaves the state stack intact, so the next pull resumes the suspended
  state at its saved position" (`generatorsource.h:78-79`), and the `.cpp` branch ends
  the pipeline before any such next pull; the two contracts sit 40 lines apart and the
  `.cpp` one is the one that runs.
- The stall flyer is continuable and then dropped: `continuable("Pipeline stall. No
  space in source buffer.")` (`:25`) is followed by `flowResult = Stalled` (`:26`) with
  no `OnEndOfData` and no `OnReadSuccess` - since `commit:50d2e90f15` the pump can at
  least tell a stall from the null-buffer `Error` (`:19`, `:45`), but the flyer's
  message names the buffer and nothing in the flow state records that it was the
  culprit.
- The acknowledge count trusts a sibling library: `Generate` reports
  `m_context->GetPosition()` (`generatorsource.h:71`) - a Context position, not a
  per-call byte delta - and the Context is made once per pipeline-driven construction
  (`:56`) with `SetSpace` only re-windowing it (`:69`); `Pull` acknowledges that number
  as this call's bytes (`generatorsource.cpp:30-35`), so the ack arithmetic is a
  `qor_generator` contract this page cannot verify - its leaf is five steps down in
  this group.

## See also

[[qor_parsersink]] [[qor_datasource]] [[qor_aggregatesource]] [[qor_jsondata]]
[[qor_pipeline]] [[qor_generator]] [[qor_module]] [[qor_signals]]

Not yet paged: the `QORTestJSON` / `QORTestJSONGenerator` targets, and the
`pipeline::Source` interface (`src/framework/data/pipeline`, in scope of
`qor_pipeline`).
