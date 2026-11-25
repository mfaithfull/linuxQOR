---
Type: Plan
Title: "Collapse the ctor boilerplate"
Parent: "../plan.md"
Level: 1
Cursor: 2
Items:
  - Title: Land the State wire helper
    Status: Atomic
    Content:
  - Title: Rewrite the ctor batches
    Status: Refined
    Content: ./RewriteCtorBatches/plan.md
---

# CollapseCtorBoilerplate

Slug: `CollapseCtorBoilerplate` (23 chars; no collision).

## Goal

Remove the `Enter = [this]{...}; Resume = [this]{...};` repetition at ~140 state ctors (review §2.7, ~12 lines x 140) behind one yaml-local free-function helper (root decision 7), rewritten in folder-group batches with a gate per batch.

## Context

Inherited from `../plan.md`: behaviour frozen (mechanical rewrite - the lambdas' bodies move unchanged into the helper call sites); gate = build `QORTestYAML` + run from its own Debug directory; `// doc:` line + contract doc for the helper header that gains the wiring function; every rewritten state file is edited, so each gets its `// doc:` line + contract doc per decision 3 (the contract doc for a leaf state is short: what the state guarantees, nothing about the wiring). Runs last among the code items (review §4 stage 4 tail), after `../FactorLiveDuplicates/plan.md`, so rebased classes are wired once on their base.

Grep `Resume = [this]` for the live census (verified 140 sites, 24 Nov 2026). There is no yaml-local `State` base: `Enter`/`Resume` are `std::function` members of the framework `qor::ParserState` (`src/components/data/parser/state.h`, base `fastflow::Step`), shared with io/http parsers - do not edit it. The boilerplate shape is `Enter = [this]{ Run(); }; Resume = [this]{ Run(); };` (often the same member fn on both sides, sometimes two).

## Land the State wire helper

Add the free-function helper (e.g. `WireRun(state, &X::Run)` and a two-fn overload `WireRun(state, &X::EnterFn, &X::ResumeFn)`) in a small header under `parser/states/` (root decision 7 - no framework edit, no re-parenting); it assigns the `Enter`/`Resume` lambdas that call the member functions the ctors repeat - the helper replaces only the assignment boilerplate, not the behaviour. Contract doc for the helper header records the wiring invariant (every state's Enter/Resume are wired exactly once). Gate green with zero ctor sites yet rewritten (helper is additive).

## Rewrite the ctor batches

Refined - see `./RewriteCtorBatches/plan.md`. Replace the boilerplate at every `Resume = [this]` site with the helper call, folder-group by folder-group, gate green per batch; stop when the grep count is zero.
