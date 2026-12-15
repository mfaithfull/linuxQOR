# group contract

`group<Pred, C>` groups runs of adjacent elements for which the binary
predicate `Pred` holds into sublists; the result is a list of sublists, in input
order, passed to `C`. An empty pack yields the empty list, and a single element
yields a one-element sublist.

The default predicate compares element types for identity, and the default `C`
is `listify`. The eager form `eager::group<Pred>` resolves the same grouping
directly over a list type, defaulting to `std::is_same`.

Assumes `Pred` is a binary continuation predicate over adjacent pairs and `C`
any continuation.