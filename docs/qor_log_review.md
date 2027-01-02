# qor_log library code review

Date: 2027-01-01. Tree: `main` @ a65bca29 plus the uncommitted contract-doc changes from this session. Reviewer: Seb.

## 1. Scope and method

Primary target: `qor_log` — `src/qor/flyers/log` (19 sources; contract docs added 2027-01-01 under `docs/src/qor/flyers/log/`).

Trigger: `docs/assessment_jan_2027.md:30` — "Observability: logging has recorded thread-safety defects". This review tracks those defects to ground and reviews the library around them.

Because logging is a pipeline, the thread-safety chain was reviewed end to end: `qor_log` (raise/dispatch) → the flyer confinement machinery (`qor_current`, `qor_interception`) → `qor_signals` (delivery) → `qor_loghandler` and `qor_logaggregator` (handling and fan-in services) → `ThreadPool` teardown. Every finding below was verified against the current tree on 2027-01-01; the wiki defect records consulted were verified 2026-11-16..19.

Consumers traced: `examples/basic/parallel` (the "Threads and Log Aggregation" sample), `examples/experimental/visual`, `curlike`, `echoclient`, `hydra`, and `src/components/io/network/server`.

Build verdict: `cmake --build cmakebuild --target qor_log qor_loghandler qor_logaggregator --parallel 8` exits 0; all three shared libraries link. No dedicated test folder exists for the log stack (`test/` has `error`, `issue`, `interception`, `locale` but no `log`; `QORTest` merely links the three libraries, `test/CMakeLists.txt:293,304`).

## 2. Verdict

1. **`qor_log` itself carries no active thread-safety defect.** Handler dispatch, raise-site capture and level filtering are confined per thread by construction: `CurrentThread` instances are `thread_local`, their `ThreadContext` owns the `FlyerMap`, and every flyer operation goes through the calling thread's map. In the intended usage model there is no cross-thread state in the module.
2. **Every recorded thread-safety defect in the logging stack is still present.** The assessment's phrase traces to the logaggregator drain (`docs/wiki/modules/qor_logaggregator.md`, Summary `:9`, Failure modes `:178-191`, verified 2026-11-19): the plain-bool shutdown race and the unlocked file-write path. Both are unchanged in the current tree — see §3. Nothing in the log family was fixed since the wiki verification.
3. **The shutdown race has a deterministic hang face**, not merely a formal-UB one: `Listen()` unconditionally sets `m_running = true` (`logreceiver.cpp:97`), so a `Stop()` that lands before the pool thread starts listening is overwritten, and `~ThreadPool` — "Waits for all tasks to complete, then destroys all threads" (`src/framework/parallel/thread/threadpool.h:88`) — blocks forever.
4. **qor_log's own findings are robustness gaps, not races**: unguarded cross-thread flyer destruction, latent stdout interleaving when the stdout sink is enabled on per-thread handlers, an unchecked `LevelNames` index, and a handler verdict nothing acts on.
5. The log family's public surface advertises sinks that do nothing (`WriteToFileSystem`/`WriteToPipeline` are no-ops in both handlers), and `FEATURES.md:64` rates `qor_logaggregator` "Stable" while its two unsynchronized paths are exactly what a stability claim should be weighed against.

## 3. Recorded thread-safety defects — status: all still present

The records live in `docs/wiki/modules/qor_logaggregator.md` (Failure modes `:174-195`), `docs/wiki/modules/qor_loghandler.md` (`:81-85`, `:133-154`) and `docs/wiki/modules/qor_signals.md` (`:77-83`, `:97-103`). Note that the wiki page for `qor_log` itself (`docs/wiki/modules/qor_log.md`) records no thread-safety claims — its failure modes (`:31-39`) are build-graph ones. The assessment's "logging has recorded thread-safety defects" therefore points at the components-layer services, and that is where the defects are.

