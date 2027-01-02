# Review of src/qor/memory

Reviewed 2 Jan 2027 against the tree as it stands. Scope: `src/qor/memory/**` (memory.h,
allocators, sources, instance, factory, reference, thread heaps, injection), cross-read
against `docs/src/qor/memory/**`, the subfolder `status.md` files and actual usage of the
module across `src/` and `test/`. Findings marked **[verified]** were confirmed by
compiling a minimal reproduction with g++ 13 / C++20 in this environment.

The layering itself is sound in concept: `source_of` (raw memory) → `allocator_of`
(chunk layout) → `instancer_of` (fresh / recycled / singleton) → `factory_of`
(construction) → references (RAII ownership), with std-bridge and DI on top. The
problems below are concentrated in the std bridge, the small-object heap arithmetic,
template edge cases, and the absence of a coherent failure policy.

---

## 1. Correctness / safety issues

### 1.1 The std-bridge is broken end to end (dead, but wrong if revived)

`make_qor_unique` allocates through `allocator_of<T>::type::Allocate`, which prepends an
`Info`/`dbgInfo` header (stdallocator.h:82), but `qor_std_deleter` releases through
`source_of<T>::type::Free` on the **object pointer itself** (stddeleter.h:24), i.e. past
the header. `DefaultSource::Free` does `delete[]` on an interior pointer (defaultsource.h:24)
— undefined behaviour and heap corruption for any use. The array path is worse:
`make_qor_unique<T[]>(n)` takes raw `source_of` memory of `n * sizeof(T)` bytes with
**no element construction at all** (stdallocator.h:90), and the array deleter frees with
`sizeof(_Uty)` rather than the allocated size (stddeleter.h:39) — the wrong size for any
size-classed source (FastSource/SmallObjectSource route by byte count).

`qor_std_allocator::allocate` passes the element count wrongly:
`Allocate(sizeof(_Ty), _Count)` (stdallocator.h:54) constructs `sizeof(_Ty)` elements, each
constructed with `_Count` as its constructor argument. A `std::vector<int>` asking for
`allocate(10)` gets 4 ints each initialised to 10.

`qor_std_allocator` also only compiles on the MSVC STL: `_STL_ASSERT`, `_HAS_CXX23`,
`_NODISCARD_RAW_PTR_ALLOC`, `_CRT_GUARDOVERFLOW` (stdallocator.h:44, 59-63) are MSVC
internals, and `std::allocation_result` is C++23. On libstdc++/libc++ this header is
uncompilable.

Current usage is nil outside comments (rculist.h:45, pendingslot.h, do_signal.h all carry
it commented out), so the whole of stdallocator.h/stddeleter.h is dead code — and dead in
a broken state. Either fix the bridge (allocate and free through the same layer) or delete
the files; the memory purpose.md documents this bridge as a feature, which the code does
not deliver.

### 1.2 SmallObjectPage overflows its allocation on the last slot of a word

`SmallObjectPage::Allocate` offsets items by `m_memory + sizeof(int*) + mapWord*(64*unitSize)
+ bitIndex*unitSize` (smallobjectpage.cpp:50), so the last slot's data ends 8 bytes beyond
the memory region, while the region is sized `mapBytes * 8 * unitSize` with no allowance
for that leading `sizeof(int*)` (smallobjectpage.cpp:16). Filling the final slot of the
final word writes 8 bytes past the `FastHeap` block — silent heap corruption. The free path
happens to compute the right bit index (the +8 cancels in the integer division), which is
exactly the kind of accidental agreement that hides this. **[verified by arithmetic on the
two formulas; a test that fills slot 64 of a 1-word page would expose it]**

### 1.3 Include-guard collision across three instance headers

`singleton.h:6`, `pool.h:6` and `threadsingleton.h:6` all use
`QOR_PP_H_INSTANCE_SINGLETON`. Including any two of them in one translation unit silently
skips the second file in its entirety. Today nothing includes two at once, but this is a
loaded gun; `pool.h` and `threadsingleton.h` should get their own guards.

### 1.4 TypeRegEntryWithParams cannot be instantiated without parameters

With an empty `_p...` pack, `Construct(size_t count, _p... p1)` collapses to
`Construct(size_t)` and clashes with the defaulted `Construct(size_t count = 1)`
(typeregentry.h:67-75). **[verified — GCC 13 rejects the overload pair at instantiation of
`TypeRegEntryWithParams<T>`]**. The default template arguments (`I = T`, empty pack) make
the most obvious usage the one that fails to compile.

