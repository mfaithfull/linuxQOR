# uptrtrait contract

`detail/uptrtrait.h` is derived from libguarded (Barbara Geller, Ansel
Sermersheim; BSD 2-Clause, attribution kept after the QOR header). It
provides the allocator-aware ownership primitive that pairs with
`std::allocate_shared`: a `unique_ptr` whose deleter returns memory to
an allocator instead of calling `delete`.

## Guarantees

- `deallocator<Alloc>` destroys the pointee through
  `allocator_traits::destroy` and releases the storage through
  `deallocate`, skipping both for a null pointer. It stores its
  allocator by value, so the deleter is self-contained and the
  `unique_ptr` stays valid independent of the allocator object that
  created it.
- `allocate_unique(alloc, args...)` allocates one slot through
  `allocator_traits::allocate`, constructs the object in place, and on
  any construction exception deallocates the raw slot and rethrows —
  the raw allocation is never leaked on a failed construction.

## What it assumes of callers

- The allocator must satisfy the allocator requirements for the pointee
  type; the file relies on `std::allocator_traits` and is included from
  `rculist.h` after `<memory>` is available, so it does not pull in
  `<memory>` itself.
- The file defines its names in namespace `detail` and is included
  inside `namespace qor` by `rculist.h`, which places it at `qor::detail`;
  including it at global scope would place the same names at `::detail`.