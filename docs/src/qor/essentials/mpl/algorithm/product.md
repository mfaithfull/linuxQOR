# product contract

`product<F, C>` computes the cartesian product of a pack of sequence types:
every combination takes one element from each input sequence, in input order.
`F` builds each combination from its elements, and the collection of
combinations is passed to `C`. The defaults are `listify` for both, so each
combination is a list and the result is a list of combinations.

A `cfe<F>` specialization accepts a template template parameter directly. The
eager form `eager::product<List, F>` resolves the same product directly over a
list.

Assumes each input is a sequence type and `C` any continuation.