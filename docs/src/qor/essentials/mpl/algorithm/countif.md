# countif contract

`count_if<F, C>` resolves to `uint_<X>`, where X is the number of elements in
the input pack for which the predicate `F` holds. The default `F` is
`identity`, so the elements themselves must carry `::value`.

The eager form `eager::count_if<Cond>` resolves the same count directly over a
list type.

Assumes `F` is a continuation predicate and `C` any continuation.