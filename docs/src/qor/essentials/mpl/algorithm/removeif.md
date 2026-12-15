# removeif contract

`remove_if<F, C>` removes every element for which the predicate `F` holds and
passes the remaining elements to `C`, in input order. The default `F` is
`identity`, so the elements themselves must carry `::value`; the default `C` is
`listify`.

This file also provides the `list_wrap_if` and `list_wrap_if_not` helpers, which
turn a predicate result into `list<T>` or the empty list; filter and count-if are
built on them.

The eager form `eager::remove_if<Cond>` resolves the same removal directly over
a list type.

Assumes `F` is a continuation predicate and `C` any continuation.