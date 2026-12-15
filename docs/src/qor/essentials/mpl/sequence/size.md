# size contract

`size<C>` (default `identity`) yields `C` applied to `uint_<n>`, where `n` is
the length of the dynamic pack. The `identity` specialization yields the
`uint_` directly. The eager form `eager::size<List>` yields `uint_<n>` for a
list, whose `::value` is the length.

`offset<T, C>` yields `C` applied to `uint_<(T::value - n)>`, the difference
between an original length `T` and a pack that has been shortened by `n`
elements — useful for recovering how much was removed. The subtraction is
unsigned with no underflow guard: a pack longer than `T` wraps rather than
failing, so callers must ensure `n` does not exceed `T::value`.