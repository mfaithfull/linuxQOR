# extreme contract

`extreme<Pred, C>` reduces the input pack to its extreme element under the
binary predicate `Pred`; the chosen element is passed to `C`. An empty pack
yields `C<>`.

`Pred` must be a metafunction class whose nested `f` takes two types and
resolves to the chosen one. Reduction proceeds by pairwise elimination rather
than a fold chain, keeping instantiation depth bounded on large packs.

Callers invoke it through `call`.