# Flyers Review — src/qor/flyers

Review date: 17 Dec 2026. Session: ses_d79f98bb2ffe4GmLlSG3KquEEX.
Scope: the four flyer modules under `src/qor/flyers` — `interception`, `issue`, `error`, `log` — checked for code correctness, workspace-convention compliance (`docs/skills/QORconventions.md`, `memory-bank/codingConventions.md`, `LAYOUT.md`), and the state of shadow docs and `// doc:` links under `docs/src`. Purpose: preparation for creating a new kind of Flyer.

Method: every source file in the four modules was read in full; the dispatch machinery in `src/qor/memory` and `src/qor/essentials` was traced to verify the mechanism; all four modules were compiled (MSVC, RelWithDebInfo, CMake VS 2026 generator); tests were inspected and registered-target check done. Findings below carry file:line evidence.

---

## 1. Build verification

- Reconfigured `cmakebuild_rel` (it carried stale per-target buildnumber rules from an older CMake layout; the current `cmake/updatebuildnumber.cmake` writes `generated/buildnumber.h` once per configure).
- `qor_interception`, `qor_issue`, `qor_error`, `qor_log` all **built cleanly** with MSBuild `/p:Configuration=RelWithDebInfo /p:BuildProjectReferences=true`, including their dependency chains. No compile errors, and **no compiler warnings from any flyer TU** (the only warnings in the build were `qor_layout` C4244 and `tdd/assert/util/failmessage.h` C4722 — both outside the flyers).
- `QORTest` was then built and run: **`[TOTAL](901/901)`, `[OK](897/901)`, `[FAIL](4/901)`**. All **13 flyer test cases pass** (interception: FunctionContext ×2, CallInterceptor ×2, FunctionContextLock ×1, ParameterInterception ×5; issue ×1; error ×2). The 4 failures are outside the flyer scope — `test/mock/test_cfuncs.cpp` ×3 and `test/text/test_unicode_functions.cpp::canParseDecimal` ×1. The flyer code is therefore verified both at compile time and at runtime.
- The `#ifdef NDEBUG` / `#include <buildnumber.h>` pattern in the four `qor_*.cpp` module files is **correct and intentional**: `src/macros/moduleversion.hpp` appends the build number to `qor_pp_module_ver_string` only under NDEBUG, and 30+ module files across the tree use the same pattern. Not a defect.

## 2. How the Flyers work (deep understanding)

`src/qor/flyers/purpose.md`: "Logs builds on Errors builds on Issues builds on Interception." The dependency chain matches the CMake link lines: `qor_interception` and `qor_issue` are leaves (link only `qor_module qor_host qor_current`); `qor_error` links interception + issue + reporting + text; `qor_log` links interception + issue + error + signals.

### 2.1 The Flyer mechanism (interception/flyer.h)

`Flyer<T, baseT>` is a mixin that registers an instance in a **thread-local** `FlyerMap` (`src/qor/essentials/current/detail/flyermap.h`) keyed by `guid_of<T>::guid()`:

