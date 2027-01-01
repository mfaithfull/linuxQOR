# invoke.h contract

`invoke(f, tuple)` calls a callable `f` with the elements of a tuple expanded as its
arguments — the bridge between "a call recorded as a tuple" and "a functor written by the
test".

## Guarantees

- The callable must expose `result_type` (as `std::function` does), since that names the
  return type of the expansion; bare function pointers do not qualify.
- An empty tuple invokes the callable with no arguments, without recursion.
- The expansion itself is `detail::call_impl` (detail/callimpl.md); this header is the
  stable name used by `TCall` for `Do` and `Match` functors.