# replaceif contract

`replace_if<Input, F, C>` produces the input pack with every element for which
the predicate `F` holds replaced by `Input`; all other elements pass through
unchanged, in input order. The default `F` is `identity`, so the elements
themselves must carry `::value`; the default `C` is `listify`.

The eager form `eager::replace_if<List, Input, Cond>` resolves the same
replacement directly over a list type.

Assumes `F` is a continuation predicate and `C` any continuation.