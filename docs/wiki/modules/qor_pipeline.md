---
Type: WikiPage
PageType: module
Title: "qor_pipeline"
Target: qor_pipeline
Status: current
LastVerified: 2026-12-16
Claims: 17
Summary: "Sink/Source data pipeline whose Pipeline is itself a Filter; widest gate-token surface in the tree, InlineFilter keep-alive and streaming hooks, virtual unread counts, and an Element copy path that reads an uninitialised pointer."
Anchors:
  - { kind: in-tree, path: src/framework/data/pipeline, symbol: qor_pipeline, verified: 2026-11-16 }
  - { kind: in-tree, path: src/framework/data/pipeline/CMakeLists.txt, symbol: qor_pipeline, verified: 2026-12-04 }
  - { kind: in-tree, path: src/framework/data/pipeline/pipeline.h, symbol: Pipeline, verified: 2026-11-16 }
  - { kind: in-tree, path: src/framework/data/pipeline/element.h, symbol: Element, verified: 2026-11-16 }
  - { kind: in-tree, path: src/framework/data/pipeline/element.cpp, symbol: GetFlowMode, verified: 2026-11-16 }
  - { kind: in-tree, path: src/framework/data/pipeline/purpose.md, symbol: Sink, verified: 2026-11-16 }
  - { kind: in-tree, path: src/components/data/pipeline/sources/stringsource/stringsource.h, symbol: StringSource, verified: 2026-11-19 }
  - { kind: in-tree, path: src/components/data/pipeline/sources/stringsource/CMakeLists.txt, anchor: commit:fd3b46ba9f00f35aa83c49fb72df0e2aebb8e0ba, verified: 2026-11-19 }
  - { kind: in-tree, path: src/framework/data/pipeline/CMakeLists.txt, anchor: commit:b9c723de0c84f94ef28cc909c228bb95cb25dc8f, verified: 2026-11-19 }
  - { kind: in-tree, path: src/framework/data/pipeline/CMakeLists.txt, anchor: commit:5fbd42562cc003676f2a6dba0b591c1c64d9677c, verified: 2026-11-20 }
  - { kind: in-tree, path: src/framework/data/pipeline/CMakeLists.txt, anchor: commit:07a6485b94d9070fe1ead8316df67cc226907b8c, verified: 2026-11-20 }
  - { kind: in-tree, path: src/framework/data/pipeline/CMakeLists.txt, anchor: commit:fe85cade0b459f9e3f02e3b69d7f1bb308f8b921, verified: 2026-11-21 }
  - { kind: in-tree, path: src/framework/data/pipeline/CMakeLists.txt, anchor: commit:e16928a6d2586112946ce95ddd38f31642719691, verified: 2026-11-22 }
  - { kind: in-tree, path: src/framework/data/pipeline/buffer.cpp, symbol: Buffer::GetItems, verified: 2026-12-06 }
  - { kind: in-tree, path: src/framework/data/pipeline/buffer.h, symbol: UnreadCount, verified: 2026-12-06 }
  - { kind: in-tree, path: src/framework/data/pipeline/buffercontext.h, symbol: ConsumeItems, verified: 2026-11-21 }
  - { kind: in-tree, path: src/framework/data/pipeline/pipeline.cpp, symbol: Pipeline::PumpAll, verified: 2026-11-21 }
  - { kind: in-tree, path: src/framework/data/pipeline/flow.h, symbol: FlowState, verified: 2026-11-19 }
  - { kind: in-tree, path: src/framework/data/pipeline/filter.h, symbol: Filter, verified: 2026-11-19 }
  - { kind: in-tree, path: src/framework/data/pipeline/inlinefilter.h, symbol: KeepAlive, verified: 2026-11-28 }
  - { kind: in-tree, path: src/framework/data/pipeline/CMakeLists.txt, anchor: commit:65e93f974915d54547becd3c9eb539a71f9a9b64, verified: 2026-11-28 }
  - { kind: in-tree, path: src/framework/data/pipeline/CMakeLists.txt, anchor: commit:eb1d9fe833ddd44ca1362cfe5b17254077903f2f, verified: 2026-11-30 }
  - { kind: in-tree, path: src/framework/data/pipeline/inlinefilter.h, symbol: InlineFilter::HasPendingOutput, verified: 2026-11-30 }
  - { kind: in-tree, path: src/framework/data/pipeline/CMakeLists.txt, anchor: commit:681ed64aa397aad7a460c8a046079d66fc3bbb47, verified: 2026-12-03 }
  - { kind: in-tree, path: src/framework/data/pipeline/CMakeLists.txt, anchor: commit:4117dbb6a079de523e0d7bff3b1d91830a4132bc, verified: 2026-12-04 }
  - { kind: in-tree, path: src/framework/data/pipeline/copyfilter.h, symbol: Process, verified: 2026-12-06 }
  - { kind: in-tree, path: src/framework/data/pipeline/inlineprocessor.h, symbol: UnreadCount, verified: 2026-12-06 }
  - { kind: in-tree, path: src/framework/data/pipeline/CMakeLists.txt, anchor: commit:a7015a9bc928197483365540af72ac5acf6ef728, verified: 2026-12-14 }