| # | Defect | Record | Current evidence | Status |
|---|--------|--------|------------------|--------|
| A1 (DONE) | `m_running` shutdown race | logaggregator.md:178-183 | logreceiver.h:48; logreceiver.cpp:76,79,97,98 | **Present** |
| A2 (DONE) | Unlocked write path vs locked configuration | logaggregator.md:130-134,188-191 | logreceiver.cpp:122,128,130 vs :31,47,62,68 | **Fixed** |
| A3 | Check-then-open file selection | logaggregator.md:135-139 | logreceiver.cpp:52 vs :56-59 | **Present** |
| A4 (DONE) | Pipeline sink is a TODO | logaggregator.md:104-107,184-187 | logreceiver.cpp:133-136 | **Removed** |
| A5 (DONE) | `m_fileSizeLimit` never enforced | logaggregator.md:108-114 | logreceiver.cpp:24 (set), never read; logreceiver.h:56 | **Fixed** |
| A6 (DONE) | Silent Setup without ThreadPool | logaggregator.md:73-77,174-177 | logaggregator.cpp:47-56 (no else) | **Present** |
| A7 (DONE) | Shutdown not synchronized with drain | logaggregator.md:78-81 | logaggregator.cpp:59-62; logreceiver.cpp:72-80 | **Present** |
| A8 (DONE) | Unchecked `LevelNames` index | loghandler.md:81-85,149-154 | loghandler.cpp:97; defaultloghandler.cpp:103 | **Present** |

### A1. The shutdown-flag data race

`m_running` is a plain `bool` (`logreceiver.h:48`). `<atomic>` is included in both aggregator headers (`logreceiver.h:7`, `logaggregator.h:28`) and used for nothing in either class.

- `Stop()` writes the flag twice: inside the lock at `logreceiver.cpp:76`, notifies at `:78`, then writes again unguarded at `:79`. The duplicate write shows the author fought this window; it does not close it.
- `Listen()` writes `m_running = true` unguarded at `:97` and reads it in `while (m_running)` at `:98` — both outside the mutex (the lock is taken inside the loop at `:100`, after the condition).
- Writer-side locking buys nothing because the reader never locks: there is no happens-before between `Stop()`'s writes and `Listen()`'s accesses on the paths that matter (the `:97` write against `:76`/`:79`; the `:98`/`:111` reads before the first lock acquisition of an iteration). That is a formal data race — undefined behaviour. In practice the mutex-protected paths and the 250 ms `wait_for` (`:116`) make a missed stop unlikely, but the standard guarantees nothing and the compiler is free to exploit the UB.
- **The deterministic consequence**: `Setup()` posts `Listen()` on the pool (`logaggregator.cpp:49-55`). If `Shutdown()` runs before the pool thread begins the task — a fast lifecycle, or a setup-failure path — `Stop()` flips the flag, the notify is lost (no waiter yet), and `Listen()` then sets `m_running = true` at `:97`, resurrecting it. The drain loop never observes the stop, the task never completes, and `~ThreadPool` waits forever: a shutdown hang. The double write at `:76`/`:79` cannot prevent this because `:97` overwrites both.
- `Listen()`'s `else if (!m_running) break;` (`:111-114`) is dead in the intended semantics — `while (m_running)` tests the same flag on every pass — and its only way to fire is the race itself.

### A2. The unlocked write path

`ReceiveLog` (`logreceiver.cpp:120-137`) reads the three sink flags unlocked (`:122`, `:128`, `:133`) and writes through `m_refLogFile` unlocked (`:130`). The setters and `WriteToFileSystem` take `std::scoped_lock` (`:31`, `:47`, `:68`) — writer-side locks that protect writers from each other but nothing from the unlocked reader.

- Flag race: `ReceiveLog`'s reads race the setters' locked writes.
- Handle race: `WriteToFileSystem` reassigns `m_refLogFile` under the lock (`:56-59`); `ReceiveLog` dereferences it unlocked. A reconfiguration during traffic writes through a handle being replaced — torn or lost lines, or a write to a closed file; the reference itself is updated non-atomically.

Mitigating factor in the shipped wiring: `ReceiveLog` runs only on the single drain thread (`compareThreads()` returns `false`, `:89-92`, so queued delivery funnels everything through `Listen()`), and the examples configure the receiver once at Setup before traffic (`examples/basic/parallel/prole.cpp:27-28`). So the race is **latent in the standard pattern** — but nothing enforces that ordering: the setters are public and callable at any time. The API is unsynchronized; safety is convention only.

### A3. Check-then-open file selection

The roll probe checks `index.Exists()` (`logreceiver.cpp:52`) and `Open` then re-checks `logFileIndex.Exists()` to choose `Append` vs `CreateNew | Exclusive` (`:56-59`). Check and create are separate calls; another process creating the file in between flips the choice. Serialized against other `LogReceiver` methods by `m_mutex`, but not against the filesystem. Minor.

### A4-A7. The rest of the recorded set