### 1.5 SharedRef::As is dead code that returns the wrong type

`SharedRef::As<D>()` (sharedref.h:225-233) runs a `dynamic_cast` comparison whose both
branches return `(const SharedRef<D>*)(this)` — the check has no effect, and the returned
pointer reinterprets `SharedRef<R>` storage as `SharedRef<D>`. `Ref::AsRef` (ref.h:261-269)
builds a `Ref<TDerived>` around it. It only behaves if `SharedRef<D>` and `SharedRef<R>`
happen to have identical layouts — which fails the moment `sync_of<D>` differs from
`sync_of<R>` (different mutex sizes). Either return the properly-typed control block or
remove `As` and make `AsRef` a plain `dynamic_cast` on the object.

### 1.6 SharedRef::Configure releases with one type and allocates with another

`Configure<TDerived>` frees the old object via `instancer_of<R>::Release<R>(m_p, 1)` but
allocates the new one via `allocator_of<TDerived>::Allocate(1)` (sharedref.h:156-194). The
deleter installed by `SetDeleter` later releases the TDerived object through
`internal_del_ref<R>` — wrong destructor and wrong chunk size for a pooled or debug
allocator, and pool corruption if `R` is pooled. `Ref::Configure()` additionally has no
null check on `m_p` (ref.h:295-299) — a null `Ref` dereferences.

### 1.7 Alignment is not handled anywhere in the fast paths

- `ReleaseAllocator::RawAllocate` / `DebugAllocator::RawAllocate` place `T` at
  `base + sizeof(Info)` — 24 bytes (release) or 40 bytes (debug, `dbgInfo` = 8+8+4+pad+8+8)
  — on memory from `new byte[]` (releaseallocator.h:29-42, debugallocator.h:36-51,
  defaultsource.h:19). With the 16-byte alignment glibc happens to give, `T` starts at an
  8-aligned address: any `alignas(16)` type, vector type or `long double` is misaligned →
  UB. The standard only guarantees alignment suitable for `byte`.
- `StackPage::Allocate` bump-allocates with an 8-byte back-pointer and **no padding**
  (stackpage.cpp:29-40): after any allocation whose size is not a multiple of 8, every
  following block is misaligned even for plain pointer members.
- `SmallObjectPage` packs slots at `unitSize = 8 + requested` with the same absence of
  alignment padding (smallobjectpage.cpp:50).

Nothing in the layer takes `alignof(T)` into account, and `memory.md` explicitly disclaims
source/allocator compatibility checking. At minimum the allocators should round
`sizeof(Info)` up to `max(alignof(Info), alignof(T))` and StackPage should align each bump.

### 1.8 FastHeap has a hard size ceiling and no large-block fallback

`FastHeap::Bucket` (fastheap.cpp:82-99) serves a request only while
`byteCount * 7 <= pageUnits * 64K`; with 8 root buckets (pageUnits 1..128) the ceiling is
about 1.14 MB. Above it `Allocate` returns `nullptr` (documented in fastheap.md) — but
`SmallObjectHeap` defers everything over 64 KB to FastHeap (smallobjectheap.cpp:52-55), so
a 2 MB allocation through `SmallObjectSource` silently returns null, and the `SharedRef`
constructor then throws `std::logic_error("Cannot make an instance of an abstract type.")`
(sharedref.h:71) — a misleading message for an OOM. There is no fallback to ThreadHeap or
DefaultSource for large blocks. The `* 7` margin itself is unexplained and unnecessary:
bucket page capacity already grows geometrically, so a freshly initialised page can hold
any block the bucket selection admits.

### 1.9 FastBucket's OOM fallback frees through the wrong header

`FastBucket::Allocate` falls back to `new_ref<ThreadHeap>()->Allocate(byteCount)` when the
page path fails (fastbucket.cpp:74-78), but `FastBucket::Free` always interprets the 8
bytes before the block as a `StackPage*` back-pointer (fastbucket.cpp:90). Memory that
came from ThreadHeap has no such header, so freeing it reads garbage and either throws or
corrupts. Latent (OOM-only) but real.

### 1.10 SmallObjectPage::Free does not check the in-use bit

