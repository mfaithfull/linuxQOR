# Inter-parameter checks: implementation plan

Implementation plan for the scoping in `docs/interparamchecks.md`: make
`CheckedParam` checks that read *other* parameters reliable by indexing
parameters explicitly and deferring checks until every argument exists.

All open decisions are settled (recorded in D1–D10 below). This plan is
self-contained; the scoping document remains the evidence for the defect.

## Decisions (locked)

| # | Decision | Choice |
|---|----------|--------|
| D1 | Parameter storage | `std::map<int, ParameterBase> m_parameters` replaces `ParameterBase m_aParameters[s_maxParams]` (`callcontext.h:78`). |
| D2 | Collision and bounds | Duplicate index raises `std::logic_error` at registration. Negative index raises too. `s_maxParams` is removed entirely — the map accepts any index `>= 0`. |
| D3 | `m_paramCount` | Dropped. `m_parameters.size()` if a count is ever required. |
| D4 | Backwards compatibility | None. `CheckedParam<Index, T, Check>` is index-first; `CheckedParam<int>` no longer compiles. All three call sites update. |
| D5 | `LargerThan` second template parameter | Names the *other* parameter's declared index. Index semantics get clear documentation (see doc updates). |
| D6 | Deferral trigger | `CallContext::CallMade` runs the queued checks **before** forwarding to the interceptor. Parameter checks run before anything else. |
| D7 | Check protocol | Unchanged: `Check::Check(T value)`, static, one argument. A sibling-reading check reaches the owning context via `FunctionContextLock::ParentCallContextPtr()` — correct for one level of nesting, the same limit today's code has. Documented, not hidden. |
| D8 | Fail-loudly mechanism | `std::logic_error`. Precedent: `src/qor/flyers/issue/issue.h:82` throws it for missing context. Tests assert by catching around the call; the harness logs uncaught exceptions as failures (`src/qor/tdd/test/factory.h:143-149`), so every throwing path in a test is wrapped. |
| D9 | Type erasure | Per-instantiation static thunk `void (*)(void*)` stored in the queue. The `ParameterBase` layout is untouched. |
| D10 | `Parameters()` shape | `const std::map<int, ParameterBase>& Parameters()` — accessor kept, meaning changes from registration order to declared index. Checks use `find()`. |

## Design

### Storage

`CallContext` holds `std::map<int, ParameterBase> m_parameters` keyed by declared
index. `m_aParameters`, `m_paramCount` and `s_maxParams` are removed. `m_ReturnValue`
is untouched — the return path never touches parameters.

### Registration and failure modes

`CallContext::Register(int index, T& t)` captures the parameter address in a
`ParameterPass` and forwards to `OutOfLineRegistration(int index, ParameterBase&)`,
the single choke point. That function validates and inserts:

- `index < 0` → `std::logic_error`.
- Index already present → `std::logic_error` (a collision where the old append
  order could not produce one is now a caller error, reported, not inherited).
- Otherwise `m_parameters.emplace(index, Param)`.

