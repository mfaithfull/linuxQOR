---
Type: WikiPage
PageType: module
Title: "qor_taskengine"
Target: qor_taskengine
Status: current
LastVerified: 2026-12-03
Claims: 9
Summary: "Runs ITaskFlow flows as eager coroutines hopping across the thread pool; cancellation is a flag the pump polls, and failures print to cerr the way qor_workflow's do."
Sources:
  - hook-6ff222bf20-qor_taskengine
Anchors:
  - { kind: in-tree, path: src/framework/parallel/taskengine, symbol: qor_taskengine, verified: 2026-12-03 }
  - { kind: in-tree, path: src/framework/parallel/taskengine/CMakeLists.txt, symbol: qor_taskengine, verified: 2026-12-03 }
  - { kind: in-tree, path: src/framework/parallel/taskengine/CMakeLists.txt, anchor: commit:6ff222bf202df9cae4f630f69df2b01532329006, verified: 2026-12-03 }
  - { kind: in-tree, path: src/framework/parallel/taskengine/engine.h, symbol: Engine, verified: 2026-12-03 }
  - { kind: in-tree, path: src/framework/parallel/taskengine/engine.cpp, symbol: PumpFlow, verified: 2026-12-03 }
  - { kind: in-tree, path: src/framework/parallel/taskengine/itaskflow.h, symbol: ITaskFlow, verified: 2026-12-03 }
  - { kind: in-tree, path: src/framework/parallel/taskengine/engine.cpp, symbol: Engine::AddTaskFlow, verified: 2026-12-03 }
  - { kind: in-tree, path: src/framework/parallel/taskengine/engine.cpp, symbol: Engine::Shutdown, verified: 2026-12-03 }
Judges:
  - cmake --build cmakebuild --target qor_taskengine --parallel 8
---

# qor_taskengine

The folder has no `purpose.md`, so the module stamp is the only self-description: `ThisModule()`
returns "Querysoft Open Runtime: Asynchronous Task Engine Module"
(`src/framework/parallel/taskengine/qor_taskengine.cpp:13`). Built SHARED from `qor_taskengine.cpp`
and `engine.cpp` at version 0.5.0 (`src/framework/parallel/taskengine/CMakeLists.txt:1-4`); the target
is new to the tree and `add_subdirectory(taskengine)` sits beside the four older `parallel` siblings
(`src/framework/parallel/CMakeLists.txt:5`).

- Eleven QOR dependencies - `qor_module qor_host qor_injection qor_current qor_thread qor_interception
  qor_sync qor_task qor_issue qor_error qor_log` (`CMakeLists.txt:14`) - and `docs/agent/repo_map.md`
  has no row for it at all, so the index lists the target as depending on nothing and depended on by
  nothing while `qor_workflow` already links it.
- `Engine` is a Role `Feature` and a process singleton: `class Engine : public app::IFeature`
  (`engine.h:25`), declared `SingletonInstancer` and `ExternalFactory` against a fixed `TaskEngineGUID`
  (`engine.h:61-64`), and `Setup()` pulls the pool out of the Role -
  `m_threadPool = m_Role->GetFeature<thread::ThreadPool>()` (`engine.cpp:33`).
- A flow is one pure virtual: `virtual std::function<bool(void)> NextTask() = 0` (`itaskflow.h:20`) -
  the flow hands back the next step, or null to stop, and the engine supplies the thread that runs it.
- The pump is a coroutine that hops to a pool thread each step: `PumpFlow` returns `fire_and_forget<>`
  and its loop is `co_await m_threadPool->Schedule(); auto step = flow->NextTask(); if(!step || !step())
  break;` (`engine.cpp:48-58`) - `fire_and_forget` starts eagerly and self-destroys
  (`src/framework/parallel/task/fireandforget.h:20-21`), so `AddTaskFlow` returns without joining.
- Registration is deduped by pointer: `AddTaskFlow` builds a `FlowState` and
  `m_flows.emplace(taskFlow, state)` returns without pumping when the pointer is already registered
  (`engine.cpp:75-85`).
- Cancellation is a flag the pump polls, never a join: `CancelTaskFlow` and `Shutdown` only
  `Cancelled.store(true)` (`engine.cpp:87-95`, `:36-46`); a running pump notices at the next
  `while(!state->Cancelled.load())` test (`:53`).
- The shutdown order is a comment, not a mechanism: `Shutdown` cancels every flow and the only guard
  against the pool dying first is the note "Engine must be started after threadpool so it will be
  stopped before threadpool is stopped" (`engine.cpp:43-45`); `~Engine` then asserts the registry is
  empty (`engine.cpp:26-29`).

## Failure modes

- Failures go to `std::cerr`, not `qor_log`: `PumpFlow` catches `Serious`, `std::exception` and `...`
  and prints "Workflow failed due to:" to `std::cerr` (`engine.cpp:60-71`) while its own link line names
  `qor_log` - the same break `memory-bank/codingConventions.md` ("No printf/cout/cerr - use `qor_log`")
  records for [[qor_workflow]]'s `Run()`.
- A failed flow and a finished flow are indistinguishable to the caller: the catch blocks swallow the
  exception and fall through to `FinishFlow`, which runs `OnComplete` and erases the entry
  (`engine.cpp:72`, `:97-106`), so the `onComplete` handed to `AddTaskFlow` fires on failure exactly as
  on success.

## See also

[[qor_task]] [[qor_thread]] [[qor_workflow]] [[qor_module]] [[qor_host]]