`SmallObjectPage::Free` clears the map bit unconditionally once the address is in range
(smallobjectpage.cpp:82-101); `IsInUse` exists but is never consulted on the free path. A
double free silently underflows `SmallObjectBucket::m_allocCount` (size_t) and the heap's
`m_totalAlloc`, after which `IsEmpty()` never becomes true and the bucket/page is never
recycled. The address-range check also underflows if `byteCount` exceeds the page
(stackpage.cpp:47 `m_ToS - byteCount`), and the debug-build `memset` then poisons an
arbitrary address.

### 1.11 SharedRef lifecycle fragilities

- The deleter is a `std::function` member that frees `this` **while being invoked**
  (sharedref.h:211-217): the function object is destroyed during its own call — UB per
  [function.invocation] even though it works in practice. It also heap-allocates per
  SharedRef, which is heavy for a framework pitched at fast allocation.
- `~SharedRef` throws `std::logic_error` when `m_p != nullptr` (sharedref.h:114-120).
  Throwing from a destructor during stack unwinding is `std::terminate`.
- `SharedRef` is `final` yet has a `virtual` destructor — a vtable and indirection for no
  benefit.
- `Attach` resets `m_RefCount = 0` (sharedref.h:241), clobbering any existing count on the
  control block; singleton.h:95 relies on `Attach` for re-initialisation.
- `AddRef` (sharedref.h:127-130) has no protection against racing a final `Release`: a
  concurrent `Ref` copy can increment a control block that is being freed. std's weak-count
  mechanism exists precisely for this; there is no equivalent here.
- A second `Release` past zero wraps `unsigned long` to ULONG_MAX and the object leaks
  silently — no underflow guard.
- `SharedRef(R* pr)` is a public ownership-taking constructor (sharedref.h:74-77): any raw
  pointer (e.g. from `new`) can be wrapped and later released through the instancer/
  allocator, which will free it with the wrong deallocator.

### 1.12 Ref issues

- Move assignment (ref.h:120-132) copies and AddRefs but leaves the source non-null —
  unlike the move constructor (ref.h:100-104) which nulls it. Move semantics are
  inconsistent; the moved-from object still owns a reference.
- `Access`/`Unlocked` (ref.h:25-80) hold `const Ref&` members with implicit copy
  constructors: copying one double-locks/unlocks, and both dangle if the `Ref` outlives
  them. They should be non-copyable (and ideally movable).
- `operator ==` compares control-block identity, not object identity (ref.h:135-138) — the
  comment "refer to the same object" is misleading; two Refs over the same object through
  different SharedRef's compare unequal. No `operator !=`, no comparison to `nullptr`.
- The implicit conversion cascade — `operator T*`, `operator const T&`, and the templated
  `operator Ref<D>()` (ref.h:140-160, 198-211) — makes overload resolution fragile and
  enables silent downcasts. `const_cast<const T&>` at ref.h:210 is pointless.
- `Clone()` (ref.h:271-278) returns another reference to the *same* object, not a clone —
  the name misleads.
- The debug lock checks throw `std::logic_error` from `operator->`/`operator T*`
  (ref.h:153-158, 189-194): throwing from dereference operators in debug builds turns
  every unlocked access into a potential terminate-in-noexcept-context.

### 1.13 The qor_shared / qor_unlocked macros

`#define qor_shared )(` and `#define qor_unlocked ).Unlock()(` (sharedref.h:10-11) are
paren-rewriting macros. They are balanced at call sites (`f(qor_shared)` → `f()()`, and
`Access::operator()`/`Unlocked::operator()` exist to receive the reopened paren), so the
~30 framework call sites do compile — but the construction is unreadable, breaks tooling,
pollutes the global macro namespace, and encodes confusing lock choreography: `Access`
acquires, `Unlocked` releases on construction and **re-acquires on destruction**, so
`x(qor_unlocked).Chain()` actually runs `Chain()` while the reference is *locked* again
between the two temporary destructors. Whether that matches intent is impossible to tell
by inspection. A named accessor (`x.locked()`, `x.shared()`) would say the same thing
without the trickery.

### 1.14 Singleton instancer

- `Redirect<D>()` stores `reinterpret_cast<SingletonInstanceHolder<T>*>(&holder)` where
  `holder` is a `SingletonInstanceHolder<D>` (singleton.h:151-157). Type-punning between
  unrelated templates is UB, and if `ref_of<D>` differs from `ref_of<T>` the derived
  `Instance()` does not override the base signature — the base runs against the wrong
  holder. `redirected` is atomic but `redirect` is a plain pointer written without the
  mutex (race with concurrent `Instance()`).
