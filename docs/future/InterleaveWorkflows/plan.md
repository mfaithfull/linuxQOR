---
Type: Plan
Title: "Interleave N workflows on M threads with signal trees"
Parent:
Level: 0
Cursor: 0
Items:
  - Title: Fix the step contract
    Status: Drafted
    Content: ./FixTheStepContract/plan.md
  - Title: Verify the serialisation claim
    Status: Planning
    Content:
  - Title: Settle ownership and shutdown
    Status: Planning
    Content:
  - Title: Make the blocking steps non-blocking
    Status: Planning
    Content:
  - Title: Choose the bounds and idle policy
    Status: Planning
    Content:
  - Title: Design the MultiWorkflow surface
    Status: Planning
    Content:
  - Title: Implement and validate
    Status: Planning
    Content:
---

## Goal

Run N `qor::Workflow` instances on M worker threads, one `CurrentState()->Enter()` per
workitem, with no per-workflow lock and no workflow blocking another.

## Resume

Item 0 `Fix the step contract` is `Drafted`; work continues inside
`./FixTheStepContract/plan.md`. Items 1-6 are unplanned.

## Context

No README.md in this workspace. Memory bank: `memory-bank/now.md` (this session),
`memory-bank/systemPatterns.md`, `memory-bank/codingConventions.md`.

The mechanism already exists and is tested:

- `src/framework/parallel/signaltree/tree.h` - bit-packed lanes in
  `std::atomic<uint64_t>`, compile-time depth, `set()` wait-free (`fetch_or`/`fetch_add`),
  `select()` lock-free with a caller hint, `fairness_selector` / `densest_child_selector`.
- `src/framework/parallel/signaltree/set.h` - many subtrees combined into one scheduler.
- `src/framework/parallel/workitem/itemgroup.h` - `workitem_group`: `create_contract`,
  `execute_next_contract`, `this_contract::schedule()/release()`, generation-guarded slots,
  `available_` free-slot set, per-thread `tlsHint_`.
- `test/framework/parallel/workitem/test_main.cpp` - 400 contracts x 500 self-reschedules
  drained by 8 threads with exact counts. This is the pattern a workflow needs.

The workflow side (`src/framework/app/workflow/workflow.cpp`):

- `Workflow::Run()` = `while(!IsComplete()) CurrentState()->Enter();` then
  `while(!m_StateStack.empty()) PopState();`.
- `workflow::State::Enter/Suspend/Resume/Leave` are `std::function`s bound to the
  `Workflow` virtuals (workflow.cpp:17-20); states are usually set by lambdas per instance.
- Transitions (`SetState`/`PushState`/`PopState`) call `Leave`/`Suspend`/`Resume` and run
  *inside* the step.

Why the two halves already fit:

- `select()` clears the leaf bit with `fetch_and` (tree.h:162) or decrements a branch with a
  CAS (tree.h:231), so a signal is claimed by exactly one thread: two threads can never be
  inside the same workflow's `Enter()`.
- `workitem_group` does not re-signal a contract that is executing: `shared_state::schedule`
  sets the signal only when `schedule|execute` are both clear (sharedstate.h:112), and the
  signal is set later in `clear_execute_flag` (itemgroup.h:598). So one workflow's steps are
  strictly serialised, and the `acq_rel` chain (state word -> tree nodes -> `select`) is a
  happens-before edge even when consecutive steps run on different threads.
- QOR refcounts are atomic (`src/qor/memory/reference/sharedref.h:247`), so
  `CurrentState()`'s `Clone()` is safe to hand across threads.

The real workflows in this repo are already close to the required shape - and already
thread-starved. `src/components/io/network/server/netsession.h` is a 3-state
`Workflow` (connected/running/disconnect) whose `running->Enter` calls
`m_pipeline->PumpSome()` and transitions; the file comments call it "the
thread-per-connection model" and set a 30s `SetRecvTimeout`. That is the motivating case:
N sessions, M threads, and a step that currently blocks in `recv`.

