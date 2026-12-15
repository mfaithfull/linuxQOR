# nothing contract

`nothing` is an empty sentinel struct: the library's "no value" marker, in the
Haskell sense. The convention it records is that functions taking `nothing` as a
parameter return `nothing`; it marks the absence of a meaningful result — for
example the empty-tree marker in the stable sort and the empty-result marker in
pop-front.

It has no members and no invariants; its only contract is to be a distinct,
empty type that can be matched on by specialisation.