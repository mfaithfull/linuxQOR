# all contract

`all<F, C>` resolves to `true_` if the predicate `F` holds for every element of
the input pack, and `false_` otherwise. The default `F` is `identity`, so the
elements themselves must carry `::value` (for example `true_`/`false_`).

The eager form `eager::all<Cond>` resolves the same question directly over a
list type.

Assumes `F` is a continuation predicate and `C` any continuation.