Sources:
  - hook-b9c723de0c-qor_pipeline
  - hook-5fbd42562c-qor_pipeline
  - hook-07a6485b94-qor_pipeline
  - hook-fe85cade0b-qor_pipeline
  - hook-e16928a6d2-qor_pipeline
  - hook-65e93f9749-qor_pipeline
  - hook-eb1d9fe833-qor_pipeline
  - hook-681ed64aa3-qor_pipeline
  - hook-4117dbb6a0-qor_pipeline
  - hook-a7015a9bc9-qor_pipeline
Judges:
  - cmake --build cmakebuild --target qor_pipeline --parallel 8
---

# qor_pipeline

"Data pipeline framework (Sink/Source). Chain source->sink." (`docs/agent/purposes.md`). Built SHARED
from eleven translation units - `qor_pipeline.cpp buffer.cpp element.cpp source.cpp iosource.cpp
sink.cpp filter.cpp pipeline.cpp plug.cpp iosink.cpp copyfilter.cpp` - at version 0.5.0
(`src/framework/data/pipeline/CMakeLists.txt`).

- 74 of the 297 `CMakeLists.txt` under `src`, `test` and `examples` name it, behind only
  [[qor_module]] (237) and [[qor_host]] (187). Its link line is
  `qor_module qor_thread qor_signals qor_sync qor_interception qor_error qor_log`, which
  `docs/agent/repo_map.md` copies token for token and places at layer 8 of the build order.
- `QOR_PIPELINE` has 166 hits in 10 files in `src` - the widest gate-token surface measured in
  this slice, against 43 for [[qor_workflow]], 1 for [[qor_role]] and 1 for [[qor_optionparser]].
  The concentration is in the members: `pipeline.h` 33, `source.h` 31, `sink.h` 29, `filter.h`
  24, `plug.h` 24, then `iosink.h` and `iosource.h` at 10 each, `element.h` 3, `buffer.h` 1 and
  `copyfilter.h` 1.
- A `Pipeline` is a `Filter`: `class qor_pp_module_interface_gcc(QOR_PIPELINE) Pipeline : public Filter`
  (`src/framework/data/pipeline/pipeline.h`), which is what lets `InsertFilter(Filter*, FilterPos)`
  splice a filter in at `BeforeSink` or `AfterSource` and let a pipeline be inserted into a pipeline.
  It is also the only class in the folder that stores a flow mode (`FlowMode m_flowmode;`).
- Below the pipeline the flow mode is inherited, never stored. `Element::GetFlowMode()` returns
  `m_parent->GetFlowMode()` with a parent and `Pull` without one, and `Element::SetFlowMode(flowmode)`
  forwards to the parent and does nothing at all when `m_parent` is null
  (`src/framework/data/pipeline/element.cpp`) - so an `Element` adopts its pipeline's direction and
  refuses to be pointed the other way until it is attached.
- The five predicates `IsBuffered/IsSource/IsSink/IsPlug/HasSource` are virtual with bodies, not pure
  (`src/framework/data/pipeline/element.h`); `HasSink()` returns `false` unconditionally and
  `GetSource()` returns `nullptr` (`src/framework/data/pipeline/element.cpp`). Only
  `SetSource(Element*)` and `SetSink(Element*)` are `= 0`, so a derived element that never says which
  end it is reports "no source, no sink" instead of failing to compile.
- Pumping reports its state as a `FlowState`: `enum class FlowState { Ok, Empty, Stalled,
  EndOfStream, Error }` (`src/framework/data/pipeline/flow.h#FlowState`), returned by every `Filter`
  data-path call - `Read`, `Write`, `Pull`, `Push` (`src/framework/data/pipeline/filter.h#Filter`) -
  and by `Pump`, `PumpSome`, `ReadFilter`, `WriteFilter` and `Pipeline::PumpAll`/`PumpOne`
  (`src/framework/data/pipeline/pipeline.h#PumpAll`). The contract `flow.h` states: only `Ok` means
  units moved on the call; `Empty` and `Stalled` are live and retryable; `EndOfStream` and `Error`
  are terminal and only `Error` is a failure; `ShouldContinue` holds on exactly `Ok`. `Pipeline`
  itself is copy-deleted (`Pipeline( const Pipeline& src ) = delete`,
  `src/framework/data/pipeline/pipeline.h`) while the `Element` below it is not - see Failure modes.
- `InlineFilter` (a `Buffer` pair that behaves as one buffer, `src/framework/data/pipeline/inlinefilter.h`)
   treats all three buffers as one state: the `Reset(size_t)` override calls `Buffer::Reset` and
   then `m_sourceBuffer.Reset` and `m_sinkBuffer.Reset` (`inlinefilter.h:98-103`, added at
   `commit:07a6485b94`), and the `SetEOS` override below it sets the flag on the base and both
   members (`:105-110`).
