# InfLine

A copyable value type over an INF line context, produced by an `InfFile` find call.

## Contract

- Holds an `InfContext` (portable mirror of the SDK `INFCONTEXT`: `Inf`, `CurrentInf`, `Section`, `Line`) **by
  value**. This differs from the design's picture of the context living inside the `InfFile`; the value form was
  chosen because the SDK mutates contexts in place and three consumers pass the context by pointer
  (`GetActualModelsSection`, `SetupInstallFile`, `WriteTextLogInfLine`). The field-for-field copy retains the
  `Inf`/`CurrentInf` pointers, so `&context()` is a valid native context for the call that produced the line.
- Read-only metadata: `Section()`, `Line()`, `IsNull()`. `context()` exposes the mirror (non-const and const) for the
  `InfFile` field reads and the pointer-taking SDK calls.
- Default-constructs zeroed; the zeroed `Inf` pointer is the null sentinel reported by `IsNull()`, which is the
  failure signal of the `InfFile` find calls that return an `InfLine` by value. No handle; it cannot outlive the
  call that produced it in a way the SDK does not already allow - a documented use restriction (design section 4.4).

## Assumptions

- `InfContext` and the SDK `INFCONTEXT` are layout-identical, so the mirror crosses the boundary by
  `reinterpret_cast` in the consuming `.cpp` files.
- The owning `InfFile` must still be open for the context to remain meaningful.

## Related

- `inffile.h` - produces and consumes `InfLine`.
- `apilog.h` - `WriteTextLogInfLine` borrows an `InfLine`.