- **A4**: `WriteToPipeline` sets a flag (`:66-70`) whose only consumer is `//TODO:` (`:133-136`). The public API exists; its effect is nothing.
- **A5**: `m_fileSizeLimit` is initialised to 10 MiB (`:24`) and read nowhere in the tree. Rolling is driven by file count and total bytes only (`:52`). The per-file cap the field names is never enforced.
- **A6**: `Setup()` fetches the ThreadPool feature and posts the listener only `if(m_threadPool.IsNotNull())` (`logaggregator.cpp:47`); there is no else, no log, no error. A role assembled without a ThreadPool owns a log service that never listens — silently, and the module that would report it is the one that failed to start.
- **A7**: `Shutdown()` calls `m_receiver.Stop()` and nothing else (`logaggregator.cpp:59-62`). `Stop` flips the flag and returns (`logreceiver.cpp:72-80`); the pool thread may still be inside `Listen()`/`ReceiveLog()` when the service reports shutdown. Safety then depends entirely on teardown order: `LogAggregatorService` holds the receiver **by value** (`logaggregator.h:69`), so if the service is destroyed while the drain thread is running, the thread executes against a destroyed receiver — use-after-free. The saving grace is that `~ThreadPool` joins (`threadpool.h:88`), but only if the pool feature is torn down before the service, an ordering the service neither enforces nor documents. A1's resurrection window breaks even that grace (hang instead of UAF). Related: queued slots survive `disconnect` — `do_signal.h:80-87` clones receiver and slot into the queue, and disconnect removes the connection but not entries already queued. Harmless while the receiver outlives the queue; the same lifecycle dependency.

### A8. The unchecked level index

Both handlers render with `LevelNames[(int)log.what().GetLevel()]` with no bounds check (`loghandler.cpp:97`, `defaultloghandler.cpp:103`). The level is stamped from the closed enum at construction, so this is safe in practice; a payload carrying an out-of-range `Level` (a cast, or a future enum gap against the name table) is UB. The level filter above the subscript (`m_level > level → return false`) does not bound it from above.

## 4. Why qor_log itself is race-free by construction

The confinement chain, verified first-hand:

- `CurrentThread` instances live in `thread_local` holders (`src/qor/essentials/current/currentthread.cpp:13-14`); `GetCurrent()` resolves through them (`:66-69`), and `Context()` returns the thread's own `ThreadContext` (`:100-103`).
- `ThreadContext` owns the `FlyerMap` (`detail/threadcontext.h:33-35`) and the function-context stack. The map is a plain `std::map` with no lock (`detail/flyermap.h:77`) — safe only because it is never shared; its own comment says "Thread local container" (`flyermap.h:16`).
- Every flyer operation goes through the calling thread's map: `Flyer::Push`/`Pop` (`src/qor/flyers/interception/flyer.h:23-42`), handler lookup via `new_ref` (`FlyerMap::Lookup`, `flyermap.h:64-73`), and the log GUID/ref declarations that make each handler type findable (`src/qor/flyers/log/handler.h:26-48`).
- `Log` construction stamps the where from the thread's function context (`log.cpp:14-21`, `:23-35`); `issue<T>()` raises on the calling thread and the issue lives only for the raise call (`src/qor/flyers/issue/issue.h:151-155`).
- Handler state (`m_forward`, `m_writeToStandardOutput`, `m_level` — `defaultloghandler.h:49-51`, `loghandler.h:47-49`) belongs to a stack-scoped flyer registered on exactly one thread.

So: dispatch, raise sites, level filtering and handler state have no cross-thread path in normal use. The examples honour the discipline — `examples/basic/parallel/main.cpp:31` (main-thread handler), `:64` (a handler stack-constructed inside the task thread), each connected with `QueuedConnection` (`:69-71`), disconnected at task end (`:81-82`).

## 5. Findings on qor_log proper

### B1. Cross-thread flyer destruction is unguarded

`Flyer::Pop()` unconfigures on the **destroying** thread's map, restoring `m_anyPrevious` captured on the **pushing** thread (`flyer.h:38-42`). If a handler is constructed on thread A and destroyed on thread B: thread B's map entry for that GUID is restored to A's previous state (corruption), and thread A's map keeps a dangling pointer to the destroyed handler — the next raise on A dispatches to freed memory. Nothing guards this: no thread-id check, no debug assert. The stack discipline is documented (`docs/src/qor/flyers/log/handler.md`, `docs/src/qor/flyers/error/handler.md`) but enforced by convention only. A debug-build assertion that `Pop()` runs on the pushing thread would turn silent corruption into a loud failure.

### B2. Stdout interleaving is latent, not active

