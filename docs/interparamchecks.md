# Inter-parameter checks: scoping

Scope for making `CheckedParam` checks that read *other* parameters reliable, by
indexing parameters explicitly instead of relying on registration order.

## The defect

`LargerThan` in `test/interception/test_parameters.cpp` reads a sibling parameter
out of the call context:

```cpp
ParameterBase& ParamBase = pCallContext->Parameters()[compareIndex];
paramType* pParam = reinterpret_cast<paramType*>(ParamBase.m_p);
```

`CallContext::Parameters()` returns the raw `m_aParameters` array, and the only
thing that puts a parameter into it is `CallContext::OutOfLineRegistration`, which
appends at `m_paramCount++`. So **the index of a parameter is its registration
order**, and registration order is the order in which the caller evaluates the
argument expressions of the call.

Argument evaluation order is unspecified. The standard makes the argument
expressions of a call indeterminately sequenced relative to one another, so there
is nothing to rely on. Measured on this machine (`/tmp/kilo/qorrepro/order.cpp`,
`order2.cpp`, `order3.cpp`):

| Frontend | Order | `doSomethingRelative(7, 3)` puts `a` at |
|---|---|---|
| clang 18.1.3 | left to right | slot 0 |
| GCC 13.3 | right to left | slot 1 |

Both are stable across `-O0`/`-O2`, across indirect calls and across arity, which
is why the defect has stayed hidden. It is a frontend habit, not a guarantee.

Consequence for the existing test: on GCC, `Parameters()[0]` is `b`, so the check
is `7 > 3` and passes. On clang, `Parameters()[0]` is `a` itself, so the check
degenerates to `7 > 7` and `canCheckParameterRelationWithCustomCheck` fails. The
same test cannot pass on both frontends while the index means "registration
order".

## Why calling convention is not the lever

The instinct that this is a calling-convention problem does not hold, and it
matters because it decides whether the fix is detectable at all.

- On x86-64 SysV and AArch64, integer and pointer arguments go in registers
  (`rdi`, `rsi`, `rdx`, `rcx`, `r8`, `r9`). The ABI fixes *where* each argument
  lands, not the order in which the caller evaluates the argument expressions.
  Every function in the test uses the default convention, so there is no
  convention to detect.
- Only 32-bit stack-passing conventions constrain order at all, because the
  caller pushes right to left. On those the order would follow the convention; on
  x64 it would not.
- There is no compile-time or runtime probe. Nothing in the type system, the ABI
  or the frame encodes evaluation order. `__builtin_frame_address(0)` and
  `__builtin_return_address(0)` yield addresses, not evaluation order, and a
  function cannot introspect its own calling-convention attribute from inside
  itself — the convention is known only because the declaration said so.

Storing LTR/RTL on `qor::compiler::Compiler` would therefore record a property
that varies *within* a compiler family (QOR's classes are per family:
`GCC13_3_0`, `RecentClangCompiler`, `MSVC21`), that shifts with inlining, LTO,
argument types and frontend version, and that the language deliberately refuses
to define. It would encode a coincidence and then depend on it.

## The proposed change: an explicit index

```cpp
int doSomethingRelative( CheckedParam<0, int, LargerThan<int, 1>> a, CheckedParam<1, int> b)
```

The parameter declares its own slot, so the check names the parameter it means
rather than whichever one happened to be registered first. This also preserves
the property that motivated the change: in a three-parameter call, `a > b` is not
the same as `a > b && a > c`, and an explicit index keeps them distinct.

Mechanically:

- `CheckedParam<Index, T, Check = NoCheck>` replaces `CheckedParam<T, Check>`.
- `ParamRegister` carries the index and forwards it to `CallContext::Register`.
- `CallContext::Register` and `OutOfLineRegistration` write to
  `m_aParameters[index]` instead of appending at `m_paramCount++`.
- `CallContext::Parameters()` keeps returning the array; its meaning changes from
  "registration order" to "declared index".

## The finding that decides the design: indices alone are not enough

`CheckedParam`'s constructor runs `Check::Check(m_Param)` in its body, that is,
during argument materialisation. A parameter declared at a higher index may not
exist yet when a lower-index parameter's check runs. Indexing fixes *which slot*
the check reads; it does not fix *whether that slot is filled yet*.

Modelled in `/tmp/kilo/qorrepro/slotmodel.cpp` — explicit indices, check still at
construction:

```
clang:  check a=7 vs slot[1]=<UNREGISTERED> -> check did nothing
GCC:    check a=7 vs slot[1]=3 -> PASS
```

