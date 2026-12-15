# any contract

`any<F, C>` resolves to `true_` if the predicate `F` holds for at least one
element of the input pack, and `false_` otherwise. The default `F` is
`identity`, so the elements themselves must carry `::value`.

The eager form `eager::any<Cond>` resolves the same question directly over a
list type.

Assumes `F` is a continuation predicate and `C` any continuation.