Throws land in `callcontext.cpp`, so the forceinline header path stays light.
A throw during argument materialisation unwinds the call: queued entries for
parameters that registered before the throw are never dereferenced (the queue
dies with the caller's `CallContext`), so unwinding is safe by construction.

### Deferred checks

Construction no longer runs the check. `CheckedParam`'s constructor queues:

```cpp
struct QueuedCheck
{
    void* m_pCheckable{nullptr};
    void (*m_pRun)(void*){nullptr};
};
```

on the caller's `CallContext` (`std::vector<QueuedCheck> m_queuedChecks`), via
`QueueCheck(void* pCheckable, void (*pRun)(void*))`. The thunk is a private
static member of `CheckedParam`, one per instantiation:

```cpp
static void RunCheck(void* pCheckable)
{
    CheckedParam< Index, T, Check >* pChecked = static_cast< CheckedParam< Index, T, Check >* >(pCheckable);
    Check::Check(pChecked->m_Param);
}
```

`NoCheck` parameters are not queued (`std::is_same_v<Check, NoCheck>` skip in the
constructor) — the default case stays free.

The queue is flushed at the top of `CallContext::CallMade`, which `FunctionContext::Init`
(`functioncontext.cpp:64-82`) calls exactly when the callee's context registers:
every argument temporary has been constructed, and the temporaries are still
alive — the flush holds pointers into them, and dereferencing after the call
would dangle. `CallMade` then forwards to the interceptor as before (D6): the
interceptor never observes a call whose parameter checks have not run.

`functioncontext.cpp` is not edited; the deferral point already exists.

### Check protocol and sibling lookup (D7)

At flush time the thread's current context is the callee's, and the callee's
`CallContext` is empty. A sibling-reading check therefore reads
`FunctionContextLock::ParentCallContextPtr()` — the caller's context, where the
parameters were registered. One level of nesting; a check two frames deep reads
the wrong context. That limit is the one the current code already has, and it
goes into the docs rather than staying tacit.

A check that names an index absent from the map throws `std::logic_error`
(D8). The silent no-op the scoping model found cannot come back: the missing
slot is reported, not skipped.

### Requirement on callees

A function without `qor_pp_fcontext`/`qor_pp_ofcontext` (or one whose parent
context is locked at entry, so `Init` skips `CallMade`) has no deferral point:
its parameter checks are queued and never run. Every current use has a context.
The requirement is stated in the docs, not assumed.

## File changes

No new files; no `CMakeLists.txt` change; no regeneration needed.

### `src/qor/flyers/interception/callcontext.h`

- Add `#include <map>` and `#include <vector>` (standard headers before the QOR
  local include, per convention).
- Add `QueuedCheck` (above).
- `Register` becomes `template< typename T > qor_pp_forceinline void Register(int index, T& t)` —
  builds the `ParameterPass`, forwards to `OutOfLineRegistration(index, paramt)`.
- `Parameters()` becomes `qor_pp_module_interface(QOR_INTERCEPTION) const std::map<int, ParameterBase>& Parameters();`.
- Add `QueueCheck(void*, void (*)(void*))` and `RunQueuedChecks()` as module-interface members.
- `OutOfLineRegistration` becomes `void qor_pp_noinline OutOfLineRegistration(int index, ParameterBase& Param);`.
- Remove `s_maxParams`, `m_aParameters`, `m_paramCount`; add `m_parameters` and `m_queuedChecks`.
- `ParameterPass`, `RegisterReturn`, `ReturnValue`, the four event declarations: unchanged.

### `src/qor/flyers/interception/callcontext.cpp`

- `Parameters()` returns `m_parameters`.
- `OutOfLineRegistration(int index, ParameterBase& Param)`: negative → throw;
  `emplace` not inserted (duplicate) → throw; else insert. Add `<stdexcept>`
  if `configuration.h` does not already provide `std::logic_error`.
- `QueueCheck`: `m_queuedChecks.push_back(...)`.
- `RunQueuedChecks()`: invoke each entry's thunk on its target, then `clear()`.
- `CallMade`: call `RunQueuedChecks()` before the interceptor lookup and forward.

### `src/qor/flyers/interception/parameters/paramregister.h`

Constructor becomes index-aware:

```cpp
template< typename T >ParamRegister(int index, T* pParam)
{
    FunctionContextLock fcl;
    dynamic_cast<CallContext*>(fcl.CallContextPtr())->Register(index, *pParam);
}
```

Single-purpose: registration only. The unchecked-null `CallContextPtr()`
dereference is existing caller-error semantics (`docs/flyers_review.md` §4.5)
and stays out of scope.

### `src/qor/flyers/interception/parameters/checkedparam.h`

- `template< int Index, class T, class Check = NoCheck >`.
- Constructor: `CheckedParam(T param) : ParamRegister(Index, &m_Param), m_Param(param)`;
  body queues `RunCheck` on the caller's context unless `Check` is `NoCheck`.
  The check no longer runs here.
- Add private `static void RunCheck(void*)` (sketch above); add `<type_traits>`.
- Conversion/address-of/member-access operators: unchanged.

### `src/qor/flyers/interception/parameters/checks/nocheck.h`

Code unchanged — the protocol (D7) is untouched and the skip happens in
`CheckedParam`. Its doc gets at most a behaviour note (see doc updates).

### `test/interception/test_parameters.cpp`

- `doSomethingUnsafe`: `CheckedParam<0, int> a`.
- `doSomethingSafe`: `CheckedParam<0, int, CustomCheck> a`.
- `doSomethingRelative`: `CheckedParam<0, int, LargerThan<int, 1>> a, CheckedParam<1, int> b` —
  the comment "a must be larger than b" stays true; the `1` now names `b` by
  declared index, not by whatever landed in slot 1.
- `LargerThan` becomes `template< typename paramType, int compareIndex >`:

```cpp
static void Check(paramType value)
{
    FunctionContextLock fcl;
    CallContext* pCallContext = fcl.ParentCallContextPtr();
    if( pCallContext == nullptr )
    {
        throw std::logic_error("LargerThan: no owning call context at check time");
    }
    const std::map<int, ParameterBase>& params = pCallContext->Parameters();
    auto it = params.find(compareIndex);
    if( it == params.end() )
    {
        throw std::logic_error("LargerThan: compared parameter index is not registered");
    }
    paramType* pParam = reinterpret_cast<paramType*>(it->second.m_p);
    if( pParam == nullptr )
    {
        throw std::logic_error("LargerThan: compared parameter carries no address");
    }
    // verdict as before: set globalRelativeParamCheckResult
}
```

  Add `<stdexcept>` to the test includes if not already provided.
- New cases (names follow the camelCase convention):

```cpp
int doSomethingTriple( CheckedParam<0, int, LargerThan<int, 1>> a, CheckedParam<1, int> b, CheckedParam<2, int> c) //a must be larger than b only
{
    qor_pp_fcontext;
    return a + b + c;
}

qor_pp_test_suite_case(ParameterInterceptionTestSuite, canKeepRelativeCheckScopedToNamedIndex)
{
    qor_pp_ofcontext;
    globalRelativeParamCheckResult = false;
    int value = doSomethingTriple(7, 3, 8);   //a > b is true, a > c is false
    qor_pp_assert_that(value).isEqualTo(18);
    qor_pp_assert_that(globalRelativeParamCheckResult).isTrue();
}
```

  With `(7, 3, 8)` a comparison against every other parameter would flip the
  result false (`7 > 8`); a true result proves the check compared exactly the
  parameter declared at index 1.

```cpp
int doSomethingUnregisteredIndex(CheckedParam<0, int, LargerThan<int, 9>> a) //index 9 is never declared
{
    qor_pp_fcontext;
    return a;
}

qor_pp_test_suite_case(ParameterInterceptionTestSuite, canFailLoudlyOnUnregisteredIndex)
{
    qor_pp_ofcontext;
    bool threw = false;
    try
    {
        doSomethingUnregisteredIndex(5);
    }
    catch (const std::logic_error&)
    {
        threw = true;
    }
    qor_pp_assert_that(threw).isTrue();
}
```

  The throw crosses the callee's `FunctionContext` construction (flush inside
  `CallMade` inside `Init`); unwinding runs the context destructors normally.
  Verify empirically that it propagates cleanly — if it does not, the mechanism
  is wrong; fix the mechanism, do not weaken the test.

