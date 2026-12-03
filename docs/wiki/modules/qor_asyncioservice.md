---
Type: WikiPage
PageType: module
Title: "qor_asyncioservice"
Target: qor_asyncioservice
Status: current
LastVerified: 2026-12-03
Claims: 10
Summary: "Async IO service, the portable half of an IOCP/io_uring split; its exported ImplementsAsyncIOService() has no definition, and Service never initialises its context count."
Anchors:
  - { kind: in-tree, path: src/framework/io/async, symbol: qor_asyncioservice, verified: 2026-11-16 }
  - { kind: in-tree, path: src/framework/io/async/CMakeLists.txt, symbol: qor_asyncioservice, verified: 2026-11-16 }
  - { kind: in-tree, path: src/framework/io/async/CMakeLists.txt, anchor: commit:f189974cf6ccb4a829466cff7c1f9791ffa99591, verified: 2026-11-27 }
  - { kind: in-tree, path: src/framework/io/async/service.h, symbol: Service, verified: 2026-11-16 }
  - { kind: in-tree, path: src/framework/io/async/context.h, symbol: Context, verified: 2026-11-27 }
  - { kind: in-tree, path: src/framework/io/async/service.cpp, symbol: GetSession, verified: 2026-11-16 }
  - { kind: in-tree, path: src/framework/io/async/eventprocessor.h, symbol: Run, verified: 2026-11-16 }
  - { kind: in-tree, path: src/framework/io/async/CMakeLists.txt, anchor: commit:35e2dfe157ca7cd53ca42789b334254d4b5bdaeb, verified: 2026-11-29 }
  - { kind: in-tree, path: src/framework/io/async/interface.h, symbol: Accept, verified: 2026-11-29 }
  - { kind: in-tree, path: src/framework/io/async/CMakeLists.txt, anchor: commit:681ed64aa397aad7a460c8a046079d66fc3bbb47, verified: 2026-12-03 }
Sources:
  - hook-f189974cf6-qor_asyncioservice
  - hook-35e2dfe157-qor_asyncioservice
  - hook-681ed64aa3-qor_asyncioservice
Judges:
  - cmake --build cmakebuild --target qor_asyncioservice --parallel 8
---

# qor_asyncioservice

"Provides asynchronous IO through platform layer implementations. IO is initiated by applications and
waited on by background IO Tasks running on the thread pool." (`src/framework/io/async/purpose.md`,
compressed at `docs/agent/purposes.md:46`). Built SHARED from `qor_asyncioservice.cpp service.cpp
initiator.cpp` at 0.5.0; link line `qor_module qor_host qor_injection qor_current qor_thread
qor_interception qor_sync qor_issue qor_error qor_log` (`src/framework/io/async/CMakeLists.txt:14`),
copied token for token by `docs/agent/repo_map.md:58` and placed at layer 8 of its build order
(L137). 23 of the 281 `CMakeLists.txt` under `src`, `test` and `examples` name it.

- It is the portable half of a three-target split. `winqor_asyncioservice`
  (`src/platform/os/windows/io/async/CMakeLists.txt:2`, completion ports) and `linqor_asyncioservice`
  (`src/platform/os/linux/io/async/CMakeLists.txt:1`, io_uring) derive `Service`, `EventProcessor` and
  `Initiator` and register all six through `TypeRegEntry` statics inside `ThisModule()`
  (`src/platform/os/windows/io/async/winqor_asyncioservice.cpp:22-24`), which is what the
  `ExternalFactory` declarations on the base classes (`initiator.h:42`, `eventprocessor.h:53`) exist
  to receive. Neither OS sibling appears anywhere in `docs/agent/repo_map.md` - the word
  `asyncioservice` matches only this target's two lines - though 8 `CMakeLists.txt` link them.
- The wiring is constructor-driven: `Context::Context` does `new_ref<Initiator>()`, asks it
  `RequiresBackgroundProcessor()`, news an `EventProcessor` if so, connects the two and calls
  `Inflate()` (`context.h:33-42`); `Inflate` submits the processor's `Run()` to the ThreadPool, where
  the pool worker renames itself "IO Thread" (`context.h:51-55`), and `Deflate` sets the stop flag and
  joins through the stored `std::future` (`context.h:59-66`).
- `Service::Setup` sizes its context array from the pool - `PoolInstancer::GetPoolSize<Context>()`,
  the instancer `Context` registered for at `context.h:210` - news one `ref_of<Context>` per slot, and
  `GetSession` round-robins through them handing out `Session` wrappers
  (`service.cpp:23-50`). `Service` itself is a Role feature: SingletonInstancer, ExternalFactory, its
  own GUID (`service.h:54-57`), fetched by name at the consumers:
  `GetFeature<async::Service>()->GetSession()` (`src/components/io/network/server/netserver.cpp:38`),
  `AddFeature<async::Service>` in the filesystem test's role
  (`test/filesystem/test_main.cpp:38`).
