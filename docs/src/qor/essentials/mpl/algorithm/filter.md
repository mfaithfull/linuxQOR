# filter contract

`filter<F, C>` passes to `C` the elements of the input pack for which the
predicate `F` holds, in input order. The default `C` is `listify`, so the result
is a list of the kept elements; the default `F` is `identity`, so the elements
themselves must carry `::value`.

The eager form `eager::filter<F>` resolves the same selection directly over a
list type.

Assumes `F` is a continuation predicate and `C` any continuation.