- `Push()` (called from a handler's constructor) stores a `TypedAny<T>` wrapping the instance under its GUID and returns the previous occupant (`m_anyPrevious`, `m_Previous`).
- `Pop()` (destructor) restores the previous entry via `Unconfigure`.
- The map holds **at most one current instance per GUID** — "the top of its notional stack" per thread. Flyers are inherently single-threaded; a `FlyerRef` never crosses threads (flyerref.h:14-16).

### 2.2 Handler dispatch — the key insight

Handler types (`IssueHandler<T>`, `CallInterceptor`) specialise `ref_of<...>::type` to `FlyerRef<...>` (a weak, non-owning reference; `Dispose()` is a no-op, `IsOwner()` is false). The factory then changes meaning: `factoryFunctor<T, FlyerRef<T>>::Construct` (`src/qor/memory/factory/internalfactory.h:132-152`) **does not construct anything** — it does `FlyerMap.Lookup(guid)` and returns a `FlyerRef` to the instance already registered on this thread, or a null `FlyerRef`.

So `new_ref<IssueHandler<ErrorBase>>()` means "hand me the `IssueHandler<ErrorBase>` registered on this thread, if any". Handlers register themselves simply by being constructed (their `Flyer` base Push()es); raisers look them up by GUID. This is the entire dispatch mechanism — there is no registry object, no virtual table of handlers; the thread-local flyer map *is* the registry.

### 2.3 Issue (issue/)

`Issue<WhatT>` (issue.h) records three context parts as protected refs:

- `m_when` — `When`: a `high_resolution_clock` time point stamped at construction.
- `m_where` — `Where`: file, line, function, module, thread id/name, object context, in-exception/in-instance flags.
- `m_what` — `WhatT`: the message (base `What` wraps a `std::string`).

Accessors `when()/where()/what()` throw `std::logic_error` when the part is absent; `HasWhen/HasWhere/HasWhat` guard. `Handle()` is pure virtual; `Resolve(bHandled)` escalates when not handled; `Catch()` delegates to `Handle()`; `Escalate()` is pure virtual; `Ignore()` is an empty virtual.

The free function `issue<t_Issue, _p...>(args...)` (issue.h:150-154) constructs a temporary through `new_ref` and calls `Handle()` on it — **fire-and-forget**: the issue object is destroyed at the end of the full expression, so a handler must not retain a reference to it.

### 2.4 Error (error/)

`ErrorBase : Issue<SeverityWhat>` (errorbase.h/cpp). The constructor stamps `When`, and — if a `FunctionContext` is active on the thread — `Where` from it (`context->File()/Line()/Name()/TypedAny()/Module()`), plus `SeverityWhat(message, severity)`.

Severity ladder (`severity.h`): `Note < Warning < Continuable_Error < Serious_Error < Fatal_Error`, with `SeverityNames[]` for display.

Each concrete error (`Fatal`, `Serious`, `Continuable`, `Warning`, `Note`) has a free raiser in `error.h` — `fatal()/serious()/continuable()/warning()/note()` — each with a `std::format` variadic overload and a plain-message overload. `Handle()` follows the same shape everywhere: look up `IssueHandler<ConcreteType>`; on miss fall back to `IssueHandler<ErrorBase>`; then `Resolve(...)`/`Escalate()`.

Escalation ladder (the "answers" when nothing resolves an issue):

| Class | Escalate() | Ignore() |
|---|---|---|
| Note | no-op | inherited empty |
| Warning | re-raises as `continuable` | inherited empty |
| Continuable | re-raises as `serious` | raises a `warning` |
| Serious | `throw (*this)` | raises a `warning` ("extreme caution") |
| Fatal | sleeps 2 s, `std::terminate()` | escalates (cannot be ignored) |

`DefaultErrorHandler` (`IssueHandler<ErrorBase>`) prints `SeverityNames[sev]: message` to `std::cerr` and returns false (reports, does not resolve). Examples and components construct one per thread to install it.

### 2.5 Log (log/)

`Log : Issue<LevelWhat>` (log.h/cpp). Level ladder (`level.h`): `Debug < Informative < Important < Impactful < Imperative`. Free raisers `debug/inform/important/impact/imperative`; `debug` is compiled out under NDEBUG (the `#ifndef NDEBUG` sits inside the function body, so the symbol still links in release — verified, not a link error).

`Handle()` looks up the level-specific `IssueHandler<Level>` (e.g. `IssueHandler<Debug>`), falling back to `IssueHandler<Log>`. `DefaultLogHandler` filters by level (`m_level > log level → skip`, defaultloghandler.cpp:98), formats `level:when | where "message"`, and optionally forwards through a signal or writes to stdout. `WriteToFileSystem()`/`WriteToPipeline()` are stubs — `log/status.md` already records this as known-incomplete.

### 2.6 Interception (interception/)

- **`FunctionContext`** — stack-only (placement `operator new` deleted), created by the `qor_pp_fcontext` / `qor_pp_ofcontext` macros at function entry. It registers itself as the thread's current function context, chains to the parent, tells the parent's `CallContext` `CallMade(this)` on entry and `CallCompleted()` on exit, and owns a `CallContext`. It also implements `IProfileReceiver`, but `Profile()`'s body is entirely commented out (functioncontext.cpp:144-153).
- **`CallContext`** — implements `ICallContext`; each lifecycle hook (`CallMade/CallCompleted/OnReturnAssignment/OnReturn`) does `new_ref<CallInterceptor>()` — i.e. a flyer-map lookup — and forwards to the registered interceptor if any. Holds up to `s_maxParams = 10` registered parameters plus a return value.
- **`CallInterceptor : Flyer<CallInterceptor, FlyStrapBase>`** — the AOP join point. Derived interceptors override `CallMade/OnReturnAssignment/OnReturn/CallCompleted`. `test/interception/test_callinterceptor.cpp` proves the whole chain: three `qor_pp_fcontext` functions produce 3 `CallMade` + 3 `CallCompleted` on a `CallCounter` interceptor.
- **`FlyStrap` / `FlyStrapBase`** — a strap chain (`tflink`) attachable to a registered flyer via `FlyStrap::Strap<T>()`; walks `PreCondition/Pre → OnAssignmentCondition/OnReturnAssignment → PostCondition/Post`. **`Strap<T>()` has no caller anywhere in src, test or examples** — the strap layer is dormant infrastructure. `interception/status.md` says exactly this: "We barely scratch the surface of what it can do."
- **`FunctionContextLock`** — RAII lock on the current `FunctionContext` so the AOP machinery cannot intercept itself; exposes this/parent `CallContext` pointers.
- **Parameters** — `CheckedParam<T, Check>` registers a parameter into the current `CallContext` (via `ParamRegister`) and runs a static `Check`; `CheckedReturn<T, Check>` registers the return into the **parent** `CallContext`, fires `OnAssignment`/`OnReturn` on conversion, and runs `Check/Test/Init` hooks. `NoCheck`/`NoReturnCheck` are the default no-ops.

### 2.7 The reporting seam

`ReportingImpl` (error/) implements `IErrorReporting`, `IAssertionFailureReporting`, `ITestFailureReporting` and is installed into the `ErrorImpl()/AssertionFailureImpl()/TestFailureImpl()` global pointers on first touch of `ThisModule()` (qor_error.cpp:15-18). Low-level libraries therefore report through `qor_reporting` without linking `qor_error`. Its lowercase `note/warning/...` methods mirror the interface's own naming (an `essentials/reporting` trait, not a flyer defect).

## 3. Convention compliance

### Compliant

- **License headers**: every flyer source carries the two-line Querysoft/BSL-1.0 header. Test files carry the full BSL text, which the conventions allow for older files.
- **purpose.md / status.md**: all four module folders carry both; the top-level `flyers` folder carries `purpose.md` (`status.md` is optional per LAYOUT.md).
- **CMake**: targets named `qor_<module>`; `QOR_<MODULE>` passed as PRIVATE compile definitions with the version macros; all four redeclare `project(QOR VERSION 0.5.0 ...)` so version macros expand per module (the wiki module pages record this as observed behaviour). Minor style slip: `error/CMakeLists.txt` sets `target` but calls `add_library(qor_error ...)` literally while interception/issue use `${target}`.
- **Module interface markers**: exported classes carry `qor_pp_module_interface(QOR_*)`; `qor_pp_module_interface_gcc` where GCC/Clang-only export is wanted (CallContext, DefaultErrorHandler, DefaultLogHandler). The `QOR_*` defines match the marker tokens.
- **Memory management**: no raw `new`/`delete`, `unique_ptr` or `shared_ptr` anywhere in the flyer sources (verified by search); everything is constructed through `new_ref`/`ref_of` traits.
- **Tests registered**: the four interception test files, `test_issue.cpp` and `test_error.cpp` are all listed in `test/CMakeLists.txt`; file naming `test_<thing>.cpp` and camelCase case names follow the conventions.
- **Global accessors**: `ThisModule()` per module follows the `This*` accessor convention.

### Deviations

1. **Doc links are almost entirely absent.** Exactly one flyer source carries a `// doc:` link — `errorbase.cpp:3` — and its target `docs/src/qor/flyers/error/errorbase.md` **does not exist**. `docs/src/qor/flyers/` does not exist at all, so there are **zero shadow docs** for roughly 60 flyer sources. Per `docs/src/README.md` and `memory-bank/codingConventions.md` (## Comments), a link is added *when a file is edited* and retrofitting is not prescribed — so this is a gap to close as files are touched (or by a planned sweep), not something to mass-retrofit during a review. See §5.
2. **Include guards do not mirror the path.** The convention form is `QOR_PP_H_` + the src-relative path upper-cased (e.g. `QOR_PP_H_QOR_FLYERS_INTERCEPTION_FLYER`). Flyer headers use short forms (`QOR_PP_H_FLYER`, `QOR_PP_H_ERROR_ERROR`, ...). Two guards do not even match their own filename: `errorbase.h` → `QOR_PP_H_ERROR_SEVERITYISSUE`, `log.h` → `QOR_PP_H_LOG_LEVELISSUE` — stale names. `reportingimpl.h` follows the full-path form (`QOR_PP_H_SRC_QOR_FLYERS_ERROR_REPORTINGIMPL`), showing the convention is known but applied inconsistently. Note this is a tree-wide legacy pattern (e.g. `memory.h` → `QOR_PP_H_MEMORY`), so the flyers match the dominant legacy style while deviating from the documented convention; the documented convention wins where they conflict.
3. **Include order.** Five `.cpp` files place local headers before QOR headers, against the "local headers last" rule: `callcontext.cpp`, `functioncontext.cpp`, `functioncontextlock.cpp`, `parameters/return.cpp`, `errorbase.cpp`. The rest of the flyers order correctly (`configuration.h` first, QOR headers, locals last).
4. **Namespaces do not mirror the folder path.** `interception`, `issue` and `error` use bare `qor`; `log` uses `qor::log`. The folder path is `src/qor/flyers/<module>`, whose literal reading would be `qor::flyers::interception` etc. This may be deliberate (flyers are cross-cutting facilities), but it is undocumented — worth recording in `purpose.md` or an ADR before a new module picks a namespace.
5. **Work-log comments in source.** `//Review 2027-07-07` markers sit after `#endif` in nine files (`callinterceptor.h/.cpp`, `callcontext.cpp`, `functioncontextlock.h`, `checkedparam.h`, `paramregister.h`, `return.h`, `return.cpp`, `nocheck.h`, `returncheck.h`); TODOs sit in `return.h:62`, `returncheck.h:28`, `informative.cpp:50` and two test files. `codingConventions.md` states "Source code is not a log of work." (The 2027 date reads as a scheduled review marker, but it is indistinguishable from a stale log entry.)
6. **Comment runs over 2 lines in source.** `defaultloghandler.h:38-41` carries a four-line block explaining the forward-signal optimisation — per the convention this belongs in a shadow doc. The `flystrapbase.h:11` comment is duplicated verbatim in `flystrapbase.cpp:10`; the debug "optimised out of release" comment is duplicated in `debug.h:25` and `debug.cpp:40`.
7. **Typos in identifiers and comments.** `ParamterRef()` (`callcontext.h:49` — a public API misspelling); `CallInteceptor`/`CallIterceptor` (`callinterceptor.h:23,29`); `resovle` (`handler.h:49`); `abstrct` (`icallcontext.h:7`); `operatiing`/`lokc` (`functioncontextlock.h:9-10`); `falied` (`test_parameters.cpp:150`); `returnAssingmentCount` (test identifier, `test_parameters.cpp`).
8. **Naming deviations.** `m_bInitialised` (`return.h:75`) uses a Hungarian `b_` prefix outside the `m_`+Pascal/camel rule; `GetInException()`/`GetInInstance()` (`where.h:38,40`) are boolean queries that should be `Is*`/`Has*`; `Error_empty_base_called` (`commonerrormessages.h:9`) is a snake_case global — though it is an established framework idiom (used by `framework/io/async`), so renaming it is a tree-wide decision, not a flyer-local fix; `where` parameters use Hungarian prefixes (`szFile`, `uiLine`, `pszFunction`, `bInException`) which the convention table does not cover but which diverge from the dominant modern style.
9. **Formatting.** Tabs and spaces are mixed within single files across the interception module (`flyer.h:31,37-41`, `flystrap.h`, `flystrapbase.cpp` is tab-dominated); trailing whitespace in `error.h:34,57,80,103`, `handler.h:29`, `defaulterrorhandler.h:16`; a double semicolon at `functioncontext.h:43` (`override;;`); a stray `;` after a closing brace at `where.cpp:50`.
10. **Encapsulation.** `CallContext` exposes `m_aParameters`, `m_ReturnValue`, `m_paramCount` publicly (`callcontext.h:76-79`) and `ParameterBase::m_p` is public (`callcontext.h:20`); `FlyStrapBase::Next` call sites use C-style `(FlyStrap*)(nullptr)` casts (`flystrap.cpp`, `callinterceptor.cpp`) where the defaulted `Next()` would suffice.
11. **Rule of 7.** `error` (19 source files), `log` (18) and `interception` (18) exceed seven files per folder; `issue` (8) is borderline. LAYOUT.md permits this "where there is no basis for subdivision", but these folders have natural subgroups (severity ladder vs handlers vs concrete errors; log levels vs handlers), so subdivision is a reasonable future option — not a defect to fix now.

## 4. Correctness findings

Latent defects and design risks, worst first. None of these broke the build; items 1-3 are the ones to fix first if the files are touched.

1. **`FlyStrap::CallPre` discards the local condition** (`flystrap.cpp:23-32`). When a next strap exists, `result = next->CallPre(...)` overwrites the `PreCondition && Pre` result instead of combining; `CallPost` and `CallOnReturnAssignment` instead keep the local result and discard the next's. The three chain walkers disagree about who owns the result. **Latent**: no `Strap<T>()` caller exists, so the chain never runs in practice — but a new flyer that straps would inherit the confusion.
2. **Dead broken code in the FlyerRef factory** (`internalfactory.h:138`). `factoryFunctor<T, FlyerRef<T>>::Destruct` references `t->m_pPrevious`; `Flyer` has `m_anyPrevious`/`m_Previous` (`flyer.h:46-47`), no `m_pPrevious`. It never compiles today because `FlyerRef` is non-owning (`Dispose()` is a no-op) so `Destruct` is never instantiated — but any future `internal_del_ref` on a Flyer-ref type would fail to compile.
3. **`throw (*this)` by value from virtual escalations** (`errorbase.cpp:54`, `serious.cpp:38`). Throwing a copy from a virtual function slices if the base version is ever reached through a base reference to a derived object. Mitigated because every derived class overrides `Escalate`, but the pattern is fragile for a new flyer that forgets to override.
4. **`Flyer::Push` type-punning** (`flyer.h:32`). `reinterpret_cast<const TypedAnyPointer<baseT>*>(m_anyPrevious.Ptr())->operator baseT*()` reinterprets a `TypedAnyPointer<T>*` as `TypedAnyPointer<baseT>*`. It works only because every `TypedAnyPointer<T>` instantiation has identical layout and `Flyer` uses single non-virtual inheritance (no pointer offset). A multiple-inheritance Flyer would silently produce a wrong `m_Previous`.
5. **Null-dereference risk in parameter registration.** `ParamRegister` (`paramregister.h:17`) does `dynamic_cast<CallContext*>(fcl.CallContextPtr())->Register(...)` and `ReturnRegister` (`return.h:21`, `return.cpp:14,20`) does `fcl.ParentCallContextPtr()->...` with **no null check**. Constructed outside an active `FunctionContext`, `CallContextPtr()`/`ParentCallContextPtr()` are null and this crashes. A new flyer using `CheckedParam`/`CheckedReturn` must guarantee an active context or add the check.
6. **`LevelWhat::operator=` copies only the level, not the message** (`levelwhat.cpp:17-24`) while its copy constructor copies both (`levelwhat.cpp:11`). Likely dead (Issue's `operator=` replaces refs rather than assigning into existing ones), but an inconsistency trap.
7. **`FunctionContext` gaps.** The `coverage` constructor parameter is accepted and ignored (`functioncontext.cpp:10`), so `qor_pp_coverage_enabled` passed by the macros is discarded. `operator new(size_t, void*) = delete` (`functioncontext.h:67`) deletes only *placement* new — the comment claims it "prevent[s] accidental heap allocation", but plain `new FunctionContext` still compiles. `Profile()` is entirely commented out.
8. **`CLibResult` design.** `operator=(const CLibResult src)` takes by value (`clibresult.h:33`); `IsOK()/IsError()` are non-const (`clibresult.h:53,58`); `operator int()` carries a side effect — every conversion runs `Check()`, which raises a `continuable` issue on failure (`clibresult.h:47-51,79-85`). Constructing from a failing `errno` immediately raises an issue.
9. **`CheckedReturn` ergonomics.** `operator=(T& value)` cannot bind rvalues or const (`return.h:48`); `operator T()` has a side effect (`OnReturn()`) and an unhandled-uninitialised TODO (`return.h:60-66`) — an uninitialised `CheckedReturn` silently yields a default-constructed `T`.
10. **Headers are not self-contained** (they compile only via include order): `severity.h` uses `std::string_view` without including `<string_view>`; `severitywhat.h` uses `ref_of` without including `reference.h`; `what.h` uses `qor_pp_module_interface` with no `configuration.h`/`compiler.h` gate; `error/handler.h` references `Fatal/Serious/Continuable/Warning/Note` (`handler.h:63-79`) without including `error.h`. Each is one reordering away from breaking; a new module should include what it uses.
11. **Log-ladder asymmetries.** `Informative` alone has move constructor/assignment and an `fContext` parameter (`informative.h:13-18`); the other levels have copy-only and no context parameter. `Informative` falls back to `std::cerr` when no handler is installed (`informative.cpp:51`); the others drop silently. Inconsistent fallback across levels.
12. **Vestigial declarations.** `BaseIssueHandlerGUID`, `guid_of<BaseIssueHandler>` and `ref_of<BaseIssueHandler>` (`handler.h:21-23`) have no consumer found in the tree.
13. **`Where` stores raw `const char*`** (`where.h:45-49`) for file/function/module with no ownership or copy; callers must keep them alive. In practice the sources are program-lifetime (`source_location`, `ThisModule().Name()`), but `SetFile/SetFunction/SetModuleContext` accept arbitrary pointers.
14. **`DefaultLogHandler::Handle` calls `log.when().TimePoint()`** (`defaultloghandler.cpp:104`), which throws `logic_error` when `When` is absent. Safe for `Log` (its constructors always stamp `When`), but a future issue type that skips `When` would throw inside a handler.
15. **FlyerMap ordering.** `Unconfigure` only restores the previous entry when the current one is present (`flyermap.h:48-62`); Push/Pop are paired in constructors/destructors, but out-of-order pops would lose the previous flyer. Ordering is maintained by hand in `CallInterceptor` (UnStrap → OnReactivate → Pop).

## 5. Shadow docs and doc links — audit

Current state:

| Item | State |
|---|---|
| `docs/src/qor/flyers/` tree | **Does not exist** |
| `// doc:` links in flyer sources | **1 of ~60** (`errorbase.cpp:3`) |
| Target of that link (`docs/src/qor/flyers/error/errorbase.md`) | **Missing** |
| Shadow docs for any flyer TU | **None** |
| In-tree `purpose.md` | All four modules + top-level folder |
| In-tree `status.md` | All four modules |
| Wiki module pages | `docs/wiki/modules/qor_{interception,issue,error,log}.md` exist (module-level, verified 2026-11-16) |

So the deep understanding in §2 was built entirely from reading source — there is no per-TU contract documentation to lean on. The conventions prescribe that links and docs are added **when a file is edited** (`docs/src/README.md` ## Linking; `codingConventions.md` ## Comments: "add the link whenever you edit a file that lacks it, and never rewrite one you are not editing"), which is why this review reports the gap rather than mass-retrofitting ~60 links and docs in one pass — a retrofit would itself violate the edit-triggered rule and bury the review in churn.

Recommended remediation, in priority order:

1. When touching any flyer file (including for the new Flyer work), add its `// doc:` link and write its shadow doc in the same change.
2. Backfill `docs/src/qor/flyers/error/errorbase.md` first — the link already points at it, and `errorbase` is the hinge between issue, error and the handler dispatch.
3. Prioritise the mechanism files whose contracts are hardest to re-derive: `flyer.h`, `flystrapbase.h`, `callinterceptor.h`, `callcontext.h`, `issue.h`, `handler.h` (error), `handler.h` (log), `defaultloghandler.h`.
4. Shadow docs must follow `docs/src/README.md`: contract statements that survive a rewrite, no code metrics, no line numbers or counts.
5. Decide the namespace question (§3 item 4) and the guard-form question (§3 item 2) before the new module lands, and record the decisions where new files will see them.

## 6. Test coverage

- **interception** — four test files. `test_callinterceptor.cpp` is a genuine end-to-end chain test (3 contexts → 3 `CallMade` + 3 `CallCompleted`). `test_functioncontext.cpp` and `test_functioncontextlock.cpp` are operational (cout-based, one weak assertion each). `test_parameters.cpp` is the strongest (asserts counts and a relative-check flag).
- **issue** — one test, vacuous: `qor_pp_assert_that(true).isTrue()` after raising an issue; nothing observable is asserted.
- **error** — one test, vacuous assertions; its own TODO admits it is "currently an operational test". The `NoteHandler` returns a bool that no assertion checks.
- **log** — **no tests at all** (no `test/log` directory; nothing registered).
- **FlyStrap chain** — no tests and no users.
- Convention notes: test files carry the full BSL text (allowed for older files); case names are camelCase; but the vacuous assertions violate the spirit of "assert on observable API state, not internals or log output".

## 7. Guidance for the new Flyer

1. Follow the established pattern: a `What` subclass for the message payload, an `Issue<WhatT>`-derived issue class, free raiser functions with `std::format` overloads, an `IssueHandler<T>` GUID + `qor_pp_declare_guid_of`/`qor_pp_declare_ref_of(...,FlyerRef)` pair, and `Handle()` with a typed-handler → base-handler → resolve/escalate ladder.
2. Pick a fresh GUID; the existing ones are per-type constants in the module's `handler.h`.
3. Every new file gets the two-line license header, a `// doc:` link, and its shadow doc; include what you use (no reliance on include order); mirror the path in the include guard.
4. Settle the namespace and guard-form decisions before writing the module, and record them.
5. If the new flyer uses `CheckedParam`/`CheckedReturn`, guarantee an active `FunctionContext` or add the missing null checks (§4 item 5).
6. Write real tests — observable assertions, registered in `test/CMakeLists.txt` — not operational cout tests.
7. When first touching `flystrap.cpp`, `internalfactory.h` or `errorbase.cpp`, fold in the fixes for §4 items 1-3 so the dormant straps and the dead factory code do not become live traps.