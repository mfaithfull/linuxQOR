---
Type: WikiPage
PageType: module
Title: "qor_stdoutsink"
Target: qor_stdoutsink
Status: current
LastVerified: 2026-11-20
Claims: 18
Summary: "The most-consumed pipeline sink in the tree (seven examples, three test rows, a real test file): a configured, judge-green stdout sink now speaking pipeline::FlowState - the wide-unit under-acknowledgement is gone at the 6c537d00cc pin and the short-write branch fires the error flyer, but a null buffer is a silent Error and a partial write is acknowledged before it fails."
Sources:
  - hook-6c537d00cc-qor_stdoutsink
Anchors:
  - { kind: in-tree, path: src/components/io/pipeline/sinks/stdoutsink, symbol: qor_stdoutsink, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/io/pipeline/sinks/stdoutsink/CMakeLists.txt, symbol: qor_stdoutsink, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/io/pipeline/sinks/stdoutsink/CMakeLists.txt, anchor: commit:6c537d00ccfd3541b0866bea5f624b9916ac79be, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/io/pipeline/sinks/stdoutsink/stdoutsink.h, symbol: StdOutSink, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/io/pipeline/sinks/stdoutsink/stdoutsink.cpp, symbol: StdOutSink::Push, verified: 2026-11-20 }
  - { kind: in-tree, path: src/components/io/pipeline/sinks/CMakeLists.txt, symbol: stdoutsink, verified: 2026-11-20 }
  - { kind: in-tree, path: test/CMakeLists.txt, symbol: qor_stdoutsink, verified: 2026-11-20 }
Judges:
  - cmake --build cmakebuild --target qor_stdoutsink --parallel 8
---

# qor_stdoutsink

Configured at `sinks/CMakeLists.txt:2`, judge-green on 20 Nov 2026 (exit
0, `stdoutsink.obj` rebuilt against the FlowState source and the dll
re-linked against it). Where its ofstream
sibling is the group's only test-link target, this is the family's
workhorse: its own test file at `test/CMakeLists.txt:64`, linked at
`test/CMakeLists.txt:91,102`, `test/operational/CMakeLists.txt:22,31` and
`test/ui/terminal/CMakeLists.txt:21`, and nine link lines across seven
example CMakeLists (`intermediate/client:13`, `experimental/resourced:23`,
`eventer:22`, `readlinebyline:17,24`, `curlike:15`, `echoclient:17,25`,
`hydra:19`). `repo_map.md:109`, `deps.dot:130` and `FEATURES.md:80` index
it; `purposes.md:88` lumps it with four other std/console pipeline parts.

- One class: `StdOutSink : public pipeline::Sink` (`stdoutsink.h:11`) in
  `qor::io::components` (`:9`) - this folder keeps the PascalCase
  `StdOutSink` spelling its ofstream sibling dropped (`stdofstreamWriter`).
- The guard here is clean: `QOR_PP_H_COMPONENTS_PIPELINE_SINKS_STDOUT`
  opens and closes `stdoutsink.h:4,28` and a live tree grep finds those
  three sites only - the misplaced-`#endif` fossil the socketconnector
  page records for `SINKS_STDOFSTREAM` does not repeat for `STDOUT`.
- The whole product is one method: `Push` is declared **private**
  (`stdoutsink.h:22`) and returns `pipeline::FlowState`, matching
  the base's virtual at `sink.h:48` - legal for a virtual, but a holder
  of `StdOutSink&` cannot call it directly, only through the base. `Pull`
  (`sink.h:49`) and `WriteBytes` (`sink.h:50`) are not overridden at all.
- The pump body runs `stdoutsink.cpp:27-48`: `GetBuffer()` (`:29`),
  `ReadRequest` (`:32`), `unitsWritten = fwrite(pData, unitSize,
  unitsToWrite, stdout)` (`:34`), `ReadAcknowledge(unitsWritten)`
  unconditionally (`:35`); when the write covers the request it fires
  `OnWriteSuccess` and returns `FlowState::Ok` (`:36-39`), otherwise
  `OnWriteError(errno, unitsWritten)` and `FlowState::Error` (`:41-44`);
  no buffer is a bare `FlowState::Error` (`:47`).
- The unit arithmetic is right: `fwrite` returns whole **items** and
  `unitsWritten` takes that count straight (`stdoutsink.cpp:34-35`); the
  second division by `unitSize` this sink used to run - and the
  `bytesWritten` name that fossilized the misreading - is gone, the
  claim bounded at the `commit:6c537d00cc` pin in `Anchors:`.
