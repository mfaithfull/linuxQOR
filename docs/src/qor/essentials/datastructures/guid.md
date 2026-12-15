# GUID contract

`GUID` is a plain 128-bit identifier laid out exactly like the Windows
`GUID` structure: three integer fields (`Data1`, `Data2`, `Data3`) and
an eight-byte array (`Data4`). The layout is part of the contract
because identifiers are written as brace-initialised literals
throughout the tree and are compared field by field.

## Guarantees

- The type is trivially copyable and has no invariants beyond its
  field layout, so it can be used directly as a `std::map` key or in
  any aggregate storage.
- `operator<=>` defines a field-wise total order: `Data1` first, then
  `Data2`, `Data3`, then `Data4` byte by byte. `operator==` answers
  the same question with exact field equality. Any container ordered
  by `GUID` therefore has a stable, layout-derived order.
- `null_guid` is the all-zero identifier, the conventional "no
  identity" value.
- `IID` is an alias of `const GUID`, kept for interface-declaration
  readability in COM-style code.

## What this TU does not do

This header defines the identifier type only. It provides no generator:
uniqueness is not produced here but assigned by hand. Unique identifiers
are written as `constexpr GUID` constants at their point of use and are
attached to types through the `guid_of` specialisation machinery in
`src/qor/memory/injection/typeidentity.h`. The contract for global
uniqueness therefore belongs to whoever mints a new `GUID` literal, not
to this file.