# DefaultSource contract

The default memory source. It acquires raw memory from the implementation's global heap with
`new byte[]` and releases it with `delete[]`. It is what `source_of<T>` resolves to for any
type without a source specialization, so every allocator falls back to it for unregistered
types, and it is the baseline against which the specialized sources are chosen.

## Behavior

- Byte granularity: `Source` returns `byteCount` bytes of raw storage for any requested
  count. It performs no interpretation, alignment bookkeeping, or lifetime management beyond
  the heap's own.
- `Free` ignores its size argument: the global heap tracks its own allocations, so the caller
  need not remember how much was acquired.

## Guarantees and assumptions

- It is stateless and non-instantiable — the constructor and copy operations are deleted — so
  it is used only through its static operations, typically via the `source_of` trait.
- The source assumes a pointer returned by `Source` is released only through `Free` on this
  same source. Mixing releases across sources is outside its contract.