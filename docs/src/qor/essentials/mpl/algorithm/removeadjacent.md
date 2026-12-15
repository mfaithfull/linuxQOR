# removeadjacent contract

`remove_adjacent<F, C>` removes each element that matches the element after it:
for every adjacent pair for which the binary predicate `F` holds, the first of
the two is removed, and the survivors are passed to `C` in input order.

The comparison wraps around — the last element is compared with the first, and a
single-element pack is compared with itself — so with an identity predicate an
all-matching pack is removed entirely. Callers wanting linear adjacency
semantics must account for this.

The eager form `eager::remove_adjacent<Pred>` resolves the same removal directly
over a list type, defaulting to `std::is_same`; the lazy form has no default
predicate.

Assumes `F` is a binary continuation predicate over adjacent pairs and `C` any
continuation.