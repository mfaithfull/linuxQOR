# join contract

`join<C>` (default `listify`) joins a variadic set of lists into a single
sequence under the continuation `C`, preserving the order of the inputs and of
the elements within each. Every input must be an instance of `mpl::list`;
any number of inputs is accepted, with small counts handled directly and larger
counts regrouped recursively. A partial specialization for `cfe<C, identity>`
uses the bare container template `C` directly, avoiding the continuation
layer.

`eager::join<List, Lists...>` derives the container template from the first
list via `sequencify`, so joining lists that use different container templates
yields the first list's container. With a single input the result is that list.

The TU also exposes an internal `recursive_join` that joins fixed-depth
`rlist` chains of `list` elements; it is consumed by other mpl algorithms
rather than by callers of `join` directly, and it matches only the chain depths
it specialises — an unmatched shape fails to compile.