---
Type: WikiPage
PageType: module
Title: "qor_stdofstreamsink"
Target: qor_stdofstreamsink
Status: current
LastVerified: 2026-11-20
Claims: 18
Summary: "The one target only tests link: a configured, judge-green ofstream sink whose pump credits bytes only behind Stream().good() and flies a continuable flyer otherwise, a FlowState-speaking writer facade, and a link line one library longer than the graph shows."
Anchors:
  - { kind: in-tree, path: src/components/io/pipeline/sinks/stdofstreamsink, symbol: qor_stdofstreamsink, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/io/pipeline/sinks/stdofstreamsink/CMakeLists.txt, anchor: commit:5faf0360c83c3eac439eb07800339c21a0c1be63, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/io/pipeline/sinks/stdofstreamsink/stdofstreamsink.h, symbol: stdofstreamSink, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/io/pipeline/sinks/stdofstreamsink/stdofstreamwriter.h, symbol: stdofstreamWriter, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/io/pipeline/sinks/CMakeLists.txt, symbol: stdofstreamsink, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/io/pipeline/connectors/stdfstreamconnector/stdofstreamconnector.h, symbol: stdofstreamConnector, verified: 2026-11-20 }
Sources:
  - hook-5faf0360c8-qor_stdofstreamsink
Judges:
  - cmake --build cmakebuild --target qor_stdofstreamsink --parallel 8
---

# qor_stdofstreamsink

Configured at `sinks/CMakeLists.txt:1`, judge-green on 20 Nov 2026 (exit 0,
every dependency and this target current against the tree, import library
present, 1,035,776-byte dll stamped 07:27, 32 `*stdofstreamsink*`
artifacts) - and the group's only target with no production consumer: the
linking rows are `test/operational/CMakeLists.txt:33` and the win/linux
test rows at `test/CMakeLists.txt:94, 105`. `repo_map.md:108`,
`deps.dot:129` and `FEATURES.md:79` index it; `purposes.md:88` lumps it
with four other std/console pipeline parts.

- Two classes in one dll (`CMakeLists.txt:3`): `stdofstreamSink :
  pipeline::iosink<stdofstreamConnector>` (`stdofstreamsink.h:12`) in
  `qor::io::components` (`:10`), and `stdofstreamWriter :
  pipeline::Pipeline` (`stdofstreamwriter.h:16`) - the lowercase-class
  naming of the stdfstream pair continues here.
- The sink half is a seventeen-line pump (`stdofstreamsink.cpp:14-30`):
  `WriteBytes` gates on `m_Connector && m_Connector->IsConnected()`
  (`:17`), writes through `m_Connector->Stream().write(...)` (`:19`), and
  credits `result = bytesToWrite` only behind
  `m_Connector->Stream().good()` (`:20-22`).
- A bad stream speaks up: the else branch flies
  `continuable("Attempting to write to closed stream.")`
  (`stdofstreamsink.cpp:26`) and the pump returns 0 - the flyer header
  `src/qor/flyers/error/error.h` (`:7`) is what `qor_error` in the link
  line (`CMakeLists.txt:13`) buys.
- Zero from the pump is terminal: the framework maps `WriteBytes`
  returning 0 to `FlowState::Error`
  (`src/framework/data/pipeline/sink.cpp`), so a failed or unconnected
  write ends the pump instead of masquerading as a full one.
- The cast is a fossil: the `ofstream` write path casts through
  `std::ifstream::char_type*` (`stdofstreamsink.cpp:19`) - wrong stream
  class, harmless typedef, symptomatic of the copy.
- The real product is the writer facade: `stdofstreamWriter` owns a
  `pipeline::ByteBuffer m_buffer`, a `stdofstreamConnector m_connector`,
  a `stdofstreamSink m_sink` and a `pipeline::NullSource` as members
  (`stdofstreamwriter.h:36-39`) - a self-contained write-to-file pipeline
  with no external wiring needed.
- Its face is FlowState: both `Write` overloads (`stdofstreamwriter.h:28-
  29`) and the in-type `Read` refusal (`:33`, answered
  `pipeline::FlowState::Empty`) speak `pipeline::FlowState` - `Empty` is
  the retryable nothing-to-read state of
  `src/framework/data/pipeline/flow.h`, not a terminal refusal.
- Its header include is wrong in both directions: `stdofstreamwriter.h:11`
  includes the *ifstream* connector header it never uses, while its
  member at `:37` is `stdofstreamConnector`, declared only because
  `:12` pulls `stdofstreamsink.h`, which includes the ofstream connector
  at its `:8` - the header does not compile standalone against its own
  types.
- Setup is lazy and error-discarding: `Setup()` wires buffer, source and
  plug, then `m_connector.Connect()` inside `if(!m_connector.IsConnected())`
  with the `bool` result discarded (`stdofstreamwriter.cpp:61-64`) and
  `m_Setup = true` regardless (`:65`); the `size_t` `Write` calls
  `Setup()` on demand (`:70-73`) - a failed connect leaves a "ready"
  writer whose every write lands in the disconnected branch of the sink.