- `AutoRedirect` sets `redirected = true` without setting `initialised`, and the destructor
  skips `Dispose()` whenever `redirected` is set (singleton.h:38-60) — an injected
  instance is then released only at static destruction, in unspecified order.
- `Release()` force-frees the object through the factory while control blocks may still
  exist (singleton.h:133-149); the reentrancy (holder destructor → Dispose → deleter →
  instancer Release → holder) works only by careful ordering.
- The unnamed `size_t` parameter of the holder's variadic `Instance` (singleton.h:102) is
  shadowed by the static member `count = 1` (singleton.h:168) — the caller's count is
  silently ignored.

### 1.15 Thread-singleton instancer

`ThreadInstanceHolder` has no re-attach branch when `theRef` is null while
`initialised` is true (threadsingleton.h:39-58) — unlike `SingletonInstanceHolder`, which
has the `theRef.IsNull() → Attach` case. `Release()` (threadsingleton.h:60-67) destructs
through `theRef` without resetting it, relying on the Dispose/assignment ordering to
avoid a double free — fragile reentrancy, and the holder's state (`theRef`, `initialised`)
is public.

### 1.16 Pool instancer

- Pool exhaustion returns a **null Ref silently** (pool.h:57-62, TODO acknowledged in
  instance/status.md); callers of `new_ref` get a null reference with no diagnostic.
- Accounting: the free-list path ignores the requested `count` (pool.h:72-78), the fresh
  path does `m_instanceCount += count` which can exceed `maxCount` (pool.h:84), and
  `Drain()` zeroes `m_instanceCount` while in-use instances still exist (pool.h:112-121),
  after which the pool over-allocates.
- `~PoolInstanceHolder` drains only the free list (pool.h:34-38); in-use objects are
  destroyed later by their Refs at static-destruction time — order-dependent.
- Pooled types must expose `Inflate()`/`Deflate()` (pool.h:77, 98) — an implicit,
  unenforced contract (only `async::Context` has them); nothing static_asserts it.

### 1.17 OOM handling is absent or misleading throughout

- `SmallObjectPage` ctor: no null check after `FastHeap::Allocate`, then `memset(nullptr)`
  (smallobjectpage.cpp:17-18).
- `SmallObjectBucket::Allocate`: placement-news a page into a possibly-null FastHeap
  pointer (smallobjectbucket.cpp:55).
- `SmallObjectHeap::Allocate` throws `memoryexception` on bucket failure
  (smallobjectheap.cpp:72) while FastHeap returns null for the same condition — two
  different failure contracts in one layer.
- `SharedRef`'s null-allocation message claims an abstract type (sharedref.h:71, 98).
- The allocators do no `count * sizeof(T)` overflow check (releaseallocator.h:31,
  debugallocator.h:38).

### 1.18 Exception policy is inconsistent and partly hostile

- `DebugAllocator::Free`/`ReleaseAllocator::Free` throw on corrupted headers
  (debugallocator.h:89-92, releaseallocator.h:80-83) — from `Free`, which `qor_std_deleter::
  operator()` calls under `noexcept` (stddeleter.h:21): a throw there is `std::terminate`.
  Throwing from a free during unwinding is likewise terminate.
- `FastHeap::Free`, `FastBucket::Free`, `SmallObjectBucket::Free` throw `memoryexception`
  on unknown frees; `FastHeap::Free`'s own else-branch (fastheap.cpp:71-74) is near-dead
  because the bucket already threw.
- `memoryexception` derives from `std::logic_error` (memoryexception.h:13) even for
  resource conditions; `std::bad_alloc` or a dedicated type would be more honest.
  exceptions/status.md itself says exceptions "may go away or become conditional" — until
  that lands, the layer needs one stated policy (null vs throw vs report).

(Note: the `{0:p}` presentation specs in the memoryexception messages **are** valid C++20
— verified against GCC 13; not an issue.)

### 1.19 Injection layer

- `guid_of<T>` defaults to `&null_guid` (typeidentity.h:39-46): every type without a
  specialisation collides with every other in `TypeRegistry` and the thread FlyerMap. A
  `static_assert` or a `typeid`-derived hash would fail loudly instead of cross-wiring
  unrelated singletons.