So the clang failure survives the index change; it just becomes a silent no-op
instead of a wrong comparison. **Deferring the check is mandatory, not optional.**

Deferring it works. `/tmp/kilo/qorrepro/slotmodel2.cpp` — explicit indices plus a
queued check run once every argument exists:

```
clang:  deferred check a=7 vs slot[1]=3 -> PASS
GCC:    deferred check a=7 vs slot[1]=3 -> PASS
```

## Where the deferred check can run

There is already a hook that fires exactly when every argument temporary has been
constructed: `FunctionContext::Init()` calls
`m_Parent->GetCallContext()->CallMade(this)` as the callee's context registers
with the caller's. Arguments are materialised before the callee body, so by then
the caller's `CallContext` holds every registered parameter, and the argument
temporaries are still alive — which matters, because a deferred check holds a
pointer into one and would dangle if it ran after the call.

Two consequences to design around:

1. **Type erasure.** A queued check needs to invoke `Check::Check` on a
   `CheckedParam<Index, T, Check>` without knowing its types. Either a
   `void (*)(void*)` thunk generated per instantiation, or a virtual on
   `ParameterBase`. The thunk avoids touching the `ParameterBase` layout.

2. **The check no longer sees the context it expects.** Today `LargerThan` builds
   a `FunctionContextLock` and calls `CallContextPtr()`. During argument
   materialisation the innermost context is the caller's, which is where the
   parameters were registered. After deferral the innermost context is the
   callee's, and the callee's `CallContext` is empty. The check must therefore
   read the context that owns the parameters — `ParentCallContextPtr()` for a
   direct call, or, more robustly, hand the owning `CallContext*` to the check.
   Relying on the parent is only correct for one level of nesting, which is the
   same limit the current code already has.

A function with no `qor_pp_fcontext` has no deferral point, so its parameter
checks would never run. Every current use has one; the requirement should be
stated rather than assumed.

## Blast radius

Smaller than it looks. `CheckedParam` appears in only three places, all in
`test/interception/test_parameters.cpp`; `ParamRegister` is used only by
`CheckedParam`; `m_paramCount` is read only by `OutOfLineRegistration`;
`Parameters()` is called only by the test's `LargerThan`. The call-site churn is
three lines. The work is in the machinery and in the deferral.

`CheckedReturn` and `ReturnRegister` are untouched — they register into
`m_ReturnValue`, a separate path that never touches `m_aParameters`.

## Open decisions

- **Collision and overflow.** Two parameters declaring the same index, or an
  index at or beyond `s_maxParams` (10). The current code silently drops on
  overflow; explicit indexing makes a collision possible where none was before,
  so the behaviour needs to be chosen rather than inherited.
  (Replace ParameterBase m_aParameters[s_maxParams]; in src/qor/flyers/interception/callcontext.h with a std::map<int, ParameterBase> m_parameters; )
- **`m_paramCount`.** With explicit slots it stops meaning "how many are
  registered". Either keep it as a high-water mark or drop it and test occupancy
  through `m_p != nullptr`, which is what `LargerThan` already relies on.
  (Drop m_paramCount, m_parameters.size() can be used if required)
- **Backwards compatibility.** Index-first means `CheckedParam<int>` no longer
  compiles. Updating the three call sites is cheaper than carrying a second form.
  (Agreed. All current uses will need updating)
- **`LargerThan`'s second template parameter** now names the *other* parameter's
  index, so its documentation and the test's intent comment need to change with it.
  (Agreed. The indexing needs clear documentation to be usable)
- **Deferral trigger.** `CallContext::CallMade` before it forwards to the
  interceptor, or a new explicit step. Forwarding first would let an interceptor
  observe parameters before their checks have run.
  (Interesting idea to be give the interceptor access to unchecked params but we'll keep the order as it is. Parameter checks run before anything else.)

## Docs to update with the change

`docs/src/qor/flyers/interception/callcontext.md`, and the parameter docs under
`docs/src/qor/flyers/interception/parameters/` — `checkedparam.md`,
`paramregister.md` and `checks/nocheck.md`. `purpose.md` and `status.md` in the
interception folder note the module as stable and awaiting a C++20 review; this
change belongs in that review.

## Verification

The two existing cases must pass on both frontends, and a three-parameter case
should be added to keep `a > b` distinct from `a > b && a > c`. A check that
names an unregistered slot must fail loudly rather than silently do nothing, so
the silent no-op found in the model cannot come back.