`DefaultLogHandler::Handle` writes `std::cout << logMessage << std::endl` (`defaultloghandler.cpp:111-114`) — two operations — on the **emitting** thread. If `WriteToStandardOutput(true)` is enabled on per-thread handlers (the API allows it; the default is off, `defaultloghandler.cpp:24`, `loghandler.cpp:15`), concurrent raises from multiple threads interleave: no stdio corruption (glibc locks `FILE*`), but a message and its newline can split across threads. In the shipped examples this path is off on the handlers; stdout is written only by `ReceiveLog` on the single drain thread (`logreceiver.cpp:124-125`), which is single-writer. Design gap: the handler stdout path has no per-message atomicity.

### B3. Signal delivery: fan-in safety is a consumer choice

`forward` emits on the raising thread (`defaultloghandler.cpp:12-15`, `:106-109`; `loghandler.cpp:100-103`, `:113-116`). Delivery depends on the connection kind and the receiver (`do_signal.h:77-106`):

- **QueuedConnection / Auto with `compareThreads()` false** → `PendingSlot` with copied data (`:80-85`) → `LogReceiver::queueSlot` (mutex + deque, `logreceiver.cpp:82-87`) → drain thread. This is the safe fan-in, and it is what every consumer uses (`examples/basic/parallel/main.cpp:69-71`, `prole.cpp:19-21`; `visual.cpp:100`; `curlike/main.cpp:62`; `echoclient_main.cpp:59-60`; `hydra/echoworkflow.cpp:42-44`).
- **DirectConnection** → the slot is invoked inline on the emitting thread (`do_signal.h:100-106`) — `ReceiveLog` would then run concurrently on every raising thread, making A2's unlocked file write an **active** race. Nothing in `qor_log` prevents a DirectConnection to `ReceiveLog`; the safety of log fan-in rests entirely on the consumer choosing Queued/Auto. `LogReceiver` is the one receiver that overrides `compareThreads()` to force queueing for Auto (`logreceiver.cpp:89-92`); every other receiver keeps the base `true` (`slotbase.cpp:79-82`), and the base `queueSlot` runs the slot inline (`:84-88`) — so an explicit QueuedConnection to a non-overriding receiver also runs on the emitting thread (wiki qor_signals.md:70-73).
- **BlockingQueuedConnection** → the data pack is built with the copy flag false (`do_signal.h:93-95`), so the pending slot references `activate()`'s stack frame; `LogReceiver` is exactly the kind of override that actually defers a slot, so the drain would execute against a dead frame — UB. **Latent**: no consumer in `src`, `examples` or `test` uses `BlockingQueuedConnection` (tree-wide grep finds only the enum and `do_signal.h`). The wiki records the hazard for deferring receivers (qor_signals.md:77-83); it applies concretely to `LogReceiver`.
- Connect/disconnect is serialized against emit by the rwlock on the connect list (`do_signal.h:53` lock_read during activate; `addConnection` takes a write handle, `signalbase.cpp:100-118`), so hydra-style runtime connect/disconnect (`echoworkflow.cpp:42-44`, `:123-125`) is safe at the list level — with the queued-slot caveat from A7.

### B4. The handler verdict is never acted on

The handlers return `bool` (`IssueHandler::Handle` contract), but every log `Handle()` ignores it (`log.cpp:47-54`; the level classes likewise), `Log::Escalate()` is a no-op (`log.cpp:56`), and `Resolve` is never invoked for logs. "Handled" has no downstream consequence: logging is fire-and-forget by design (recorded in `docs/src/qor/flyers/log/log.md`). Worth knowing when reading `DefaultLogHandler::Handle`'s `return true` (`:116`) — it means "I rendered and delivered", and no caller checks.

### B5. Two twins, two signal mechanisms

`DefaultLogHandler` (qor_log) and `LogHandler` (qor_loghandler) are near-copies — same filter, same state, same forward signal — but they solve signal identity differently: `DefaultLogHandler` exposes `GetForwardSignal()` to nail the signal's address inside the log module's build (`defaultloghandler.h:38-43`, `defaultloghandler.cpp:17-20`; the mechanism works because `qor_pp_signal_func` is `qor_pp_noinline`, `signal.h:51`), while examples connect `LogHandler` with the bare member pointer (`hydra/echoworkflow.cpp:42`). The examples use each twin's own mechanism, so both work today; the divergence is a trap for the next consumer. Cosmetic drift between the twins: `DefaultLogHandler::WhereText` joins fields with `|` (`defaultloghandler.cpp:32-39`), `LogHandler` with commas (`loghandler.cpp:26-33`).

## 6. Other findings

