---
Type: Plan
Title: "Fix the step contract"
Parent: "../plan.md"
Level: 1
Cursor: 0
Items:
  - Title: Census the Enter sites
    Status: Planning
    Content:
  - Title: Classify the serial generator parser sites
    Status: Planning
    Content:
  - Title: Classify the network http sites
    Status: Planning
    Content:
  - Title: Classify the ui font sites
    Status: Planning
    Content:
  - Title: Decide the yield primitive
    Status: Planning
    Content:
  - Title: Write the step contract
    Status: Planning
    Content:
---

## Goal

Establish what one workflow step is, know which of this repo's workflow states can be
sliced into steps that return promptly, and write the convention down.

## Resume

Nothing executed. Item 0 `Census the Enter sites` is next.

## Context

Parent goal: run N `qor::Workflow` instances on M worker threads, one
`CurrentState()->Enter()` per workitem, with no per-workflow lock and no workflow blocking
another.

Parent decisions inherited:

- One `Workflow` == one contract for its whole lifetime; one step is one
  `CurrentState()->Enter()`, plus at most one `PopState()` once complete.
- No mutex on `Workflow` members; serialisation comes from the signal tree.
- `Workflow::Run()` is not changed; the parallel driver is a new type.
- Group capacity is fixed at construction; admission control, not growth.

Sibling plan titles at the parent: Verify the serialisation claim; Settle ownership and
shutdown; Make the blocking steps non-blocking; Choose the bounds and idle policy; Design
the MultiWorkflow surface; Implement and validate.

Facts this plan builds on:

- `workflow::State::Enter` is a `std::function` bound to `Workflow::Enter`
  (workflow.cpp:17-20); most real states assign a lambda per instance instead of overriding
  the virtual, so the *unit of work* is the lambda, and nothing bounds its duration.
- Transitions run inside the step: `SetState` calls the outgoing `Leave()`, `PushState`
  calls `Suspend()`, `PopState` calls `Leave()` then `Resume()` and sets complete when the
  stack empties (workflow.cpp:111-167).
- `NetworkSession` (src/components/io/network/server/netsession.h) is the reference case:
  3 states, `running->Enter` = one `m_pipeline->PumpSome()` + transition, and a 30s
  `SetRecvTimeout` - i.e. the step blocks in `recv` today.

## Census the Enter sites

Produce the authoritative table this plan's later items slice over, so classification works
from ids and not from re-grepping. One scripted pass over `src` and `test` for the
subclass/override/lambda-assignment patterns already used to seed this plan
(`public workflow::IWorkflow`, `public Workflow`, `: Workflow`, `->Enter =`,
`Enter = std::bind`, `void Enter()`), writing one row per site: `file:line`, owning class,
state name if identifiable, and the file it belongs to.

Units: the 24 files the seed grep found (47 sites). Stop condition: the instrument prints
`claimed = N of N` over the table and "every site owned by exactly one file row", with N
read from the table, not from prose.

## Classify the serial generator parser sites

Read each file below and mark its sites `sliceable` (one bounded action then transition),
`looping` (an internal unbounded loop that would hold a worker), or `blocking` (a call that
parks: recv, wait, sleep, file I/O). Record the blocking call by name where found.

Units (9 files, ids from the census table):

1. `src/components/io/deserializer/deserializer.h`
2. `src/components/io/deserializer/state.cpp`
3. `src/components/io/deserializer/state.h`
4. `src/components/io/deserializer/structstate.h`
5. `src/components/io/generator/generator.h`
6. `src/components/io/generator/state.cpp`
7. `src/components/io/generator/state.h`
8. `src/components/data/parser/state.cpp`
9. `test/framework/test_workflow.cpp`

Stop condition: the classification instrument prints `classified = 9 of 9` and a per-kind
tally.

## Classify the network http sites

Same pass, same three marks. This slice is the one that decides whether the motivating case
(`NetworkSession`) can move to M-threads-at-a-time at all, so each `blocking` mark must name
the call and the timeout that bounds it.

Units (10 files):

1. `src/components/io/network/server/netserver.h`
2. `src/components/io/network/server/netsession.h`
3. `src/components/protocols/http/client/requestgenerator/requestgenerator.cpp`
4. `src/components/protocols/http/client/requestgenerator/requestgenerator.h`
5. `src/components/protocols/http/client/requestgenerator/state.cpp`
6. `src/components/protocols/http/client/requestgenerator/state.h`
7. `src/components/protocols/http/server/responsegenerator/responsegenerator.cpp`
8. `src/components/protocols/http/server/responsegenerator/responsegenerator.h`
9. `src/components/protocols/http/server/responsegenerator/state.h`
10. `src/components/protocols/http/server/httpservicefilter.cpp`

Stop condition: the classification instrument prints `classified = 10 of 10` and names the
blocking call for every `blocking` row.

## Classify the ui font sites

Same pass. The UI slice matters for a different reason: it is where thread affinity is most
likely to be assumed (a state that touches a window or a thread-local arena cannot migrate).

Units (5 files):

1. `src/components/ui/visualstate.cpp`
2. `src/components/ui/visualstate.h`
3. `src/components/ui/visualworkflow.h`
4. `src/framework/data/resources/types/font/reader/ttfinitial.cpp`
5. `src/framework/data/resources/types/font/reader/ttfinitial.h`

Stop condition: the classification instrument prints `classified = 5 of 5` and flags any
site that touches thread-local or affinity-bearing state.

## Decide the yield primitive

One question to the user, answered from the three classification tables: does the framework
get an explicit yield (e.g. a `Workflow::Yield()` / `SetStateAndYield()` that ends the step
after a transition, making the seam visible in code), or does the convention stay implicit
("an `Enter` lambda does one bounded action then transitions") with the parallel driver
trusting it? The tradeoff is honesty versus churn: an explicit primitive makes violations
findable, an implicit convention leaves a looping `Enter` invisible to the scheduler.

Stop condition: the answer is recorded as a D-entry in `docs/agent/DECISIONS.md`.

## Write the step contract

Record the result where the next plan will read it: the rule for what a step may do
(bounded work, no park, at most one transition chain), the three marks with their counts
from the tables, and the yield decision.

Units: one section in `memory-bank/codingConventions.md`, one D-entry in
`docs/agent/DECISIONS.md`. Stop condition: re-reading both files prints the tally line and
the D-entry id.
