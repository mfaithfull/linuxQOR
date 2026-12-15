# islist contract

`eager::is_list<Elem>` is true if and only if `Elem` is an instance of
`mpl::list`; every other type is false. It operates on a single type rather
than a pack, and its result is a `bool_` rather than a continuation, so it is
read directly as a type.

The contract is purely discriminative: it never fails to compile on a
well-formed type, and it recognises only `mpl::list` — other sequence-like
templates are not lists.