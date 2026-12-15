# insert contract

`insert<Index, Input, C>` inserts the type `Input` at position `Index` of the
dynamic pack and applies the continuation `C` (default `listify`) to the result.
`Index` is a type carrying a static `::value` (such as `mpl::uint_`); a valid
index ranges from `0` (before all elements) to the pack length (after all
elements). The eager form `eager::insert<List, Index, Input>` works on a list
type.

The contract assumes `Index` is in range: no bounds check is performed, so an
out-of-range index wraps through the underlying rotation and silently yields a
wrong sequence rather than failing to compile.