- `TypeRegistry` is a `std::multimap` with no mutex (typeregistry.h:49): `GetFactory`
  picks an arbitrary duplicate when two factories share a GUID, `Unregister` erases one
  entry, and concurrent registration (dynamic libraries, static init across threads) is a
  data race.
- `ExternalFactory::Construct(count, p1...)` falls back to
  `reinterpret_cast<IndirectFactorywithParams<T, _p...>*>(baseFactory)` when the dynamic
  cast fails (externalfactory.h:69-75) — calling through a wrongly-typed pointer is UB;
  the TODO says a warning should be raised, but the unsafe fallback runs anyway.
- `TypeRegEntry::Destruct` passes a possibly-null `dynamic_cast<T*>(i)` straight to
  `InternalFactory<T>::Destruct` (typeregentry.h:111-114) — a silent no-op leak, while
  `TypeRegEntryWithParams::Destruct` has a fallback (typeregentry.h:77-88). Inconsistent.
- Factories are registered in a constructor and unregistered in a destructor
  (typeregentry.h:96-104) while the registry is a global with its own static lifetime
  (typeregistry.cpp:9-11) — shutdown ordering between registry and entries is only
  protected by the comment in externalfactory.h:38-39.

### 1.20 FlyerRef

`AsRef` uses `reinterpret_cast<TDerived*>(m_p)` after a successful `dynamic_cast`
(flyerref.h:96-104) — for multiple/virtual inheritance the adjusted pointer from the
dynamic_cast is the correct one; the reinterpret keeps the base address. FlyerRef is also
documented single-thread-only with no counting, and `Dispose()` is a no-op (flyerref.h:88)
— fine for a weak reference, but the interface parity with `Ref` invites misuse.

### 1.21 32-bit SmallObjectHeap coverage gap

`sc_rootBuckets = (sizeof(size_t) * 8) / 4` (smallobjectheap.h:25) gives 8 buckets on a
32-bit build, i.e. size classes 4..512 bytes, while `Allocate` routes everything up to
64 KB to buckets — sizes 513..65536 find no bucket and **throw** "bucket not fond"
(smallobjectheap.cpp:77, sic). On 64-bit the 16 buckets reach 128 KB and it works; the
formula does not scale the way its comment claims.

### 1.22 Smaller items

- `FastHeap::m_peakAlloc` is maintained but never exposed (fastheap.h:42) — dead state;
  `SmallObjectHeap` exposes `PeakAllocation()`, FastHeap does not.
- `FastHeap::Bucket()` calls `Initialise()` even on the free path (fastheap.cpp:92), so
  freeing can allocate a fresh 64K·pageUnits page.
- `SmallObjectHeap::Free` calls `BucketIndex`, which creates buckets as a side effect of
  freeing (smallobjectheap.cpp:87 → 145-158).
- `SmallObjectHeap::SetCacheLimit` only affects buckets that exist at call time; new
  buckets default to `m_cacheLimit = 0`, so caching behaviour changes over the heap's
  lifetime (smallobjectheap.cpp:118-127, smallobjectbucket.cpp:28).
- `DebugAllocator`'s per-allocation `__LINE__`/`__FILE__` are recorded and never read
  (debugallocator.h:45-46; acknowledged in allocators/status.md) — the "debug" allocator
  provides no actual detection beyond the size canary, which only catches an inflated
  `Count` (a shrunk Count leaks and mis-routes the source free).
- `ReleaseAllocator::Reallocate` requires default-constructible and copy-assignable `T`
  (releaseallocator.h:93-111) — move-only types break; `preserve` copy via assignment also
  clobbers exceptions mid-copy.
- `DebugAllocator::Allocate(count, _p&&...)` forwards the same argument pack to every
  element (debugallocator.h:68-79) — elements 2..n receive moved-from arguments.
  `ReleaseAllocator` takes the pack by value, which is safer; the two allocators disagree.
- `FastSource`/`SmallObjectSource` construct `new_ref<FastHeap>()` per Source/Free call
  (fastsource.h:23, 28) — holder lookup, Ref copy and atomic refcount churn on every
  allocation. Correct, but heavy for the hot path; a cached per-thread pointer would do.
