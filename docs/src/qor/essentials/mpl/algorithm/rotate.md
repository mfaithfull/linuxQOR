# rotate contract

`rotate<N, C>` moves the first N elements from the front of the pack to the
back, and passes the result to `C`; the default `C` is `listify`. N is an
integral-constant type whose `::value` is the rotation count, reduced modulo the
pack size — rotating by the pack size or any multiple of it is the identity, and
an empty pack yields `C<>`.

The eager form `eager::rotate<List, Index>` resolves the same rotation directly
over a list type.

Assumes `N` is a type with `::value` and `C` any continuation.