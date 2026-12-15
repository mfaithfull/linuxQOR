# zipwith contract

`zip_with<F, C>` is the n-ary transform: given a pack of sequence types, it forms
one group per position from the corresponding elements of the sequences, applies
`F` to each group, and passes the collection of groups to `C`. The defaults are
`listify` for both, so each group is a list and the result is a list of groups.

The eager form `eager::zip_with<F, Lists...>` resolves the same zipping directly
over a pack of list types.

Assumes each input is a sequence type and `F`/`C` are continuations.