```cpp
int doSomethingDuplicateIndex(CheckedParam<0, int> a, CheckedParam<0, int> b)
{
    qor_pp_fcontext;
    return a + b;
}

int doSomethingNegativeIndex(CheckedParam<-1, int> a)
{
    qor_pp_fcontext;
    return a;
}

qor_pp_test_suite_case(ParameterInterceptionTestSuite, canRejectInvalidIndexAtRegistration)
{
    qor_pp_ofcontext;
    bool threwDuplicate = false;
    try
    {
        doSomethingDuplicateIndex(1, 2);
    }
    catch (const std::logic_error&)
    {
        threwDuplicate = true;
    }
    qor_pp_assert_that(threwDuplicate).isTrue();

    bool threwNegative = false;
    try
    {
        doSomethingNegativeIndex(1);
    }
    catch (const std::logic_error&)
    {
        threwNegative = true;
    }
    qor_pp_assert_that(threwNegative).isTrue();
}
```

  Both throws happen during argument materialisation, before the callee is
  entered, and on either frontend's argument order — frontend-independent.

## Docs to update (contract tree, same change)

- `docs/src/qor/flyers/interception/callcontext.md` — map storage keyed by
  declared index; throw on negative/duplicate instead of silent drop;
  `Parameters()` const map reference; `QueuedCheck` queue and flush at the top
  of `CallMade` before the interceptor; removal of `m_aParameters`,
  `m_paramCount`, `s_maxParams`; invariants section rewritten.
- `docs/src/qor/flyers/interception/parameters/checkedparam.md` —
  `CheckedParam<Index, T, Check>`; the check is deferred to `CallMade`, not run
  at construction; the `RunCheck` thunk; `NoCheck` parameters are not queued;
  the instrumented-callee requirement; the one-level parent-context limit (D7).
- `docs/src/qor/flyers/interception/parameters/paramregister.md` —
  index-aware registration; capacity/drop semantics replaced by throw semantics.
- `docs/src/qor/flyers/interception/parameters/checks/nocheck.md` — one line if
  the contract warrants it (NoCheck parameters are not queued); verify during
  implementation and leave untouched if nothing in the recorded contract changed.
- `src/qor/flyers/interception/status.md` — note the parameter-check rework as
  landing under the awaited C++20 review. `purpose.md` still holds; unchanged.
- `docs/flyers_review.md` — dated review artefact describing the pre-change
  shape; left as-is, not a contract doc.

## Implementation steps

Test-first per the conventions: research done (scoping doc, baseline below),
then tests, then the smallest machinery that makes them green.