- The by-reference `unitsWritten` is written and acknowledged before any
  branch (`stdoutsink.cpp:34-35`) - a caller sees the post-write count
  even when the write came up short or zero.
- Flush discipline is destructor-only: `~StdOutSink` calls
  `fflush(stdout)` (`stdoutsink.cpp:23`), `Push` never flushes - output
  from this sink interleaves with any other C-stdio writer in the host
  process (`fwrite` to `stdout`, `:34`).
- Fossil include: the TU pulls `pipeline/source.h` (`stdoutsink.cpp:7`)
  and names no `Source` symbol anywhere in the file.
- Copyable by design: copy ctor and assignment (`stdoutsink.h:16-17`,
  `stdoutsink.cpp:13,15-19`) copy only the `Sink` base - a copy is a
  second independent writer to the one process-global `stdout`.
- Index and link agree exactly here, unlike the ofstream sibling: three
  libraries in the link line (`CMakeLists.txt:13`) match `deps.dot:130`
  and `repo_map.md:109` row for row; `qor_signals` is named by no source
  in the folder but is genuinely needed through the base's `SignalBase`
  (`sink.h:17`).
- Bootstrap and module name: 15-line bootstrap naming "Querysoft Open
  Runtime: Standard Output Sink Module" (`qor_stdoutsink.cpp:12`); the
  export macro rides the class and every member (`stdoutsink.h:11,15-18`).
- `FEATURES.md:80` calls it "Stable - std::cout Sink for Pipeline" while
  the implementation is pure C stdio (`fwrite` at `stdoutsink.cpp:34`,
  `fflush` at `:23`) and never touches `std::cout` - the feature column
  describes intent, not code.
- Test surface, counted not read: `test/CMakeLists.txt:64` compiles
  `components/pipeline/test_stdoutsink.cpp`, whose suite (`:45`) carries
  three cases - `testCompilesWithqor_stdoutsinkLinked` (`:47`),
  `canInstancestdoutsink` (`:52`), `canWriteToStdOutSink` (`:59`);
  `test/framework/test_pipeline.cpp` drives `StdOutSink` at four sites
  (`:175,198,226,257`).
- A consumer's namespace fossil: `echoclient/echoresponsepipeline.h:53`
  spells the member `qor::components::StdOutSink` - one `io` level short
  of the class's own namespace (`stdoutsink.h:9`) - while
  `hydra/responsepipeline.h:42` spells it correctly.
- Folder: 4 files, 106 physical lines - TUs 65 (bootstrap 15,
  `stdoutsink.cpp` 50), header 28, `CMakeLists.txt` 13; no `purpose.md`
  in the folder.
- Judge evidence: `cmake --build cmakebuild --target qor_stdoutsink
  --parallel 8` exit 0 on 20 Nov 2026, `stdoutsink.obj` rebuilt against
  the FlowState source and the dll re-linked - green certifies
  compilation only: the short-write and null-buffer paths below compile
  clean.

## Failure modes

- Partial write is acknowledged before it fails: a short `fwrite`
  (`stdoutsink.cpp:34`) leaves the short count already acknowledged
  (`:35`) when `OnWriteError(errno, unitsWritten)` fires the base
  `WriteErrorSignal` (`sink.cpp:88-91`) and `FlowState::Error` follows
  (`:44`) - the buffer has consumed what stdout received while the push
  still reports failure, so a caller that re-pushes on `Error`
  duplicates output for the acknowledged units.
- Silent `Error` vs empty-push `Ok`: with no buffer `Push` returns a
  bare `FlowState::Error` with no flyer (`stdoutsink.cpp:47`), while a
  zero-unit request runs `fwrite` to 0, meets the equality at `:36`, and
  reports `Ok` with `OnWriteSuccess(0)` (`:38-39`) - "the sink is dead"
  and "the buffer is gone" differ only by whether a signal fired, and
  an empty push is indistinguishable from a fully successful one.

## See also

[[qor_stdofstreamsink]] [[qor_stdfstreamconnector]] [[qor_pipeline]]
[[qor_signals]] [[qor_module]] [[qor_linereader]] [[qor_socketconnector]]

Not yet paged: `qor_stdifstreamsource` and `qor_stdinsource` - the next
two leaves of this group.
