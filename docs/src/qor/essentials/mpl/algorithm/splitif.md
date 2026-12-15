# splitif contract

`split_if<F, C>` splits the input pack into sublists at every element for which
the predicate `F` holds: the matching elements act as separators and are not
included in any sublist. The result is a list of the non-matching runs, in input
order, passed to `C`. The default `F` is `identity`, so the elements themselves
must carry `::value`; the default `C` is `listify`.

The eager form `eager::split_if<List, F>` resolves the same split directly over
a list type.

Assumes `F` is a continuation predicate and `C` any continuation.