- [x] **Step 0 — Baseline.** clang 18.1.3 (`cmakebuild`, cached compiler) on
  2 Jan 2027: 9/10 related cases green; `canCheckParameterRelationWithCustomCheck`
  red (`[FAIL](1/1)`, exit 1). GCC 13.3 passes the relation cases today (scoping
  doc measurement) — after the change both frontends must pass, which is the
  frontend-independence proof.
- [ ] **Step 1 — RED.** Apply every test change above (call sites, `LargerThan`,
  three new cases). Build `QORTest`: the compile must fail against the old API
  (`CheckedParam<int>` gone, `Parameters()` shape gone). Record the errors.
- [ ] **Step 2 — Storage.** `callcontext.h/.cpp`: map, indexed
  `OutOfLineRegistration` with throws, `Parameters()` const ref, remove
  `m_aParameters`/`m_paramCount`/`s_maxParams`.
- [ ] **Step 3 — Deferral.** `QueuedCheck`/`QueueCheck`/`RunQueuedChecks`,
  flush at the top of `CallMade`; `ParamRegister` index; `CheckedParam<Index, ...>`
  with `RunCheck` and the `NoCheck` skip.
- [ ] **Step 4 — GREEN on clang.** Build; run the eight `ParameterInterceptionTestSuite`
  cases. If the loud-failure or duplicate case does not throw, fix the mechanism.
- [ ] **Step 5 — Regression guard.** Run the other interception suites
  (`FunctionContextTestSuite`, `CallInterceptorTestSuite`,
  `FunctionContextLockTestSuite` — 5 cases, all green at baseline).
- [ ] **Step 6 — GCC proof.** Scratch tree outside the repo (D78 keeps
  `cmakebuild` the only in-tree tree): configure with g++, build `QORTest`,
  run the same 13 cases. Green on both frontends. Delete the scratch tree when
  done.
- [ ] **Step 7 — Docs.** The contract-tree updates above, in the same change.
- [ ] **Step 8 — Memory bank.** `now.md` checked off through the session;
  `systemPatterns.md` updated if the `CallContext` storage pattern warrants it;
  optional `docs/agent/DECISIONS.md` entry recording D1–D10 as user-resolved.

## Verification

Build (in-tree, clang — `cmakebuild` is already configured):

```
cmake --build cmakebuild --target QORTest
```

Run from `cmakebuild/test` (tests calibrate relative paths to the executable
location). Green = `[OK](n/n)` plus exit 0; judge by the markers and the exit
code, and capture stderr — the harness exits 0 on some non-assertion paths, so
the markers are the primary signal:

```
./QORTest ParameterInterceptionTestSuite::canInstantiateARegisteredReturnParameter
./QORTest ParameterInterceptionTestSuite::canUseCheckParameterWithNoCheck
./QORTest ParameterInterceptionTestSuite::canUseCheckParameterWithCustomCheck
./QORTest ParameterInterceptionTestSuite::canCheckParameterRelationWithCustomCheck
./QORTest ParameterInterceptionTestSuite::canCheckParameterRelationFails
./QORTest ParameterInterceptionTestSuite::canKeepRelativeCheckScopedToNamedIndex
./QORTest ParameterInterceptionTestSuite::canFailLoudlyOnUnregisteredIndex
./QORTest ParameterInterceptionTestSuite::canRejectInvalidIndexAtRegistration
```

Regression guard (baseline green):

```
./QORTest FunctionContextTestSuite::canInstantiateAFunctionContext
./QORTest FunctionContextTestSuite::canInterrogateFunctionContext
./QORTest CallInterceptorTestSuite::canInstantiateACallInterceptor
./QORTest CallInterceptorTestSuite::canInterceptCalls
./QORTest FunctionContextLockTestSuite::canInstantiateAFunctionContextLock
```

GCC front-end proof (scratch tree, then delete it):

```
cmake -B /tmp/kilo/qorgcc -S . -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_COMPILER=/usr/bin/g++ -DCMAKE_C_COMPILER=/usr/bin/gcc
cmake --build /tmp/kilo/qorgcc --target QORTest
cd /tmp/kilo/qorgcc/test && ./QORTest <case>   # same 13 cases
```

Acceptance: all 13 cases `[OK](1/1)` with exit 0 on clang 18.1.3 and on
GCC 13.3. The two relation cases pass on both frontends — the defect is closed
for real, not for one frontend's habit.

## Out of scope

- `CheckedReturn` / `ReturnRegister` / `returncheck.h` — separate path into
  `m_ReturnValue`, untouched.
- `CallInterceptor` API — unchanged; the flush is invisible to interceptors
  except in ordering (checks first, D6).
- Null-check hardening of `ParamRegister`/`ReturnRegister`
  (`docs/flyers_review.md` §4.5) — pre-existing, separate change.
- Generalising the check protocol (verdicts, context hand-off) — rejected by
  D7; revisit only if a check ever needs more than one level of nesting.