- **No-op fluent setters** (`defaultloghandler.cpp:72-82`, `loghandler.cpp:66-76`): `WriteToFileSystem()`/`WriteToPipeline()` are comment-only no-ops with no backing member (`loghandler.h:47-49` declares exactly three members). They chain, compile, and silently drop the request. `src/qor/flyers/log/status.md` already tracks DefaultLogHandler's incompleteness; `FEATURES.md:87` rates qor_loghandler "Stable, Incomplete".
- **Timestamps are not times**: both handlers print nanoseconds-since-epoch as the time field (`defaultloghandler.cpp:54-58`, `loghandler.cpp:48-52`), and `LogHandler::MessageText` embeds a `\n` mid-entry which `Handle` then ends with `std::endl` (`loghandler.cpp:51`, `:107`) — ragged output. Consistent with the assessment's "no date/time library at all".
- **CMake**: `add_library(qor_log SHARED ...)` hard-codes the target name instead of `${target}` (`src/qor/flyers/log/CMakeLists.txt:2` vs `:4`) — one of only five such targets tree-wide (wiki qor_signals.md:42-44); and the folder re-declares `project(QOR VERSION 0.5.0 ...)` (`:1`), so its version defines expand independently of the parent scope.
- **Naming drift**: `loghandler.h:22` declares `LogHandler(log::Level legLevel)` while the definition spells `logLevel` (`loghandler.cpp:13`); the guard `QOR_PP_H_COMPONENTS_FRAMEWORK_LOGHANDLER` (`loghandler.h:4-5,53`) says FRAMEWORK for a folder at `src/components/qor/loghandler`.
- **Vestigial includes**: the log sources include `src/qor/flyers/error/error.h` (`log.cpp:6`, and the same include in every level `.cpp` and `defaultloghandler.cpp:7`) although logs derive from `Issue`, not `ErrorBase`; the handler machinery arrives via `log/handler.h:16`. The dependency edge log → error exists in the link line (`CMakeLists.txt:16`) and in these includes, while error does not link log (wiki qor_log.md:36-38).
- **No dedicated tests**: no `test/log` folder; the log libraries are linked into `QORTest` (`test/CMakeLists.txt:293,304`) but nothing exercises raise → filter → forward → drain. A multi-threaded fan-in test would exercise exactly the A1/A7 handshake.
- **FEATURES.md honesty**: `FEATURES.md:64` rates qor_logaggregator "Stable" against A1/A2/A7 (the wiki flags the same contradiction, qor_logaggregator.md:192-195).

## 7. Recommendations, in priority order

1. **Fix the shutdown handshake (A1)** — a few lines kill the UB and the hang window: initialise the flag `true` in the constructor, drop `Listen()`'s unconditional `m_running = true` (`logreceiver.cpp:97`), drop `Stop()`'s second unguarded write (`:79`), drop the dead break (`:111-114`). `<atomic>` is already included if a lock-free flag is preferred; the mutex discipline is cheaper to reason about.
2. **Serialize the write path (A2)** — take `m_mutex` in `ReceiveLog` around the flag reads and the file write, or snapshot flags and the file ref under the lock and write outside. The drain is single-threaded, so contention is only against configuration setters.
3. **Make Shutdown synchronous (A7)** — have `Stop()` wait for `Listen()` to exit (a done-flag or condition variable set on loop exit) so the receiver's destruction can never overlap the drain thread, independent of feature teardown order.
4. **Close the latent hazard (B3)** — either document the QueuedConnection/Auto requirement in the receiver's contract, or have `LogReceiver::queueSlot` refuse `BlockingQueuedConnection` (the one kind whose payload it cannot safely defer).
5. **Robustness in qor_log (A8, B1)** — bounds-check the `LevelNames` index in both handlers (or assert the level is in range); add a debug-build thread-id assertion to `Flyer::Pop`.
6. **Make the API honest** — implement or remove the no-op setters; wire `m_fileSizeLimit` or drop the field; give `Setup()` a loud failure when the ThreadPool feature is absent (A6).
7. **Add a test** — a `test/log` folder with a multi-threaded fan-in test (raise on N threads → queued drain → file + stdout) would have caught A1/A2 and would guard the handshake against regression.

## 8. Records consulted

- `docs/assessment_jan_2027.md:30` (the trigger), `FEATURES.md:63-64,87`, `src/qor/flyers/log/status.md`
- `docs/wiki/modules/qor_log.md`, `qor_loghandler.md`, `qor_logaggregator.md`, `qor_signals.md` (defect records; verified 2026-11-16..19, re-checked against the tree 2027-01-01)
- Contract docs added this session: `docs/src/qor/flyers/log/*.md`, plus `docs/src/qor/flyers/error/handler.md`, `issue/issue.md` for the base protocols