- Static-destruction-order fragility: FastHeap/SmallObjectHeap destructors release memory
  through `new_ref<ThreadHeap>()` during thread teardown (fastbucket.cpp:20,
  stackpage.cpp:33, smallobjectbucket.cpp:19), and the thread_local holder destruction
  order across TUs is unspecified. On Linux ThreadHeap is just `new byte[]`
  (threadheap.cpp:36-52) so it survives, but the non-Linux branch routes through
  `CurrentThread` — fragile exactly where it matters.
- `SmallObjectHeap::~SmallObjectHeap` frees only buckets, and bucket destruction frees
  only cached pages (smallobjectheap.cpp:38-47, smallobjectbucket.cpp:31-37) — pages still
  backing live allocations at thread exit are leaked.
- Typos: "bucket not fond" (smallobjectheap.cpp:77), "Memory to free ar"
  (smallobjectbucket.cpp:92), double semicolon (smallobjectbucket.cpp:85).
- `reference.h:31` closes with the comment `QOR_PP_H_FACTORY` (guard is
  `QOR_PP_H_REFERENCE`); the `qor_pp_declare_ref_of` example uses lowercase `flyerref`
  (reference.h:30), which would not compile if copied.
- `qor_pp_declare_allocator_of` qualifies everything with `qor::`
  (memory.h:51-55), so it cannot name an allocator outside `qor`;
  `qor_pp_declare_source_of` does not qualify — inconsistent macros.
- `DIWrapper`'s catch-all variadic constructor (diwrapper.h:21-25) also matches copy
  construction, and there is no default ctor other than the empty-pack one, no `operator=`;
  the class compiles only by accident of what `Interface` accepts.
- `manual_lifetime` (manuallifetime.h) wraps its member in a pointless anonymous union and
  tracks no constructed state — `destruct()` on a never-constructed `T` is UB. It is used
  (multiproducersequencer.h:476, sequencebarrier.h:287), so it should at least document
  the contract.
- `ImplementsThreadHeap()` (threadheap.h:19, threadheap.cpp:10) always returns true and is
  called nowhere.
- CMake: each subdirectory calls `project(QOR VERSION ...)` with different versions
  (thread 0.0.1, injection 1.0.0), overriding the top-level 0.5.0 — cosmetic but confusing.

---

## 2. Dead code

- **stdallocator.h / stddeleter.h in full** — no live use (only commented-out references
  in rculist.h:45, pendingslot.h:49-51, do_signal.h); the MSVC-only internals mean it
  cannot compile on this toolchain anyway.
- **SmallObjectSource** — no `source_of` specialisation anywhere names it; the small-object
  heap is only reachable via `SmallObjectHeap::DeferToFastAllocator`'s reverse direction.
  Either wire it up or drop it.
- **ImplementsThreadHeap()** — declared, defined, never called.
- **FastBucket::operator new/delete** (fastbucket.h:18-26) — FastBuckets live as members of
  `FastHeap::m_initialPages`; no heap allocation of a FastBucket exists. (StackPage's
  equivalents **are** used.)
- **FastHeap::m_peakAlloc** — written, never read.
- **DebugAllocator dbgInfo Line/File** — written, never read (status.md acknowledges).
- **SharedRef::As** — the dynamic_cast guard is inert (1.5); the whole helper is only
  reachable through `Ref::AsRef`, which should not need it.
- **`factoryFunctor<T, FlyerRef<T>>::Destruct`** is the only user of the `m_pPrevious`
  convention; it is fine, but nothing else in the memory module references flyer maps —
  the coupling to `CurrentThread::GetCurrent().Context().GetFlyerMap()` belongs in the
  essentials layer, not the factory.
- **`IndirectFactorywithParams::Destruct`** (typeregentry.h:41-44) duplicates the base
  implementation verbatim — redundant override.
- **`SingletonInstanceHolder::Instance` unnamed-count parameter** and the shadowing static
  `count` (1.14) — the parameter is dead weight.

---

## 3. What a memory-management framework should provide that is missing here

1. **One failure policy.** Sources return null, allocators throw, heaps throw, SharedRef
   throws a misleading message. Decide: either every acquisition path reports failure
   consistently (null or `std::bad_alloc`), or the layer owns a policy hook
   (throw / report-and-null / terminate) configurable per build. exceptions/status.md
   already anticipates moving to `qor_reporting`; until then the contracts should at least
   be uniform and documented.
2. **Alignment support.** `alignof(T)`-aware chunk headers and bump allocation (1.7). This
   is the single largest latent-UB cluster in the fast paths.
