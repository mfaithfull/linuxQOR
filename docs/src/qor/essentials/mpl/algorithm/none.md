# none contract

`none<F, C>` resolves to `true_` if the predicate `F` holds for no element of
the input pack, and `false_` if it holds for at least one — the exact complement
of `any`. The default `F` is `identity`, so the elements themselves must carry
`::value`.

The eager form `eager::none<Cond>` resolves the same question directly over a
list type.

Assumes `F` is a continuation predicate and `C` any continuation.