## Decisions

- One `Workflow` == one contract for its whole lifetime; one step is one
  `CurrentState()->Enter()`, plus at most one `PopState()` once complete.
- No mutex on `Workflow` members. Serialisation is a property of the signal tree plus
  `clear_execute_flag`; it must be *verified*, not assumed (item 1).
- `Workflow::Run()` is not changed. The parallel driver is a new type in
  `src/framework/app/workflow`; `qor_workflow` gains a dependency on `qor_workitem`.
- Group capacity is fixed at construction (`signal_set` owns the trees). Admission control,
  not growth: workflows beyond capacity wait outside the group.
- Naming (`MultiWorkflow` vs `ParallelWorkflow`) is an open question, settled in item 5.

## Fix the step contract

`Enter()` is one virtual on `Workflow`, not one per state: every state's `Enter` lambda is
the unit, and nothing in the framework bounds how long it runs. `NetworkSession::running`
does a bounded `PumpSome()`; a state that loops internally is one un-sliceable step and
would hold a worker for its whole duration. This plan finds out, file by file, which of the
repo's ~24 workflow-bearing files are already sliceable, which block, and which need a
yield primitive - then writes the convention down so later items are not guessing.

## Verify the serialisation claim

The "no lock needed" argument rests on two invariants in `workitem_group` and one memory
ordering chain. It is load-bearing and currently untested for the *self-rescheduling* case
across a migrating thread. Open questions this item must close: does `stop()` leave
already-signalled contracts runnable (`invalidate_all` bumps generations but does not clear
the trees, and non-blocking `execute_next_contract` does not consult `stopped_`)? Does a
nested `execute_next_contract()` inside a step break the `this_contract` TLS chain? Can
TSan or a targeted stress test show a step of one workflow running twice concurrently?

## Settle ownership and shutdown

Who holds the `ref_of<Workflow>` and the `workitem` handle, and in what order must they die.
Hard constraints already visible: `~workitem_group` calls `stop()` but the `work_`/`release_`
`std::function`s are destroyed with the group, so a worker still inside `work_[id]()` is a
use-after-free; `invalidate_all()` bumps generations, which makes a *pending* release stale,
so `erase_contract` never runs and the release handler never fires. `NetworkSession`'s
destructor also touches thread-local state (`CurrentThread::GetCurrent().SetName`), which
assumes the thread it ends on. This item fixes the ownership graph and the shutdown protocol.

## Make the blocking steps non-blocking

With M < N, a step parked in `recv` costs a whole worker; a 30s idle timeout means one
quiet connection can hold a thread for 30s and starve the rest. Options to weigh:
non-blocking sockets plus a readiness source (`src/framework/io/async/service.h`) so a step
returns "no data" and reschedules; `blocking_workitem_group` parking (note that
self-rescheduling keeps the tree non-empty, so parking only helps when *every* workflow is
idle); or a bounded "waiter" state that re-arms on a timer. The choice decides whether
`NetworkSession` can move to this model at all, so it must be made before the API is frozen.

## Choose the bounds and idle policy

Two bounds are requested and both already exist as knobs: `capacity_` = workflows in flight,
worker count = concurrently executing steps. Unresolved: whether a third bound (limit
concurrently *scheduled* workflows below capacity) is wanted, what a worker does when the
tree is empty in non-blocking mode (spin, yield, exit-and-be-restarted, park), and how
fairness interacts with latency - the signal tree has no priority, so a workflow's step
latency is about N/M steps, which may be wrong for an interactive session.

## Design the MultiWorkflow surface

The API, the name, the header, the CMake wiring, and how it composes with
`app::IRunable`/`IWorkflow`. Includes the admission-control question (what `Add()` returns
when the group is full) and the completion question (the group has no drain primitive, so
`Wait()` needs its own counter).

## Implement and validate

The code and its tests: N workflows on M threads with exact per-workflow step counts, a
bounds test, a fairness observation, and a comparison against sequential `Run()`.
