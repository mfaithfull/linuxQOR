# flatten contract

`flatten<SequenceType, C>` flattens a tree or list of lists into one sequence
containing the contents of all children: elements that are instances of
`SequenceType` are replaced by their own elements (recursively), and every other
element passes through unchanged, in input order. The default `SequenceType` is
`cfe<list>` and the default `C` is `listify`.

The eager form `eager::flatten<Sequence>` resolves the same flattening directly
over a sequence type.

Assumes `C` is a continuation producing the final sequence.