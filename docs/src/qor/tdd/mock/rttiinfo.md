# rttiinfo.h contract

`RttiInfo` is the type-info block a mock installs at the type-info slot of its synthetic
virtual table, so that `typeid` and `dynamic_cast` through a `T*` see the mocked type `T`,
not the mock class.

## What it guarantees

- It borrows fields from the mock's own `type_info` (the compiler's type-info layout for the
  mock object) and records the mocked type as the actual class, so runtime type inspection
  through a base pointer resolves to `T`.
- The mock owns the block and installs it during construction; nothing in the library reads
  it directly — only the compiler's runtime type-info machinery does.

## Assumptions

- The field borrowing assumes the single-inheritance case; multiple-inheritance type info is
  not reconstructed.
- The layout borrowing is compiler-specific and pairs with the synthetic-table layout in
  mock.md and the member-pointer decoding in detail/func_index.md.