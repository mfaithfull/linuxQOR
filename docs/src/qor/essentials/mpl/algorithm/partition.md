# partition contract

`partition<F, C>` splits the input pack into two groups and passes both to `C`:
first the elements for which `F` does not hold, then the elements for which it
does hold, each in input order. The default `F` is `identity`, so the elements
themselves must carry `::value`; the default `C` is `listify`, so the result is
a list of the two groups.

The eager form `eager::partition<List, Cond>` resolves the same split directly
over a list type.

Assumes `F` is a continuation predicate and `C` any continuation.