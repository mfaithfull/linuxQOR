# std allocator and unique_ptr bridge contract

This translation unit bridges the QOR memory system and the standard library's ownership
types. The memory design deliberately excludes std custom allocators — standard and pmr
alike — from the QOR scheme; this file provides the opposite direction instead: std
containers and smart pointers whose allocation is routed through the QOR layer.

## qor_std_allocator

- `qor_std_allocator<_Ty>` presents the shape of a standard allocator — the usual nested
  types and traits, plus `allocate` and `deallocate` — while routing both to
  `allocator_of<_Ty>::type`, so memory comes from whichever allocator the type's trait
  selects.
- Element types are constrained to what the standard permits: const, function and reference
  element types are rejected at compile time with diagnostics naming the standard's reason.
- The allocator is stateless and trivially copyable, matching the allocator requirement that
  instances of the same allocator are interchangeable.

## make_qor_unique

- `make_qor_unique` produces a `std::unique_ptr` whose deleter is `qor_std_deleter`, so a
  std smart pointer can own memory allocated by the QOR system and release it back into it.
- For non-array types the object is created through `allocator_of<_Ty>::type` with the
  supplied constructor arguments.
- For arrays of unknown extent, raw memory is acquired directly from `source_of<_Ty>::type`
  sized by the requested element count, and released through the deleter's array
  specialization.
- Fixed-extent array types are deleted: they have no runtime size to route through the
  memory system.

## Portability

The optional extended allocation surface (`allocate_at_least`, guarded by the standard
library's own feature macros) is provided only on standard libraries that offer it; the
core `allocate`/`deallocate` surface does not depend on it.