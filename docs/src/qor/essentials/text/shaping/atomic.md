# atomic contract

Thin wrappers over `std::atomic` in namespace `qor::qb`, vendored from
HarfBuzz. The primary template `atomic_t<T>` exposes relaxed and acquire
loads, a release store and acq_rel increment/decrement, plus implicit
conversion to and from `T`. The pointer specialisation `atomic_t<T*>`
adds `compare_exchange_weak` and implicit pointer/bool conversions and
deletes its copy constructor.

## Contract

- Memory ordering is chosen by the caller through the accessor name:
  relaxed access is intended for values published or consumed under an
  external lock; acquire/release for lock-free publication.
- The pointer specialisation is the vehicle for lock-free pointer
  publication (lazy caches, shape-plan lists); `cmpexch` is the intended
  insertion primitive, with the expected value updated in place.
- Copying an `atomic_t` reads the source with a relaxed load and zeroes
  the source on move; that is only safe when the source is no longer in
  concurrent use.
- Increment and decrement return the pre-operation value in `int`
  form; callers needing the exact post value must use `inc`/`dec`
  directly.

Provenance: HarfBuzz-derived, namespace changed to `qor::qb`.