- The string overload pumps the sink directly:
  `m_sink.Write(unitsWrittenAtOnce, unitsToWrite)`
  (`stdofstreamwriter.cpp:90`) and stops when `pipeline::IsTerminal(flowResult)`
  (`:91-93`) - it never passes the lazy `Setup()` gate of the other
  overload.
- The file-name constructor instantiates a throwaway whole
  `io::FileSystem` (`new_ref<io::FileSystem>()` + `Setup()`,
  `stdofstreamwriter.cpp:14-15`) merely to call `CurrentPath()` for a
  stack-local `Index` (`:16`); `SetFile` then copies only the path string
  into the connector (`:29-32`) - no lifetime coupling, matching the
  leaf-connector's pattern.
- The string `Write` loop does its unit arithmetic correctly -
  `memcpy(space, ..., unitsToWrite * m_buffer.GetUnitSize())`
  (`stdofstreamwriter.cpp:88`) - the exact fix the socketconnector's
  `socketwriter.h:53` never made.
- Index vs link: the link line names six libraries (`CMakeLists.txt:13-
  14`: `qor_module qor_signals qor_pipeline qor_error qor_filesystem
  qor_stdfstreamconnector`) while `deps.dot:129` and `repo_map.md:108`
  show three - the three invisible edges are genuinely used
  (`filesystem.h` at `stdofstreamwriter.cpp:6`, the connector header at
  `stdofstreamsink.h:8`, the error flyer at `stdofstreamsink.cpp:7`), and
  `qor_signals`, in both link and graph, is used by no source in the
  folder - the third repetition of that dead edge in this group.
- The guard name here is the fossil's origin:
  `QOR_PP_H_COMPONENTS_PIPELINE_SINKS_STDOFSTREAM` opens and closes
  `stdofstreamsink.h:4,23` - and sits as the wrong `#endif` comment at
  socketconnector's `socketsink.h:26` (that folder's own guard,
  `stdofstreamconnector.h:4,34`, is correct `CONNECTIONS_STDOFSTREAM`).
- `FEATURES.md:79` rates it "Stable - std::ofstream Sink for Pipeline";
  the phantom sibling row at `FEATURES.md:76` (a
  `qor_stdifstreamconnector` that no `add_library` ever creates - the
  class is a TU inside `qor_stdfstreamconnector` at
  `stdfstreamconnector/CMakeLists.txt:3`) shows the stability column is
  not maintained against the build graph.
- Bootstrap and module name: 15-line bootstrap naming "Querysoft Open
  Runtime: std::ofstream Sink Module" (`qor_stdofstreamsink.cpp:12`);
  both public classes carry the export macro (`stdofstreamsink.h:12`,
  `stdofstreamwriter.h:16`) - no socketwriter-style export miss here.
- Folder: 6 files, 229 physical lines - TUs 148 (bootstrap 15,
  `stdofstreamsink.cpp` 32, `stdofstreamwriter.cpp` 101), headers 67
  (23+44), `CMakeLists.txt` 14; no `purpose.md` in the folder.
- Judge evidence: `cmake --build cmakebuild --target qor_stdofstreamsink
  --parallel 8` exit 0 on 20 Nov 2026, dependencies and target current -
  green certifies compilation only: every silent-failure path below
  compiles clean.

## Failure modes

- Truncate-before-check: the first `Write` triggers `Setup()` →
  `Connect()` → `open(m_filePath, out | binary)`
  (`stdofstreamwriter.cpp:63` → `stdofstreamconnector.cpp:24`), which
  creates-or-truncates the target file, and the `bool` it returns is
  discarded (`stdofstreamwriter.cpp:63`) - a typo'd or unwritable path
  still costs an existing file's contents; the failure only surfaces
  later, as `FlowState::Error` from the sink.
- The writer header is a include-graph landmine: `stdofstreamwriter.h`
  alone (without `stdofstreamsink.h` arriving first) fails to compile -
  its own member type comes from a header it never includes
  (`:11` names the wrong one) - so any new consumer that trusts the
  header's own includes gets a wall of undeclared-identifier errors.
- Default-constructed plus string `Write` never sets up:
  `Write(const std::string&)` calls `m_sink.Write` directly
  (`stdofstreamwriter.cpp:90`), bypassing the lazy `Setup()` the `size_t`
  overload performs at `:70-73` - an un-setup writer hands the unwired
  sink (no buffer, no plug) to `Sink::Push`, which answers the missing
  buffer with `FlowState::Error`
  (`src/framework/data/pipeline/sink.cpp`).

## See also

[[qor_stdfstreamconnector]] [[qor_socketconnector]] [[qor_fileconnector]]
[[qor_pipeline]] [[qor_filesystem]] [[qor_module]] [[qor_signals]]
[[qor_sync]] [[qor_stdifstreamsource]] [[qor_stdoutsink]]
[[qor_stdinsource]]