- `QOR_ASYNCIOSERVICE` has 3 hits in 2 files (`initiator.h:20`, `service.h:23` and `:27`) - the first
  of the service.h pair is the free function `ImplementsAsyncIOService()` in namespace `qor`. The
  folder's other token is borrowed: `interface.h:12` forward-declares `qor::io::network::Socket`
  marked with `QOR_SOCKETS`, another target's gate.
- `Session` is the synchronisation story: a nested class of `Context` deriving `Interface`
  (`context.h:126`), whose comment reads "Provides synchronisaed access to a shared IO Context"
  (sic, `context.h:125`), holding a `Mutex` member of the Context as friend and wrapping all nine
  verbs as `Lock lock(m_sharedContext.m_access); return m_sharedContext.X(...);`
   (`context.h:134-186`). `Session::Send` now takes `const byte*, const size_t, const int`
   (`context.h:164`) and fills the pure virtual's vtable slot (`interface.h:29`) - the `byte*`/`size_t`/
   `int` overload that sat in that slot without overriding it was fixed in `commit:f189974cf6`.
- `Accept` is cancellation-aware end to end since `commit:35e2dfe157`: the pure virtual takes a
   `CancellationToken&&` (`interface.h:28`), `Context::Accept` forwards it to the initiator
   (`context.h:80-82`), `Session::Accept` locks then forwards it (`context.h:146-149`), and the base
   `Initiator::Accept` declares the token (`initiator.h:34`) with an empty-base stub
   (`initiator.cpp:33`) - the token the server's accept loop passes to break a blocked accept.
- `Connect` is the parallel seam added at `commit:681ed64a`: a pure virtual on `Interface`
   (`interface.h`), `Context::Connect` and a locking `Session::Connect` forward to the initiator
   (`context.h`), and the base `Initiator::Connect` is an empty-base stub (`initiator.cpp`) like its
   siblings - the seam the pipe server's accept state drives to break a pending connect.

## Failure modes

- `ImplementsAsyncIOService()` is declared and exported and never exists. It has exactly 1 hit across
  `src`, `test` and `examples` - the declaration at `service.h:23` - no definition in this target, no
  definition in the two OS siblings, and no caller anywhere. The predicate the design wanted ("does
   this platform actually implement async IO?") is answered instead at the far end of the pipeline:
   ten `fatal(Error_empty_base_called)` calls, nine in the `Initiator` verbs
   (`initiator.cpp:22-78`) and one in `EventProcessor::Run` (`eventprocessor.h:34`).
- `m_contextCount` is never initialised. `Service::Service()` sets `m_contextArray` and
  `m_contextIndex` but not the `unsigned m_contextCount;` that has no default initialiser
  (`service.cpp:15-19`, `service.h:47`), and both readers run without a `Setup()` guard:
  `Shutdown()` loops `context < m_contextCount` dereferencing the array and `GetSession()` takes
  `% m_contextCount` (`service.cpp:36-49`). `Shutdown()` without `Setup()` on a Debug build walks a
  null array a garbage number of times; `GetSession()` divides by garbage. And `GetSession()`
  increments `m_contextIndex` unguarded - `Service` has no mutex member - so the round-robin the
  `Session` wrapper exists to make safe races on the index that selects it.
- With no platform registration the base classes do not fail fast, they fail spinning. The base
  `Initiator::RequiresBackgroundProcessor()` returns `true` (`initiator.cpp:16`), so a `Context` whose
  `new_ref<Initiator>()` fell through to the base also news a base `EventProcessor`, and `Inflate()`
   posts its `Run()` to the thread pool, where it issues `fatal(Error_empty_base_called)` and reaches
   `while(!m_StopRequested) {}` - a busy spin on a pool thread renamed "IO Thread"
   (`eventprocessor.h:31-39`, `context.h:51-55`). The stop flag is now `std::atomic<bool>
   m_StopRequested{false}` (`eventprocessor.h:49`), so `Stop()`/`Reset()` (`:41-42`) write it visibly to
   the spinning thread; the same class still holds `bool m_freeRun{false};` with 1 hit tree-wide, never
   read, never written (`eventprocessor.h:48`).
- The index orders these two targets backwards. `qor_sockets` links `qor_asyncioservice`
  (`src/framework/io/network/CMakeLists.txt:15`), while this target reaches into `qor_sockets`'
  headers - `src/framework/io/network/address.h` at `service.h:16`, `isocket.h` at `context.h:20` -
  without naming it in `target_link_libraries` (`CMakeLists.txt:14`). It links because only headers are
  needed and neither calls into the other; `docs/agent/repo_map.md` presents it as a strict order,
  layer 7 for `qor_sockets` (L136), layer 8 for this one (L137).

## See also

[[qor_sockets]] [[qor_pipeline]] [[qor_role]] [[qor_log]] [[qor_module]]

