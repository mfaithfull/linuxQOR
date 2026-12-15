# combinations contract

`combinations<N, FrontC, FullC, C>` generates the ordered N-element selections
(permutations without replacement) of the input pack: every ordering of every
selection of N distinct input positions is produced. Each selection is built
through `FrontC`/`FullC`, and the collection of selections is passed to `C`.

An empty input pack yields `C<>` — the empty list for the default `C`. `N` is an
integral-constant type whose `::value` drives the selection size.

Assumes `FrontC`, `FullC` and `C` are continuations.