- `InlineFilter` carries the connection policy hook: `KeepAlive()` (`inlinefilter.h:112-118`)
   defaults to true for protocols with no connection semantics, and a protocol filter overrides it
   when the last handled request decides whether the socket stays open.
- `InlineFilter` carries the streaming hook: `HasPendingOutput()` (`inlinefilter.h:120-126`)
   defaults to false, and `ProducePendingOutput()` (`:128-135`) produces nothing; a filter that
   streams a response larger than its buffer overrides both so the session can drain the next
   chunk without reading again from the source.
- The buffer can be read without draining it. `Buffer::UnreadCount` (`buffer.h:42`, body
  `buffer.cpp:147-150`) and `Buffer::GetItems` (`buffer.h:47`, body `buffer.cpp:152-162`) clamp the
  requested count by the unread total and open the read reservation through `ReadRequest`;
  `BufferContext::GetItems` (`buffercontext.h:39-49`) hands back the contiguous run - the comment
  at `:35-38` warns the run is cut short at the ring wrap - `UnreadCount` (`:51-54`) forwards to
  the buffer, and `ConsumeItems` (`:59-65`) takes ownership of part of the most recent
  reservation through `ReadAcknowledge` and advances `m_position`, releasing back anything
  reserved but not consumed.
- `Buffer::UnreadCount` is virtual (`buffer.h:42`), and `InlineProcessor::UnreadCount` overrides it
  to report the sink buffer (`inlineprocessor.h:59-62`), so a composed inline processor answers the
  unread count of the side the reader sees rather than the base buffer.
- `CopyFilter::Process` takes the destination unit size (`copyfilter.h:18`), and `Copy` passes
  `sinkBuffer->GetUnitSize()` when it calls it (`copyfilter.cpp:31`); the copy length is therefore
  `sourceUnits * destUnitSize` (`copyfilter.cpp:46-49`).
- `Pipeline::PumpAll` pumps silently: the loop (`pipeline.cpp:216-237`) calls
  `Filter::Pump` while `ShouldContinue` holds and totals the per-pass units into `unitsPumped`
  (`:233`); the stderr trace `commit:fe85cade0b` had added with its `<cstdio>` include is gone
  since `commit:e16928a6d2`, so a pass leaves no mark outside the release-elided
  `log::debug("Buffer full. Pipeline stalled.")` (`:227`) and the returned `FlowState`.
- `purpose.md` is the largest in the slice by an order of magnitude - 60 lines, 392 words, with ASCII
  diagrams walking the semi-circular buffer's read and write heads through a 4K buffer in five steps.
  `docs/agent/purposes.md` compresses all of it to one line ending "semicircular.", a word the source
  writes as two ("Buffers a semi circular").

## Failure modes

- The copy constructor reads `m_buffer` before it holds anything. `Element::Element() : m_parent(nullptr),
  m_buffer(nullptr) { }` initialises both, but the copy constructor has no member-initialiser list and
  no delegating call - `Element::Element( const Element& src ) { *this = src; }`
  (`src/framework/data/pipeline/element.cpp`) - and the `operator=` it forwards to tests the
  not-yet-initialised member: `if(m_buffer) { *m_buffer = *src.m_buffer; }`. `m_buffer` is a raw
  `Buffer*` with no default member initialiser (`src/framework/data/pipeline/element.h`), so every
  `Element` copy branches on an indeterminate pointer, and taking the branch writes through one. The
  same lines carry the author's own note, "NOTE: It's far from obvious that this behaviour will be
  correct in all cases" (`src/framework/data/pipeline/element.cpp`), and the operator copies `m_parent`
  raw, so a copied element claims its original's owner.
- `Protocol` lives in this target's include path but belongs to another library. Of its five
  virtuals, three return `qor::io::network::sockets::eAddressFamily / eType / eProtocol` and two
  are `qor::ref_of<qor::pipeline::InlineFilter<byte>>` request/response filter factories
  (`src/framework/data/pipeline/protocol.h`), reached through
  `#include "src/framework/io/network/socketdefs.h"` - a header owned by `qor_sockets`
  (`src/framework/io/network/CMakeLists.txt`), which this link line does not name and
  `docs/agent/repo_map.md` places at layer 7. `protocol.h` is in no source list, `Protocol` carries no
  gate token, and seven files across `src/components` include it
  (`src/components/io/network/server/netserver.h`, `src/components/protocols/http/protocol.h`, five
  more), so the class is compiled only inside its consumers.
- No use of `QOR_PIPELINE` survives outside the folder: all 10 files carrying the token in
  `src` sit under `src/framework/data/pipeline`. The class and the four members of
  `src/components/data/pipeline/sources/stringsource/stringsource.h` (`:12`, `:17-19,23`) all
  name `QOR_STRINGSOURCE`, the only token that target's `CMakeLists.txt` stamps, so no class in
  the tree takes its export direction from two targets' tokens - the state of the tree since
  `commit:fd3b46ba9f00f35aa83c49fb72df0e2aebb8e0ba`.

## See also

[[qor_workflow]] [[qor_interception]] [[qor_error]] [[qor_log]] [[qor_module]]