3. **Large-allocation fallback.** FastHeap should fall back to ThreadHeap/DefaultSource
   above its size ceiling instead of returning null into a layer that cannot represent it
   (1.8).
4. **A thread-safe weak reference.** FlyerRef is explicitly single-threaded and uncounted;
   there is no `weak_ptr`-equivalent that can be copied across threads or used to detect
   lifetime. For a framework whose pitch is multithreaded refs, this is a real gap.
5. **Refcount observability and safety.** No `use_count()` on Ref/SharedRef, no guard
   against AddRef racing the last Release (1.11), no `operator!=`/`nullptr` comparison/
   `explicit operator bool`/`std::hash`/`swap` on Ref.
6. **Leak and allocation visibility.** The debug allocator records nothing usable; there
   is no per-type allocation counter, no leak report at shutdown, no way to enumerate live
   allocations. DebugAllocator's stated purpose (Line/File tracking) is unimplemented.
7. **Pool exhaustion policy.** The TODO in pool.h:59-61 is the right question — the
   framework should expose a policy (block / throw / hand out in-use / grow) rather than
   silently returning a null Ref, and fix the accounting (1.16).
8. **Enforced contracts for specialisations.** Pooled types need `Inflate/Deflate`;
   FlyerRef-managed types need `m_pPrevious`; ExternalFactory types need a real
   `guid_of`; source/allocator pairs must agree on headers. None of these is checked —
   a `static_assert` at each declaration site would convert runtime corruption into
   compile errors.
9. **std integration, fixed or removed.** The unique_ptr bridge is the documented selling
   point of purpose.md, and it is broken (1.1). The pmr exclusion is documented and
   reasonable; the unique_ptr bridge should either be repaired (allocate and free through
   the same allocator) or the claim withdrawn.
10. **TypeRegistry thread-safety and replacement semantics.** A mutex (or a documented
    single-threaded-registration window) and defined behaviour when two factories claim
    one GUID (1.19).
11. **Tests for the sharp edges.** The existing suites (test/reference, test/factory,
    test/injection, test/components/threadmemory) do not cover: SmallObjectPage final-slot
    overflow (1.2), over-aligned types (1.7), FastHeap ceiling (1.8), double free (1.10),
    Ref move-assignment semantics (1.12), or cross-thread heap teardown. Each maps to a
    finding above and would be a small test.

---

## 4. What works well

- The trait-routed layering (source → allocator → instancer → factory → ref) is coherent
  and genuinely extensible; the `qor_pp_declare_*` macros keep specialisation cheap.
- The two-layer Ref/SharedRef design (pointer-sized outer ref, full sync object inside)
  is a real idea and is documented clearly in purpose.md and reference docs.
- `SetDeleter`'s comment (sharedref.h:200-210) is an exemplary post-mortem: it explains
  the removed back-pointer registration, the header-layout collision and the hang it
  caused.
- The contract-style docs under `docs/src/qor/memory` are accurate about intent, and
  fastheap.md honestly documents the null-return behaviour.
- Tests exist for the reference, factory, injection and all three thread-heap components.

## 5. Status-file discrepancies

`reference/status.md`, `injection/status.md`, `sources/status.md` and
`allocators/status.md` all claim "Stable / No known issues or deficits". Findings 1.5,
1.6, 1.11, 1.12, 1.13 (reference), 1.19 (injection) and 1.1, 1.18 (allocators) contradict
that. `instance/status.md` ("pool.h needs some work") and `thread/status.md` (Windows
ThreadHeap override) are honest; `exceptions/status.md` (exceptions may go away) flags
the policy question in 1.18.

## 6. Suggested priority

1. Fix or delete the std bridge (1.1) — it is advertised, dead, and UB if used.
2. Fix the SmallObjectPage overflow (1.2) and add the final-slot test.
3. Split the instance include guards (1.3) and fix the empty-pack
   `TypeRegEntryWithParams` (1.4) — both are compile-time landmines.
4. Add alignment handling to the allocators and StackPage (1.7).
5. Give FastHeap a large-block fallback and a real OOM story (1.8, 1.17), and unify the
   failure policy (1.18, 3.1).
6. Rework `SharedRef::As`/`Configure`/`Attach` (1.5, 1.6, 1.11) and the Ref copy/move
   surface (1.12).
7. Replace the `qor_shared`/`qor_unlocked` macros with named accessors (1.13) before more
   framework code adopts them.