# qor_std_deleter contract

The deleter that lets std smart pointers own memory managed by the QOR memory system.
Instead of releasing through `operator delete`, `operator()` routes the release to
`source_of<T>::type::Free`, so memory acquired through the QOR layer goes back to the same
source it came from.

## Behavior

- The primary specialization deletes a single object: it releases one object's worth of
  storage for `T` through the source selected for that type. The type must be complete where
  the deleter is instantiated; that is enforced at compile time.
- The `T[]` specialization serves `unique_ptr` to arrays of unknown extent and forwards the
  release through the source for the element type.
- Both specializations are stateless, default-constructible and convertible from deleters of
  compatible pointer types, so a `unique_ptr` built with one deleter can be moved into
  another holding a compatible type.

## Guarantees and assumptions

- `operator()` is `noexcept`, as the std deleter concept requires; a deleter that could
  throw would make the owning `unique_ptr` terminate on destruction.
- The deleter assumes the pointer it is given was acquired through the QOR source for that
  type. Pointers from elsewhere — raw `operator new`, another source — are not safely
  releasable through it.
- Nothing here allocates; the companion allocator and `make_qor_unique` in
  `stdallocator.h` are what produce the owned memory.